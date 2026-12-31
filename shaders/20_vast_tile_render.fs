#version 330 core

in float      v_is_dirty_pass;
in vec2       v_uv;
in vec3       v_worldPos;
in float      v_transition_factor;
flat in float v_texture_array_layer;

uniform int            u_visualization_mode;
uniform sampler2DArray u_normalmap;
uniform sampler2D      u_noisemap; // tileable noise texture: R=macro, G=coarse, B=fine, A=micro
uniform float          u_grid_res;
uniform float          u_tile_size;
uniform vec4           u_wind_data; // x,y,z = wind direction, w = wind_speed
uniform float          u_cloud_height;
uniform float          u_water_heigth;
uniform float          u_fog_start;
uniform float          u_fog_end;

uniform vec3  iResolution;
uniform vec3  iMouse;
uniform float iTime;
uniform vec3  sunDir;
uniform vec3  iCamera;
uniform vec3  iViewDir;

out vec4 FragColor;

float hash(int n) 
{
    n = (n << 13) ^ n;
    return float((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 2147483647.0;
}

vec3 hsv2rgb(vec3 c) 
{
    vec4 K = vec4(1.0, 2.0 / 3.0, 1.0 / 3.0, 3.0);
    vec3 p = abs(fract(c.xxx + K.xyz) * 6.0 - K.www);
    return c.z * mix(K.xxx, clamp(p - K.xxx, 0.0, 1.0), c.y);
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

    vec2 windDir2D = normalize(u_wind_data.xz);
    vec2 windOffset = windDir2D * iTime * u_wind_data.w;

    vec3 cloudPos = pos + sun_dir * t;
    vec2 uv = (cloudPos.xz + windOffset) * 0.0003;

    vec4 n = texture(u_noisemap, uv);
    float rawDensity = n.r * 0.65 + n.g * 0.35;

    float density = smoothstep(0.42, 0.78, rawDensity);
    float shadowMask = smoothstep(0.0, 0.4, density);
    float horizonFade = smoothstep(0.0, 0.15, sun_dir.y);

    return mix(1.0, 0.5, shadowMask * horizonFade);
}

vec3 getMaterialGrass(vec4 n)
{
    float grassLarge     = n.r; // macro
    float grassMedium    = n.g; // coarse
    float grassFine      = mix(n.b, n.a, 0.35); // fine + micro
    float grassVariation = grassLarge * 0.50 + grassMedium * 0.35 + grassFine * 0.15;

    vec3 grassDeep   = vec3(0.035, 0.075, 0.018);
    vec3 grassGreen  = vec3(0.060, 0.120, 0.025);
    vec3 grassOlive  = vec3(0.105, 0.125, 0.035);
    vec3 grassYellow = vec3(0.160, 0.135, 0.045);
    vec3 grassBrown  = vec3(0.120, 0.080, 0.035);

    float dryNoise   = fract(n.g * 1.73 + n.b * 0.61);
    float dryMask    = smoothstep(0.48, 0.72, dryNoise);

    vec3 matGrass = mix(grassDeep, grassGreen, smoothstep(0.15, 0.55, grassVariation));
    matGrass = mix(matGrass, grassOlive, smoothstep(0.40, 0.70, grassVariation));
    matGrass = mix(matGrass, grassYellow, smoothstep(0.65, 0.90, grassVariation));
    matGrass = mix(matGrass, grassBrown, dryMask * 0.45);
    matGrass *= 0.94 + grassFine * 0.12;

    return matGrass;
}

vec3 getMaterialRock(vec4 n)
{
    float largeNoise  = n.r; // macro
    float mediumNoise = n.g; // coarse
    float fineNoise   = mix(n.b, n.a, 0.40); // fine + micro
    float variation   = largeNoise * 0.55 + mediumNoise * 0.30 + fineNoise * 0.15;

    vec3 rockDark  = vec3(0.09,  0.085, 0.08);
    vec3 rockLight = vec3(0.16,  0.15,  0.14);
    vec3 rockWarm  = vec3(0.17,  0.125, 0.095);
    vec3 rockCool  = vec3(0.105, 0.115, 0.12);
    vec3 rockPale  = vec3(0.19,  0.18,  0.16);

    vec3 rock = mix(rockDark, rockLight, smoothstep(0.25, 0.75, variation));

    float warmMask = smoothstep(0.48, 0.75, fract(n.r * 1.37 + n.g * 0.43));
    float coolMask = smoothstep(0.55, 0.80, fract(n.g * 1.61 + n.b * 0.29));
    float paleMask = smoothstep(0.68, 0.88, fract(n.b * 1.83 + n.a * 0.53));

    rock = mix(rock, rockWarm, warmMask * 0.30);
    rock = mix(rock, rockCool, coolMask * 0.20);
    rock = mix(rock, rockPale, paleMask * 0.25);
    rock *= 0.96 + fineNoise * 0.08;

    return rock;
}

vec3 getMaterialSnow(vec4 n)
{
    float driftLarge  = n.r;
    float driftMedium = n.g;
    float snowGrain   = mix(n.b, n.a, 0.45);

    vec3 snowBase = vec3(0.89, 0.91, 0.94);
    vec3 snowCool = vec3(0.80, 0.85, 0.93);
    vec3 snowWarm = vec3(0.95, 0.94, 0.91);

    float coolPatch = smoothstep(0.35, 0.75, driftLarge * 0.65 + driftMedium * 0.35);
    float warmPatch = smoothstep(0.55, 0.85, fract(n.r * 1.29 + n.g * 0.47));

    vec3 snow = mix(snowBase, snowCool, coolPatch * 0.30);
    snow = mix(snow, snowWarm, warmPatch * 0.25);
    snow *= 0.96 + snowGrain * 0.06;

    return snow;
}

vec3 getMaterialSand(vec4 n)
{
    float sandMacro  = n.r;
    float sandCoarse = n.g;
    float sandFine   = mix(n.b, n.a, 0.40);

    vec3 sandGolden = vec3(0.62, 0.50, 0.27);
    vec3 sandPale   = vec3(0.70, 0.60, 0.38);
    vec3 sandWarm   = vec3(0.56, 0.42, 0.20);
    vec3 sandWet    = vec3(0.32, 0.25, 0.14);

    float palePatch = smoothstep(0.45, 0.80, sandMacro * 0.6 + sandCoarse * 0.4);
    float warmPatch = smoothstep(0.45, 0.78, fract(n.g * 1.53 + n.b * 0.37));

    vec3 sand = mix(sandGolden, sandPale, palePatch * 0.45);
    sand = mix(sand, sandWarm, warmPatch * 0.35);
    sand *= 0.93 + sandFine * 0.12;

    float wetMask = 1.0 - smoothstep(-0.5, 0.25, v_worldPos.y);
    sand = mix(sand, sandWet, wetMask * 0.55);

    return sand;
}

vec3 getMaterial(float height, float slope, out vec3 outRock, out float outSnowBlend) 
{
    vec2 mat_uv    = v_worldPos.xz / u_tile_size;
    vec4 mat_noise = texture(u_noisemap, mat_uv); // R=macro, G=coarse, B=fine, A=micro

    float sandWeight = 1.0 - smoothstep(u_water_heigth - 2.0, u_water_heigth + 3.0, height);
    float grassBlend = smoothstep(0.6, 0.8, slope) * (1.0 - sandWeight);
    float frostBlend = smoothstep(220.0, 260.0, height) * (1.0 - sandWeight);
    float snowBlend  = max(smoothstep(120.0, 180.0, height) * smoothstep(0.5, 0.8, slope) * (1.0 - sandWeight), frostBlend);

    /* rock is default */
    float rockWeight = clamp(1.0 - max(sandWeight, max(grassBlend, snowBlend)), 0.0, 1.0);

    vec3 mate = vec3(0.0);
    outRock   = vec3(0.0);

    /* calculate material only when needed */
    if (rockWeight > 0.001)
    {
        outRock = getMaterialRock(mat_noise);
        mate   += outRock * rockWeight;
    }

    if (grassBlend > 0.001)
    {
        mate += getMaterialGrass(mat_noise) * grassBlend;
    }

    if (snowBlend > 0.001)
    {
        mate += getMaterialSnow(mat_noise) * snowBlend;
    }

    if (sandWeight > 0.001)
    {
        mate += getMaterialSand(mat_noise) * sandWeight;
    }

    mate *= mix(0.94, 1.06, mat_noise.b); // mix with fine detail

    outSnowBlend  = snowBlend;

    return mate;
}

vec3 getLight(
    vec3  worldPos,
    vec3  normal,
    vec3  viewDir,
    vec3  sDir,
    vec3  matRock,
    float snowBlend,
    float cloudShadow,
    out float outSunFacing
)
{
    float slope        = normal.y;
    float dayAmount    = clamp(sDir.y * 0.5 + 0.5, 0.0, 1.0);
    float sunsetAmount = exp(-abs(sDir.y) * 7.0);

    vec3 mDir = -sDir;

    float sunVisibility = smoothstep(-0.08, 0.05, sDir.y);

    float wrap   = 0.2;
    float sunDif = max(dot(normal, sDir) + wrap, 0.0) / (1.0 + wrap);
          sunDif = pow(sunDif, 1.5) * sunVisibility;

    float moonVisibility = smoothstep(-0.08, 0.05, mDir.y);
    float moonDif        = max(dot(normal, mDir), 0.0) * moonVisibility;

    outSunFacing = sunDif * sunDif;

    vec3 sunLightCol  = mix(vec3(1.30, 1.15, 0.90), vec3(1.0, 0.45, 0.20), sunsetAmount);
    vec3 moonLightCol = vec3(0.08, 0.12, 0.18);

    vec3 zenith = mix(vec3(0.005, 0.010, 0.020), vec3(0.08, 0.30, 0.80), dayAmount);
         zenith = mix(zenith, vec3(0.70, 0.25, 0.35), sunsetAmount);

    float skyDome  = smoothstep(-0.2, 0.2, normal.y);
    float bounce   = max(dot(normal, vec3(-sDir.x, 0.0, -sDir.z)), 0.0);
    float cavityAO = smoothstep(-0.2, 0.8, normal.y);

    float steepness  = clamp(1.0 - slope, 0.0, 1.0);
    float ndotl      = max(dot(normal, sDir), 0.0);
    float fakeShadow = pow(ndotl, mix(0.5, 1.0, steepness));

    vec3 light = vec3(0.0);

    light += sunDif  * fakeShadow * sunLightCol * cloudShadow;
    light += moonDif * moonLightCol;
    light += skyDome * zenith * 0.6 * cavityAO;
    light += bounce  * zenith * 0.2;

    // Ground bounce coloring
    float up           = max(normal.y, 0.0);
    float down         = max(-normal.y, 0.0);
    vec3  skyLight     = mix(vec3(0.03, 0.035, 0.04), zenith, up);
    vec3  groundBounce = vec3(0.025, 0.018, 0.012) * down;

    light += skyLight * 0.6;
    light += groundBounce;

    // Specular highlighting
    vec3  halfVector = normalize(sDir + viewDir);
    float specAmount = pow(max(dot(normal, halfVector), 0.0), 16.0) * sunVisibility;
    float rockSpec   = matRock.r * 0.5;
    float snowSpec   = snowBlend * 0.8;
    float totalSpec  = mix(rockSpec, snowSpec, snowBlend);

    light += specAmount * totalSpec * sunLightCol * cloudShadow;

    return light;
}

void main()
{
    /* Base data */
    vec3 normal    = texture(u_normalmap, vec3(v_uv, v_texture_array_layer)).rgb * 2.0 - 1.0;
    float slope    = normal.y;
    float height   = v_worldPos.y;
    
    /* Get material color */
    vec3 matRock     = vec3(0.0);
    float snowBlend  = 0.0;
    vec3 mate        = getMaterial(height, slope, matRock, snowBlend);

    /* Distance Info */
    vec3  cameraToFragment = v_worldPos - iCamera;
    vec3  rayDir           = normalize(cameraToFragment);
    float dist             = length(cameraToFragment);
    vec3  viewDir          = -rayDir;

    float cloudShadow = getCloudShadow(v_worldPos, sunDir, iTime);
    float sunFacing   = 0.0;
    vec3  light       = getLight(v_worldPos, normal, viewDir, sunDir, matRock, snowBlend, cloudShadow, sunFacing);

    mate *= 1.0 + sunFacing * 0.08;

    vec3 col = mate * light;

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

    if (u_visualization_mode == 0) 
    {
        FragColor = vec4(col, 1.0);
    } 
    else if (u_visualization_mode  == 1) 
    {
        FragColor = vec4(normal * 0.5 + 0.5, 1.0); /* map normal to 0 - 1 range */
    }  
    else if (u_visualization_mode == 2) 
    {
        FragColor = v_is_dirty_pass > 0.5 ? vec4(1.0, 0.1, 0.1, 1.0) : vec4(col, 1.0);
    }  
    else if (u_visualization_mode == 3) 
    {
        FragColor = vec4(cloudShadow, cloudShadow, cloudShadow, 1.0);
    } 
    else if (u_visualization_mode == 4) 
    {
        float hue   = hash(gl_PrimitiveID + 42);
        vec3  hsv   = vec3(hue, 0.70, 0.85);
        vec3  color = hsv2rgb(hsv);

        if(v_is_dirty_pass > 0.5) 
        {
            color.r = 1.0;
        }

        FragColor = vec4(color, 1.0);
    } 
}