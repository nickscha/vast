#version 330 core

in vec2 v_uv;

layout(location = 0) out vec3 outNormal;

uniform vec2      u_tile_offset;  /* where the tile starts                   */
uniform float     u_tile_size;    /* size of a tile (e.g 256.0f world units) */
uniform float     u_texture_size; /* size of the output normal map           */
uniform sampler2D u_stamp_map;    /* r=RAISE/DIG delta, g=FLATTEN target h   */
uniform float     u_stamp_core_size;
uniform int       u_stamp_available;

#define HASHSCALE1 0.1031

const vec2 add      = vec2(1.0, 0.0);
const mat2 rotate2D = mat2(1.3623, 1.7531, -1.7131, 1.4623);

float Hash12(vec2 p)
{
    vec3 p3 = fract(vec3(p.xyx) * HASHSCALE1);
    p3 += dot(p3, p3.yzx + 19.19);
    return fract((p3.x + p3.y) * p3.z);
}

float Noise(vec2 x)
{
    vec2 p = floor(x);
    vec2 f = fract(x);
    f = f * f * (3.0 - 2.0 * f);

    return mix(
        mix(Hash12(p),          Hash12(p + add.xy), f.x),
        mix(Hash12(p + add.yx), Hash12(p + add.xx), f.x),
        f.y
    );
}

float DetailFBM(vec2 p, float texel_world_size)
{
    /* Nyquist guard: skip octaves smaller than ~2 texels so baked normals stay clean */
    float freq = 0.12;
    float amp  = 1.25;
    float sum  = 0.0;
    vec2 pos   = p * freq;

    for (int i = 0; i < 6; ++i)
    {
        float wavelength = 1.0 / max(freq, 0.0001);
        float weight = smoothstep(texel_world_size * 1.5, texel_world_size * 4.0, wavelength);
        float n = Noise(pos) * 2.0 - 1.0;

        sum += n * amp * weight;

        amp  *= 0.5;
        freq *= 2.0;
        pos   = rotate2D * pos;
    }

    return sum;
}

float Terrain(vec2 p)
{
    vec2 pos = p * 0.01;
    float w = Noise(pos * 0.25) * 0.75 + 0.15;
    float f = 0.0;

    w = 66.0 * w * w;

    /* 6 octaves which the low res heightmap use */
    for(int i = 0; i < 6; ++i)
    {
        float n = Noise(pos);
        
        n   = 1.0 - abs(n * 2.0 - 1.0);
        f  += w * n * n;
        w  *= -0.42;
        pos = rotate2D * pos;
    }

    float ff = Noise(pos * 0.002);
    ff *= ff;
    f  += ff * ff * 280.0 - 5.0;

    /* 6 more octaves for visual high detail noise */
    vec2  dpos = p * 0.02;
    float damp = 2.5;
    for (int i = 0; i < 6; ++i)
    {
        f    += (Noise(dpos) * 2.0 - 1.0) * damp;
        damp *= 0.5;
        dpos  = rotate2D * dpos;
    }

    f += max(f - 15.0, 0.0) * 0.35;

    return f;
}

vec2 StampUV(vec2 tile_uv)
{
    float padded_size = u_stamp_core_size + 4.0; // + 4 = 2 x STAMP_GUTTER
    return (tile_uv * (u_stamp_core_size - 1.0) + vec2(2.5)) / padded_size;
}

/* 4x4 Catmull-Rom */
vec3 SampleStampSmooth(sampler2D tex, vec2 uv)
{
    vec2 tex_size = vec2(textureSize(tex, 0));
    vec2 tc       = uv * tex_size - vec2(0.5);
    vec2 f        = fract(tc);
    vec2 base     = floor(tc);

    vec2 f2 = f * f;
    vec2 f3 = f2 * f;

    vec2 w0 = -0.5 * f3 + f2 - 0.5 * f;
    vec2 w1 =  1.5 * f3 - 2.5 * f2 + 1.0;
    vec2 w2 = -1.5 * f3 + 2.0 * f2 + 0.5 * f;
    vec2 w3 =  0.5 * f3 - 0.5 * f2;

    vec3  sum  = vec3(0.0);
    float wsum = 0.0;

    for (int y = -1; y <= 2; ++y)
    {
        float wy = (y == -1) ? w0.y : (y == 0) ? w1.y : (y == 1) ? w2.y : w3.y;

        for (int x = -1; x <= 2; ++x)
        {
            float wx = (x == -1) ? w0.x : (x == 0) ? w1.x : (x == 1) ? w2.x : w3.x;
            float w = wx * wy;
            vec2 sample_uv = (base + vec2(float(x), float(y)) + vec2(0.5)) / tex_size;
            sample_uv = clamp(sample_uv, vec2(0.0), vec2(1.0));
            sum += texture(tex, sample_uv).rgb * w;
            wsum += w;
        }
    }

    return (wsum > 0.00001) ? (sum / wsum) : vec3(0.0);
}

float StampedTerrain(vec2 p, vec2 uv)
{
    float base_height  = Terrain(p);
    float final_height = base_height;

    if (u_stamp_available != 0)
    {
        vec3  stamp  = SampleStampSmooth(u_stamp_map, StampUV(uv));
        float flat_w = clamp(stamp.g, 0.0, 1.0);

        final_height = base_height + stamp.r;
        final_height = mix(final_height, stamp.b, flat_w);
    }

    return final_height;
}

void main() {
    vec2 tile_uv  = (gl_FragCoord.xy - vec2(0.5)) / max(u_texture_size - 1.0, 1.0);
    vec2 worldPos = (tile_uv - vec2(0.5) + u_tile_offset) * u_tile_size;

    float texel_step = 1.0 / max(u_texture_size - 1.0, 1.0);

    vec2 e = vec2(u_tile_size * texel_step, 0.0);

    float hx =
        StampedTerrain(worldPos + e.xy, tile_uv + vec2(texel_step, 0.0)) -
        StampedTerrain(worldPos - e.xy, tile_uv - vec2(texel_step, 0.0));

    float hz =
        StampedTerrain(worldPos + e.yx, tile_uv + vec2(0.0, texel_step)) -
        StampedTerrain(worldPos - e.yx, tile_uv - vec2(0.0, texel_step));

    vec3 normal = normalize(vec3(-hx, 2.0 * e.x, -hz));

    outNormal = normal * 0.5 + 0.5;
}
