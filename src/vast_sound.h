#ifndef VAST_SOUND_H
#define VAST_SOUND_H

/* #############################################################################
 * # [SECTION] Dependencies
 * #############################################################################
 */
#include "vast_types.h"      /* Basic types (u8, u32, ...)    */
#include "vast_profiler.h"   /* Profiler Metrics              */
#include "vast_math_basic.h" /* General math functions        */
#include "vast.h"            /* Platform State                */
#include "vast_state.h"      /* Vast State                    */

/* #############################################################################
 * # [SECTION] Structs and Data
 * #############################################################################
 */
typedef enum vast_sound_note
{
    VAST_SOUND_NOTE_C = 0,
    VAST_SOUND_NOTE_CS,
    VAST_SOUND_NOTE_D,
    VAST_SOUND_NOTE_DS,
    VAST_SOUND_NOTE_E,
    VAST_SOUND_NOTE_F,
    VAST_SOUND_NOTE_FS,
    VAST_SOUND_NOTE_G,
    VAST_SOUND_NOTE_GS,
    VAST_SOUND_NOTE_A,
    VAST_SOUND_NOTE_AS,
    VAST_SOUND_NOTE_B,
    VAST_SOUND_NOTE_COUNT

} vast_sound_note;

static f32 vast_sound_note_frequencies_440hz[VAST_SOUND_NOTE_COUNT] = {
    261.6256f, /* C4  */
    277.1826f, /* C#4 */
    293.6648f, /* D4  */
    311.1270f, /* D#4 */
    329.6276f, /* E4  */
    349.2282f, /* F4  */
    369.9944f, /* F#4 */
    391.9954f, /* G4  */
    415.3047f, /* G#4 */
    440.0000f, /* A4  */
    466.1638f, /* A#4 */
    493.8833f  /* B4  */
};

/* #############################################################################
 * # [SECTION] Sound Helper Functions
 * #############################################################################
 */
VAST_API VAST_INLINE f32 vast_sound_note_to_hz(vast_sound_note note, i32 octave)
{
    f32 note_hz = vast_sound_note_frequencies_440hz[note];
    i32 shift = octave - 4;

    if (shift > 0)
    {
        note_hz *= (f32)(1 << shift);
    }
    else if (shift < 0)
    {
        note_hz /= (f32)(1 << (-shift));
    }

    return note_hz;
}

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

        f32 tone_hz = vast_sound_note_to_hz(VAST_SOUND_NOTE_C, 4) + (state->camera.position.y * 0.25f);

        i16 *sample_out = sound->samples;
        u32 sample_index;

        f32 step = 2.0f * VAST_PI * (f32)tone_hz / (f32)sound->samples_per_second;

        VAST_PROFILER_BEGIN(sound_play);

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

        VAST_PROFILER_END(sound_play);
    }
}

#endif /* VAST_SOUND_H */