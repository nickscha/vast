#version 330 core

in vec2       v_uv;
in vec3       v_worldPos;
in float      v_waveHeight;
in float      v_is_skirt;
flat in float v_texture_array_layer;

uniform sampler2DArray u_heightmap;
uniform sampler2D      u_noisemap; // tileable noise texture: R=macro, G=coarse, B=fine, A=micro
uniform float          u_water_level;
uniform float          u_texture_size;
uniform vec4           u_wind_data; // x,y,z = wind direction, w = wind_speed
uniform float          u_cloud_height;
uniform float          u_fog_start;
uniform float          u_fog_end;
uniform float          iTime;
uniform vec3           sunDir;
uniform vec3           iCamera;

out vec4 FragColor;

float sampleSmoothHeight(sampler2DArray tex, vec2 uv, float layer, float texSize)
{
    float maxIdx    = max(texSize - 1.0, 1.0);
    vec2 pixelCoord = clamp(uv, 0.0, 1.0) * maxIdx;
    ivec2 baseCoord = ivec2(floor(pixelCoord));
    vec2 f          = fract(pixelCoord);

    int maxCoord    = int(texSize) - 1;
    baseCoord       = clamp(baseCoord, ivec2(0), ivec2(maxCoord));
    ivec2 nextCoord = min(baseCoord + ivec2(1), ivec2(maxCoord));

    float h00 = texelFetch(tex, ivec3(baseCoord.x, baseCoord.y, int(layer)), 0).r;
    float h10 = texelFetch(tex, ivec3(nextCoord.x, baseCoord.y, int(layer)), 0).r;
    float h01 = texelFetch(tex, ivec3(baseCoord.x, nextCoord.y, int(layer)), 0).r;
    float h11 = texelFetch(tex, ivec3(nextCoord.x, nextCoord.y, int(layer)), 0).r;

    return mix(mix(h00, h10, f.x), mix(h01, h11, f.x), f.y);
}

vec3 getFogColor(vec3 rd)
{
    float skyDomeRadius = 5000.0;
    vec3 skyDir = normalize(iCamera + rd * skyDomeRadius);

    float h = max(skyDir.y, 0.0);

    float dayAmount    = clamp(sunDir.y * 0.5 + 0.5, 0.0, 1.0);
    float nightAmount  = 1.0 - dayAmount;
    float sunsetAmount = exp(-abs(sunDir.y) * 7.0);

    vec3 dayZenith     = vec3(0.08, 0.30, 0.80);
    vec3 dayHorizon    = vec3(0.70, 0.85, 1.00);
    vec3 sunsetZenith  = vec3(0.70, 0.25, 0.35);
    vec3 sunsetHorizon = vec3(1.00, 0.45, 0.10);
    vec3 nightZenith   = vec3(0.005, 0.010, 0.020);
    vec3 nightHorizon  = vec3(0.020, 0.030, 0.050);

    vec3 zenith  = mix(nightZenith, dayZenith, dayAmount);
    vec3 horizon = mix(nightHorizon, dayHorizon, dayAmount);

    zenith  = mix(zenith, sunsetZenith, sunsetAmount);
    horizon = mix(horizon, sunsetHorizon, sunsetAmount);

    vec3 sky = mix(horizon, zenith, pow(h, 0.35));

    float sunAmount = max(dot(rd, sunDir), 0.0);
    float sunGlow   = (sunDir.y >= -0.4) ? pow(sunAmount, 32.0) : 0.0;
    float sunDisk   = (sunDir.y >= 0.0)  ? pow(sunAmount, 2000.0) : 0.0;

    vec3 sunColor = mix(
        vec3(1.0, 0.95, 0.85),
        vec3(1.0, 0.45, 0.20),
        sunsetAmount
    );

    sky += sunColor * sunGlow * 0.6;
    sky += sunColor * sunDisk * 8.0;

    // Moon
    vec3 moonDir     = -sunDir;
    float moonAmount = max(dot(rd, moonDir), 0.0);
    float moonGlow   = (moonDir.y >= -0.4) ? pow(moonAmount, 20.0) : 0.0;
    float moonDisk   = (moonDir.y >= 0.0)  ? pow(moonAmount, 1500.0) : 0.0;
    vec3 moonColor   = vec3(0.8, 0.85, 1.0);

    sky += moonColor * moonGlow * 0.08 * nightAmount;
    sky += moonColor * moonDisk * 2.5 * nightAmount;

    // Atmospheric scattering & horizon glow
    float mie = pow(sunAmount, 8.0);
    sky += sunColor * mie * 0.25;

    float horizonGlow = pow(1.0 - h, 8.0);
    sky += sunsetHorizon * horizonGlow * sunsetAmount * 0.5;

    return sky;
}

float getCloudShadow(vec3 pos, vec3 sun_dir, float time)
{
    if (sun_dir.y < 0.15) return 1.0;

    float safeSunY = max(sun_dir.y, 0.05);
    float t = (u_cloud_height - pos.y) / safeSunY;
    if (t < 0.0) return 1.0;

    vec2 windDir2D  = normalize(u_wind_data.xz);
    vec2 windOffset = windDir2D * time * u_wind_data.w;

    vec3 cloudPos = pos + sun_dir * t;
    vec2 uv       = (cloudPos.xz + windOffset) * 0.0003;

    vec4 n           = texture(u_noisemap, uv);
    float rawDensity = n.r * 0.65 + n.g * 0.35;

    float density     = smoothstep(0.42, 0.78, rawDensity);
    float shadowMask  = smoothstep(0.0, 0.4, density);
    float horizonFade = smoothstep(0.0, 0.15, sun_dir.y);

    return mix(1.0, 0.5, shadowMask * horizonFade);
}

float waterWaveField(vec2 xz, float time, float detailFade)
{
    vec2 swellCoord = xz * 0.035 - vec2(time * 0.45, time * 0.30);
    float swell     = sin(swellCoord.x + cos(swellCoord.y * 1.15)) * 0.5 + 0.5;

    if (detailFade <= 0.001)
    {
        return swell * 0.4;
    }

    vec2 uv1 = xz * 0.006 - vec2(time * 0.0035, time * 0.0025);
    vec2 uv2 = xz * 0.016 + vec2(time * 0.0028, -time * 0.0040);

    vec4 n1 = texture(u_noisemap, uv1);
    vec4 n2 = texture(u_noisemap, uv2);

    float wave1 = mix(n1.g, n1.b, 0.55);
    float wave2 = mix(n2.b, n2.a, 0.45);

    return (swell * 0.35 + (wave1 * 0.6 + wave2 * 0.4) * 0.65) * detailFade;
}

vec3 getAnimatedWaterNormal(vec2 xz, float time, float dist)
{
    float detailFade = 1.0 - smoothstep(15.0, 140.0, dist);
    float normalFade = 1.0 - smoothstep(50.0, 380.0, dist);

    float eps = max(0.25, dist * 0.008);

    float hC = waterWaveField(xz, time, detailFade);
    float hX = waterWaveField(xz + vec2(eps, 0.0), time, detailFade);
    float hZ = waterWaveField(xz + vec2(0.0, eps), time, detailFade);

    float strength = mix(0.42, 0.08, smoothstep(10.0, 160.0, dist)) * normalFade;
    float nx = clamp((hC - hX) * strength / eps, -0.60, 0.60);
    float nz = clamp((hC - hZ) * strength / eps, -0.60, 0.60);

    return normalize(vec3(nx, 1.0, nz));
}

void main()
{
    if (v_is_skirt > 0.001)
    {
        discard;
    }

    vec3 cameraToFrag = v_worldPos - iCamera;
    float dist        = length(cameraToFrag);

    float terrainHeight = sampleSmoothHeight(u_heightmap, v_uv, v_texture_array_layer, u_texture_size);
    float waterDepth    = v_worldPos.y - terrainHeight;

    // Smoother shoreline contour using macro + coarse noise
    float shoreFade     = 1.0 - smoothstep(40.0, 220.0, dist);
    vec2  shoreUV       = v_worldPos.xz * 0.005 + vec2(iTime * 0.0020, -iTime * 0.0014);
    vec4  shoreSample   = texture(u_noisemap, shoreUV);
    float shoreSignal   = shoreSample.r * 0.45 + shoreSample.g * 0.40 + shoreSample.b * 0.15;
    float shoreWarp     = (shoreSignal - 0.5) * 0.65 * shoreFade;
    float perturbedDep  = waterDepth + shoreWarp;

    if (perturbedDep <= 0.0)
    {
        discard;
    }

    vec3 rayDir  = cameraToFrag / max(dist, 0.0001);
    vec3 viewDir = -rayDir;
    vec3 sDir    = sunDir;

    vec3 normal = getAnimatedWaterNormal(v_worldPos.xz, iTime, dist);

    vec3 deepWater  = vec3(0.015, 0.048, 0.068);
    vec3 shallowCol = vec3(0.032, 0.105, 0.095);
    vec3 foamColor  = vec3(0.78,  0.84,  0.86);

    float depthFactor = 1.0 - exp(-max(waterDepth, 0.0) * 0.22);
    vec3 mate = mix(shallowCol, deepWater, depthFactor);

    // Softer, wider foam using broader noise channels and wider smoothstep ramps
    vec2 foamUV     = v_worldPos.xz * 0.008 + vec2(iTime * 0.0022, iTime * 0.0016);
    vec4 foamSample = texture(u_noisemap, foamUV);
    float fNoise    = smoothstep(0.25, 0.78, foamSample.r * 0.35 + foamSample.g * 0.45 + foamSample.b * 0.20);

    float animPhase  = iTime * 1.3;
    float rippleRing = 0.5 + 0.5 * sin(perturbedDep * 5.2 - animPhase);
    float shoreBand  = (1.0 - smoothstep(0.02, 2.1, perturbedDep)) * (0.35 + 0.65 * fNoise) * 0.80;
    float lapBand    = (1.0 - smoothstep(0.3, 3.2, perturbedDep)) * smoothstep(0.35, 0.95, rippleRing * (0.45 + 0.65 * fNoise)) * 0.55;
    float crestFoam  = smoothstep(0.20, 0.45, v_waveHeight) * smoothstep(0.45, 0.88, fNoise) * smoothstep(0.5, 2.5, waterDepth) * 0.28;
    float foamFade   = 1.0 - smoothstep(120.0, 340.0, dist);
    float foamMask   = clamp((shoreBand + lapBand + crestFoam) * foamFade, 0.0, 1.0);

    mate = mix(mate, foamColor, foamMask);

    // Lighting
    float dayAmount    = clamp(sDir.y * 0.5 + 0.5, 0.0, 1.0);
    float sunsetAmount = exp(-abs(sDir.y) * 7.0);
    float wrap         = 0.25;
    float sunDif       = max(dot(normal, sDir) + wrap, 0.0) / (1.0 + wrap);
    sunDif             = pow(sunDif, 1.4);
    float moonDif      = max(dot(normal, -sDir), 0.0);
    vec3 sunLightCol   = mix(vec3(1.30, 1.15, 0.90), vec3(1.00, 0.45, 0.20), sunsetAmount);
    vec3 moonLightCol  = vec3(0.08, 0.12, 0.18);
    vec3 zenith        = mix(vec3(0.005, 0.010, 0.020), vec3(0.08, 0.30, 0.80), dayAmount);
    zenith             = mix(zenith, vec3(0.70, 0.25, 0.35), sunsetAmount);

    // Cloud shadow
    float cloudShadow = getCloudShadow(v_worldPos, sDir, iTime);

    vec3 light = vec3(0.0);
    light += sunDif * sunLightCol * cloudShadow;
    light += moonDif * moonLightCol;
    light += zenith * 0.55;
    light += mix(vec3(0.03, 0.035, 0.04), zenith, max(normal.y, 0.0)) * 0.45;

    vec3 waterLit = mate * light;

    vec3 reflDir = reflect(-viewDir, normal);
    reflDir.y    = max(reflDir.y, 0.02);
    vec3 skyRefl = getFogColor(reflDir) * mix(0.65, 1.0, cloudShadow);

    // Schlick Fresnel
    float cosTheta = clamp(dot(normal, viewDir), 0.0, 1.0);
    float fresnel  = 0.02 + 0.98 * pow(1.0 - cosTheta, 5.0);
    fresnel        = clamp(fresnel * 0.85 * (1.0 - foamMask * 0.75), 0.0, 0.92);

    // Specular highlighting
    vec3 halfVec   = normalize(sDir + viewDir);
    float specPow  = pow(max(dot(normal, halfVec), 0.0), 160.0);
    float specGain = mix(0.20, 0.12, foamMask);
    vec3 specLight = specPow * specGain * sunLightCol * cloudShadow;

    vec3 col = mix(waterLit, skyRefl, fresnel) + specLight;

    // Far terrain less saturated
    float distant   = smoothstep(100.0, 500.0, dist);
    float luminance = dot(col, vec3(0.299, 0.587, 0.114));
    col = mix(col, vec3(luminance), distant * 0.15);

    // Tone mapping
    col = col / (col + vec3(1.0));

    // Fog evalulation
    float heightFog = exp(-max(v_worldPos.y, 0.0) * 0.015);
    float mistFog   = (1.0 - exp(-dist * 0.00015)) * heightFog;
    float distFog   = smoothstep(u_fog_start, u_fog_end, dist);
    float totalFog  = clamp(max(mistFog, distFog), 0.0, 1.0);

    // Evalulate only if fog is visible
    if (totalFog > 0.001)
    {
        col = mix(col, getFogColor(rayDir), totalFog);
    }

    // Gamma correction
    col = max(col, vec3(0.0));
    col = pow(col, vec3(0.4545));

    float alpha = smoothstep(0.0, 1.1, perturbedDep) * 0.78 + foamMask * 0.22;
    alpha = clamp(alpha, 0.0, 1.0);

    FragColor = vec4(col, alpha);
}
