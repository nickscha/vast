#ifndef VAST_MATH_BASIC_H
#define VAST_MATH_BASIC_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h" /* Basic types (u8, u32, ...)    */

/* #############################################################################
 * # [SECTION] Basic Math (Scalar)
 * #############################################################################
 */
#define VAST_PI 3.14159265358979323846f
#define VAST_PI2 6.28318530717958647692f
#define VAST_PI_HALF 1.57079632679489661923f
#define VAST_TAU 6.283185307f
#define VAST_SQRT3 1.7320508f
#define VAST_DEG_TO_RAD(deg) ((deg) * (VAST_PI / 180.0f))
#define VAST_RAD_TO_DEG(rad) ((rad) * (180.0f / VAST_PI))

#define VAST_SIN_LUT_SIZE 256

static f32 vast_sin_lut[VAST_SIN_LUT_SIZE] = {
    0.0000f, 0.0245f, 0.0491f, 0.0736f, 0.0980f, 0.1224f, 0.1467f, 0.1710f,
    0.1951f, 0.2191f, 0.2430f, 0.2667f, 0.2903f, 0.3137f, 0.3369f, 0.3599f,
    0.3827f, 0.4052f, 0.4276f, 0.4496f, 0.4714f, 0.4929f, 0.5141f, 0.5350f,
    0.5556f, 0.5758f, 0.5957f, 0.6152f, 0.6344f, 0.6532f, 0.6716f, 0.6895f,
    0.7071f, 0.7242f, 0.7409f, 0.7572f, 0.7730f, 0.7883f, 0.8032f, 0.8176f,
    0.8315f, 0.8449f, 0.8577f, 0.8701f, 0.8819f, 0.8932f, 0.9040f, 0.9142f,
    0.9239f, 0.9330f, 0.9415f, 0.9495f, 0.9569f, 0.9638f, 0.9700f, 0.9757f,
    0.9808f, 0.9853f, 0.9892f, 0.9925f, 0.9952f, 0.9973f, 0.9988f, 0.9997f,
    1.0000f, 0.9997f, 0.9988f, 0.9973f, 0.9952f, 0.9925f, 0.9892f, 0.9853f,
    0.9808f, 0.9757f, 0.9700f, 0.9638f, 0.9569f, 0.9495f, 0.9415f, 0.9330f,
    0.9239f, 0.9142f, 0.9040f, 0.8932f, 0.8819f, 0.8701f, 0.8577f, 0.8449f,
    0.8315f, 0.8176f, 0.8032f, 0.7883f, 0.7730f, 0.7572f, 0.7409f, 0.7242f,
    0.7071f, 0.6895f, 0.6716f, 0.6532f, 0.6344f, 0.6152f, 0.5957f, 0.5758f,
    0.5556f, 0.5350f, 0.5141f, 0.4929f, 0.4714f, 0.4496f, 0.4276f, 0.4052f,
    0.3827f, 0.3599f, 0.3369f, 0.3137f, 0.2903f, 0.2667f, 0.2430f, 0.2191f,
    0.1951f, 0.1710f, 0.1467f, 0.1224f, 0.0980f, 0.0736f, 0.0491f, 0.0245f,
    0.0000f, -0.0245f, -0.0491f, -0.0736f, -0.0980f, -0.1224f, -0.1467f, -0.1710f,
    -0.1951f, -0.2191f, -0.2430f, -0.2667f, -0.2903f, -0.3137f, -0.3369f, -0.3599f,
    -0.3827f, -0.4052f, -0.4276f, -0.4496f, -0.4714f, -0.4929f, -0.5141f, -0.5350f,
    -0.5556f, -0.5758f, -0.5957f, -0.6152f, -0.6344f, -0.6532f, -0.6716f, -0.6895f,
    -0.7071f, -0.7242f, -0.7409f, -0.7572f, -0.7730f, -0.7883f, -0.8032f, -0.8176f,
    -0.8315f, -0.8449f, -0.8577f, -0.8701f, -0.8819f, -0.8932f, -0.9040f, -0.9142f,
    -0.9239f, -0.9330f, -0.9415f, -0.9495f, -0.9569f, -0.9638f, -0.9700f, -0.9757f,
    -0.9808f, -0.9853f, -0.9892f, -0.9925f, -0.9952f, -0.9973f, -0.9988f, -0.9997f,
    -1.0000f, -0.9997f, -0.9988f, -0.9973f, -0.9952f, -0.9925f, -0.9892f, -0.9853f,
    -0.9808f, -0.9757f, -0.9700f, -0.9638f, -0.9569f, -0.9495f, -0.9415f, -0.9330f,
    -0.9239f, -0.9142f, -0.9040f, -0.8932f, -0.8819f, -0.8701f, -0.8577f, -0.8449f,
    -0.8315f, -0.8176f, -0.8032f, -0.7883f, -0.7730f, -0.7572f, -0.7409f, -0.7242f,
    -0.7071f, -0.6895f, -0.6716f, -0.6532f, -0.6344f, -0.6152f, -0.5957f, -0.5758f,
    -0.5556f, -0.5350f, -0.5141f, -0.4929f, -0.4714f, -0.4496f, -0.4276f, -0.4052f,
    -0.3827f, -0.3599f, -0.3369f, -0.3137f, -0.2903f, -0.2667f, -0.2430f, -0.2191f,
    -0.1951f, -0.1710f, -0.1467f, -0.1224f, -0.0980f, -0.0736f, -0.0491f, -0.0245f};

VAST_API VAST_INLINE f32 vast_sinf(f32 x)
{
    f32 index, frac;
    i32 i, i2;

    x -= VAST_PI2 * (f32)((i32)(x * (1.0f / VAST_PI2)));

    if (x < 0)
    {
        x += VAST_PI2;
    }

    index = x * (VAST_SIN_LUT_SIZE / VAST_PI2);
    i = (i32)index;
    frac = index - (f32)i;

    i &= (VAST_SIN_LUT_SIZE - 1);
    i2 = (i + 1) & (VAST_SIN_LUT_SIZE - 1);

    return vast_sin_lut[i] + frac * (vast_sin_lut[i2] - vast_sin_lut[i]);
}

VAST_API VAST_INLINE f32 vast_cosf(f32 x)
{
    return vast_sinf(x + VAST_PI_HALF);
}

VAST_API VAST_INLINE f32 vast_tanf(f32 x)
{
    return (vast_sinf(x) / vast_cosf(x));
}

VAST_API VAST_INLINE f32 vast_fmodf(f32 x, f32 y)
{
    f32 quotient;
    i32 i_quotient;
    f32 result;

    if (y == 0.0f)
    {
        return 0.0f;
    }

    /* 1. Calculate how many times y goes into x */
    quotient = x / y;

    /* 2. Truncate to integer */
    i_quotient = (i32)quotient;

    /* 3. Subtract the integer part of y from x */
    result = x - ((f32)i_quotient * y);

    return result;
}

#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-aliasing"
#pragma GCC diagnostic ignored "-Wuninitialized"
#elif defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4699) /* MSVC-specific aliasing warning */
#endif
VAST_API VAST_INLINE f32 vast_invsqrtf(f32 number)
{
    union
    {
        f32 f;
        i32 i;
    } conv;

    f32 x2, y;
    f32 threehalfs = 1.5F;

    x2 = number * 0.5F;
    conv.f = number;
    conv.i = 0x5f3759df - (conv.i >> 1); /* Magic number for approximation */
    y = conv.f;
    y = y * (threehalfs - (x2 * y * y)); /* One iteration of Newton's method */

    return (y);
}
#ifdef __GNUC__
#pragma GCC diagnostic pop
#elif defined(_MSC_VER)
#pragma warning(pop)
#endif

VAST_API VAST_INLINE f32 vast_sqrtf(f32 x)
{
    return x * vast_invsqrtf(x);
}

VAST_API VAST_INLINE f32 vast_absf(f32 x)
{
    union
    {
        f32 f;
        u32 i;
    } conv;

    conv.f = x;
    conv.i &= 0x7FFFFFFF; /* Clear the sign bit */

    return conv.f;
}

VAST_API VAST_INLINE i32 vast_absi(i32 v)
{
    return v < 0 ? -v : v;
}

VAST_API VAST_INLINE i32 vast_modi(i32 a, i32 b)
{
    i32 r = a % b;
    return r < 0 ? r + b : r;
}

VAST_API VAST_INLINE f32 vast_minf(f32 a, f32 b)
{
    return (a < b) ? a : b;
}

VAST_API VAST_INLINE i32 vast_mini(i32 a, i32 b)
{
    return a < b ? a : b;
}

VAST_API VAST_INLINE f32 vast_maxf(f32 a, f32 b)
{
    return (a > b) ? a : b;
}

VAST_API VAST_INLINE i32 vast_maxi(i32 a, i32 b)
{
    return a > b ? a : b;
}

VAST_API VAST_INLINE f32 vast_clampf(f32 x, f32 a, f32 b)
{
    f32 x1 = (x < a) ? a : x;
    return (x1 > b) ? b : x1;
}

VAST_API VAST_INLINE f32 vast_roundf(f32 v)
{
    /* round-to-nearest */
    return (v >= 0.0f) ? (f32)(i32)(v + 0.5f) : (f32)(i32)(v - 0.5f);
}

VAST_API VAST_INLINE f32 vast_lerpf(f32 a, f32 b, f32 t)
{
    return a + (b - a) * t;
}

VAST_API VAST_INLINE f32 vast_floorf(f32 x)
{
    i32 i = (i32)x;
    return (x < (f32)i) ? (f32)(i - 1) : (f32)i;
}

VAST_API VAST_INLINE f32 vast_ceilf(f32 x)
{
    i32 i = (i32)x;
    return (x > (f32)i) ? (f32)(i + 1) : (f32)i;
}

VAST_API VAST_INLINE f32 vast_remapf(f32 v, f32 in_min, f32 in_max, f32 out_min, f32 out_max)
{
    f32 t;

    if (in_max == in_min)
    {
        return out_min;
    }

    t = (v - in_min) / (in_max - in_min);

    if (t < 0.0f)
    {
        t = 0.0f;
    }

    if (t > 1.0f)
    {
        t = 1.0f;
    }

    return out_min + t * (out_max - out_min);
}

VAST_API VAST_INLINE f32 vast_signf(f32 x)
{
    if (x > 0.0f)
    {
        return 1.0f;
    }

    if (x < 0.0f)
    {
        return -1.0f;
    }

    return 0.0f;
}

VAST_API VAST_INLINE f32 vast_fractf(f32 x)
{
    return x - vast_floorf(x);
}

VAST_API VAST_INLINE f32 vast_smoothstepf(f32 edge0, f32 edge1, f32 x)
{
    f32 t = vast_clampf((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);

    return t * t * (3.0f - 2.0f * t);
}

VAST_API VAST_INLINE u8 vast_approx_eqf(f32 a, f32 b, f32 eps)
{
    return vast_absf(a - b) <= eps ? 1u : 0u;
}

VAST_API VAST_INLINE u32 vast_float_to_bits_u32(f32 x)
{
    u32 bits = 0u;
    u32 i;
    u8 *src = (u8 *)&x;
    u8 *dst = (u8 *)&bits;

    for (i = 0u; i < sizeof(f32); ++i)
    {
        dst[i] = src[i];
    }

    return bits;
}

VAST_API VAST_INLINE f32 vast_bits_to_float_u32(u32 bits)
{
    f32 x = 0.0f;
    u32 i;
    u8 *src = (u8 *)&bits;
    u8 *dst = (u8 *)&x;

    for (i = 0u; i < sizeof(f32); ++i)
    {
        dst[i] = src[i];
    }

    return x;
}

VAST_API VAST_INLINE u8 vast_is_finite_f32(f32 x)
{
    u32 bits = vast_float_to_bits_u32(x);
    return ((bits & 0x7F800000u) != 0x7F800000u) ? 1u : 0u;
}

VAST_API VAST_INLINE f32 vast_wrap_pi_f32(f32 angle)
{
    f32 k;

    if (!vast_is_finite_f32(angle))
    {
        return 0.0f;
    }

    if (vast_absf(angle) > 1e6f)
    {
        return 0.0f;
    }

    k = (f32)(i32)(angle * (1.0f / VAST_PI2));

    angle -= k * VAST_PI2;

    if (angle > VAST_PI)
    {
        angle -= VAST_PI2;
    }

    if (angle < -VAST_PI)
    {
        angle += VAST_PI2;
    }

    return angle;
}

VAST_API VAST_INLINE void vast_sincosf(f32 angle, f32 *out_s, f32 *out_c)
{
    f32 x = vast_wrap_pi_f32(angle);

    f32 sin_sign = 1.0f;
    f32 cos_sign = 1.0f;
    f32 x2, s, c;

    if (x > VAST_PI_HALF)
    {
        x = VAST_PI - x;
        cos_sign = -1.0f;
    }
    else if (x < -VAST_PI_HALF)
    {
        x = -VAST_PI - x;
        cos_sign = -1.0f;
    }

    x2 = x * x;
    s = x * (1.0f - x2 * (0.16666667f - x2 * (0.0083333333f - x2 * 0.0001984127f)));
    c = 1.0f - x2 * (0.5f - x2 * (0.0416666667f - x2 * 0.0013888889f));

    if (out_s)
    {
        *out_s = s * sin_sign;
    }

    if (out_c)
    {
        *out_c = c * cos_sign;
    }
}

VAST_API VAST_INLINE f32 vast_atan2f(f32 y, f32 x)
{
    f32 abs_y = vast_absf(y) + 1e-10f;
    f32 angle;

    if (x >= 0.0f)
    {
        f32 r = (x - abs_y) / (x + abs_y);
        angle = VAST_PI * 0.25f - VAST_PI * 0.25f * r;
    }
    else
    {
        f32 r = (x + abs_y) / (abs_y - x);
        angle = VAST_PI * 0.75f - VAST_PI * 0.25f * r;
    }

    return (y < 0.0f) ? -angle : angle;
}

VAST_API VAST_INLINE f32 vast_asinf(f32 x)
{
    x = vast_clampf(x, -1.0f, 1.0f);

    return vast_atan2f(x, vast_sqrtf(1.0f - x * x));
}

#endif /* VAST_MATH_BASIC_H */