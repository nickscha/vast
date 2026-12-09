#version 330 core

in vec2 v_uv;

out vec4 FragColor;

uniform vec3      iResolution;
uniform float     iTime;
uniform vec3      cameraPos;
uniform mat3      cameraBasis; /* right, up, forward */
uniform vec3      sunDir;
uniform sampler2D u_noisemap; // tileable noise texture: R=macro, G=coarse, B=fine, A=micro

const vec3  wind_dir    = vec3(1.0, 0.0, 1.0);   
const float wind_speed  = 30.0;
const float cloudHeight = 1200.0;

float hash3D(vec3 p) 
{
    return fract(sin(dot(p, vec3(127.1, 311.7, 74.7))) * 43758.5453123);
}

float hash(vec2 p) 
{
    return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}

vec4 getClouds(vec3 ro, vec3 rd) 
{
    if (rd.y < 0.001) return vec4(0.0);

    float dayVisibility = smoothstep(-0.1, 0.2, sunDir.y);
    if (dayVisibility <= 0.001) return vec4(0.0);

    float t = (cloudHeight - ro.y) / rd.y;
    if (t < 0.0) return vec4(0.0);

    vec2 windDir2D = normalize(wind_dir.xz);
    vec2 windOffset = windDir2D * iTime * wind_speed;

    vec3 cloudPos = ro + rd * t;
    vec2 uv = (cloudPos.xz + windOffset) * 0.0003;

    vec4 n0 = texture(u_noisemap, uv);
    float rawDensity = n0.r * 0.60 + n0.g * 0.28 + n0.b * 0.12;
    float density = smoothstep(0.42, 0.78, rawDensity);
    if (density <= 0.001) return vec4(0.0);

    vec2 sunOffset = sunDir.xz * 0.08;
    vec4 nSun = texture(u_noisemap, uv + sunOffset);
    float densityTowardsSun = smoothstep(0.42, 0.78, nSun.r * 0.60 + nSun.g * 0.28 + nSun.b * 0.12);

    float lightAbsorption = clamp((density - densityTowardsSun) * 3.5, 0.0, 1.0);
    float dayAmount = clamp(sunDir.y * 0.5 + 0.5, 0.0, 1.0);
    float sunsetAmount = exp(-abs(sunDir.y) * 7.0);

    vec3 sunColor = mix(vec3(1.0, 0.95, 0.85), vec3(1.0, 0.45, 0.20), sunsetAmount);
    vec3 ambientDark = mix(vec3(0.02, 0.03, 0.05), vec3(0.20, 0.25, 0.35), dayAmount);
    vec3 cloudLit = sunColor * mix(0.5, 1.2, dayAmount);
    vec3 cloudColor = mix(cloudLit, ambientDark, lightAbsorption);

    float sunDot = max(dot(rd, sunDir), 0.0);
    float s2 = sunDot * sunDot;
    float s4 = s2 * s2;
    float s8 = s4 * s4;
    float silverLining = s8 * (1.0 - lightAbsorption);
    cloudColor += sunColor * silverLining * 0.8;

    float horizonFade = smoothstep(0.02, 0.25, rd.y);
    float distFade = exp(-t * 0.00008);
    float finalAlpha = density * horizonFade * distFade * dayVisibility;

    return vec4(cloudColor, finalAlpha);
}

vec3 getNightSky(vec3 rd, vec3 skyBg, float nightAmount)
{
    if (nightAmount <= 0.001 || rd.y <= 0.01) 
    {
        return vec3(0.0);
    }

    float s = sin(iTime * 0.003);
    float c = cos(iTime * 0.003);

    vec3 dir = vec3(
        rd.x * c - rd.z * s,
        rd.y,
        rd.x * s + rd.z * c
    );

    float horizonFade = smoothstep(0.01, 0.22, rd.y);
    float skyLuma = dot(skyBg, vec3(0.2126, 0.7152, 0.0722));
    float visibility = nightAmount * horizonFade * clamp(1.0 - skyLuma * 4.0, 0.0, 1.0);
    
    if (visibility <= 0.001) 
    {
        return vec3(0.0);
    }

    vec3 mwNormal = normalize(vec3(-0.35, 0.86, 0.37));
    float planeDist = abs(dot(dir, mwNormal));
    float mwBand = exp(-planeDist * planeDist * 18.0);

    vec2 mwUV1 = dir.xz * 0.55 + vec2(0.13, 0.27);
    vec2 mwUV2 = dir.zy * 0.85 + vec2(0.61, 0.49);
    vec4 mwN1 = texture(u_noisemap, mwUV1);
    vec4 mwN2 = texture(u_noisemap, mwUV2);

    float mwClouds = smoothstep(0.30, 0.85, mwN1.r * 0.60 + mwN1.g * 0.40);
    float dustLane = 1.0 - smoothstep(0.45, 0.78, mwN2.g * 0.65 + mwN2.b * 0.35) * 0.65;
    float mwStrength = mwBand * (0.25 + 0.75 * mwClouds) * dustLane;

    vec3 mwWarm = vec3(0.16, 0.13, 0.10);
    vec3 mwCool = vec3(0.09, 0.13, 0.22);
    vec3 milkyWayCol = mix(mwWarm, mwCool, clamp(mwN1.g, 0.0, 1.0)) * mwStrength * 0.55;

    return milkyWayCol * visibility;
}

vec3 getSky(vec3 rd)
{
    float skyDomeRadius = 5000.0; 
    vec3 skyPos = cameraPos + rd * skyDomeRadius;
    vec3 skyDir = normalize(skyPos);

    float h = max(skyDir.y, 0.0);

    float dayAmount = clamp(sunDir.y * 0.5 + 0.5, 0.0, 1.0);
    float nightAmount = 1.0 - dayAmount;
    float sunsetAmount = exp(-abs(sunDir.y) * 7.0);

    /* Colors */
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
    
    /* Sun */
    float sunAmount = max(dot(rd, sunDir), 0.0);
    float sunGlow   = pow(sunAmount, 32.0);
    float sunDisk   = pow(sunAmount, 2000.0);

    vec3 sunColor = mix(
        vec3(1.0, 0.95, 0.85),
        vec3(1.0, 0.45, 0.20),
        sunsetAmount
    );

    sky += sunColor * sunGlow * 0.6;
    sky += sunColor * sunDisk * 8.0;
    
    /* Moon */
    vec3 moonDir = -sunDir;

    float moonAmount = max(dot(rd, moonDir), 0.0);
    float moonDisk   = pow(moonAmount, 1500.0);
    float moonGlow   = pow(moonAmount, 20.0);
    vec3 moonColor   = vec3(0.8, 0.85, 1.0);

    sky += moonColor * moonGlow * 0.08 * nightAmount;
    sky += moonColor * moonDisk * 2.5 * nightAmount;

    /* Atmospheric Scattering & Horizon Glow */
    float mie = pow(sunAmount, 8.0);
    sky += sunColor * mie * 0.25;

    float horizonGlow = pow(1.0 - h, 8.0);
    sky += sunsetHorizon * horizonGlow * sunsetAmount * 0.5;

    /* Night Sky */
    float trueNightAmount = smoothstep(0.0, -0.2, sunDir.y);
    sky += getNightSky(rd, sky, trueNightAmount);

    /* Clouds */
    vec4 clouds = getClouds(cameraPos, rd);
    sky = mix(sky, clouds.rgb, clouds.a);
        
    return sky;
}

void main()
{
    vec2 uv = (gl_FragCoord.xy / iResolution.xy) * 2.0 - 1.0;
    uv.x *= iResolution.x / iResolution.y;

    vec3 rd = normalize(cameraBasis * vec3(uv, 1.0));
    vec3 sky = getSky(rd);

    sky = pow(sky, vec3(1.0 / 2.2));

    float noise = hash(gl_FragCoord.xy);
    sky += (noise - 0.5) / 255.0;

    FragColor = vec4(sky, 1.0);
}