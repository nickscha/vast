// Creates tileable noise which is used for macro -> mirco materials
#version 330 core

in  vec2 v_uv;
out vec4 FragColor;

const int   MACRO_PERIOD      = 2;
const int   MACRO_OCTAVES     = 2;
const float MACRO_LACUNARITY  = 2.0;
const float MACRO_GAIN        = 0.55;
const int   MACRO_SEED        = 101;

const int   COARSE_PERIOD     = 8;
const int   COARSE_OCTAVES    = 3;
const float COARSE_LACUNARITY = 2.0;
const float COARSE_GAIN       = 0.50;
const int   COARSE_SEED       = 202;

const int   FINE_PERIOD       = 32;
const int   FINE_OCTAVES      = 3;
const float FINE_LACUNARITY   = 2.0;
const float FINE_GAIN         = 0.50;
const int   FINE_SEED         = 303;

const int   MICRO_PERIOD      = 64;
const int   MICRO_OCTAVES     = 1;
const float MICRO_LACUNARITY  = 2.0;
const float MICRO_GAIN        = 0.45;
const int   MICRO_SEED        = 404;

float periodicHash21(ivec2 cell, int period, int seed) 
{
    ivec2 wrapped = ivec2(
        ((cell.x % period) + period) % period,
        ((cell.y % period) + period) % period
    );

    uint h = uint(wrapped.x) * 374761393u
           + uint(wrapped.y) * 668265263u
           + uint(seed) * 1442695041u;

    h = (h ^ (h >> 13u)) * 1274126177u;
    h = h ^ (h >> 16u);

    return float(h & 0x00FFFFFFu) / float(0x01000000u);
}

float tileableValueNoise(vec2 uv, int period, int seed) 
{
    vec2 p = uv * float(period);
    ivec2 i = ivec2(floor(p));
    vec2 f = fract(p);

    vec2 u = f * f * f * (f * (f * 6.0 - 15.0) + 10.0);

    float a = periodicHash21(i + ivec2(0, 0), period, seed);
    float b = periodicHash21(i + ivec2(1, 0), period, seed);
    float c = periodicHash21(i + ivec2(0, 1), period, seed);
    float d = periodicHash21(i + ivec2(1, 1), period, seed);

    float x0 = mix(a, b, u.x);
    float x1 = mix(c, d, u.x);
    return mix(x0, x1, u.y);
}

float sampleLayer(vec2 uv, int basePeriod, int octaves, float lacunarity, float gain, int seed) 
{
    int period = max(1, basePeriod);
    int oct = clamp(octaves, 1, 8);

    if (oct == 1) 
    {
        return tileableValueNoise(uv, period, seed);
    }

    float sum = 0.0;
    float amp = 0.5;
    float norm = 0.0;
    float freqScale = 1.0;

    for (int o = 0; o < oct; ++o) 
    {
        int octavePeriod = max(1, int(round(float(period) * freqScale)));
        sum += amp * tileableValueNoise(uv, octavePeriod, seed + o * 7919);
        norm += amp;

        amp *= gain;
        freqScale *= lacunarity;
    }

    return (norm > 0.0) ? (sum / norm) : 0.0;
}

void main() 
{
    float macro  = sampleLayer(v_uv, MACRO_PERIOD,  MACRO_OCTAVES,  MACRO_LACUNARITY,  MACRO_GAIN,  MACRO_SEED);
    float coarse = sampleLayer(v_uv, COARSE_PERIOD, COARSE_OCTAVES, COARSE_LACUNARITY, COARSE_GAIN, COARSE_SEED);
    float fine   = sampleLayer(v_uv, FINE_PERIOD,   FINE_OCTAVES,   FINE_LACUNARITY,   FINE_GAIN,   FINE_SEED);
    float micro  = sampleLayer(v_uv, MICRO_PERIOD,  MICRO_OCTAVES,  MICRO_LACUNARITY,  MICRO_GAIN,  MICRO_SEED);

    FragColor = vec4(macro, coarse, fine, micro);
}
