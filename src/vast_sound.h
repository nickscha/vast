#ifndef VAST_SOUND_H
#define VAST_SOUND_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"      /* Basic types (u8, u32, ...)    */
#include "vast_math_basic.h" /* General math functions        */
#include "vast.h"            /* Platform State                */
#include "vast_state.h"      /* Vast State                    */

/* #############################################################################
 * # [SECTION] Sound Player
 * #############################################################################
 */
VAST_API VAST_INLINE void vast_sound_play(vast_platform_state *platform_state, vast_state *state)
{
    vast_platform_sound *sound = &platform_state->sound;

    if (sound->active)
    {
        static i16 tone_volume = 1000;
        static f32 tone_sine = 0.0f;
        
        i32 tone_hz = 256 + (i32) (state->camera.position.y * 0.25f);

        i16 *sample_out = sound->samples;
        u32 sample_index;

        f32 step = 2.0f * VAST_PI * (f32)tone_hz / (f32)sound->samples_per_second;

        for (sample_index = 0; sample_index < sound->samples_count; ++sample_index)
        {
            i16 SampleValue = (i16)(vast_sinf(tone_sine) * (f32)tone_volume);

            *sample_out++ = SampleValue;
            *sample_out++ = SampleValue;

            tone_sine += step;

            if (tone_sine >= VAST_PI2)
            {
                tone_sine -= VAST_PI2;
            }
            else if (tone_sine < 0.0f)
            {
                tone_sine += VAST_PI2;
            }
        }
    }
}

#endif /* VAST_SOUND_H */