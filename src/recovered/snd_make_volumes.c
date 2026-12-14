/* Adapted from the MIT SF2 team source src/recovered/snd_make_volumes.c.
 * FORCED: register bindings, empty lifetime constraints and byte indexing
 * into gPanTable. The scaling and sign calculations are entirely C. */
#include "sf3/recovered.h"

void snd_MakeVolumes(int32_t bank_volume, int32_t volume, int32_t pan, int32_t program_volume,
                     int32_t program_pan, int32_t tone_volume, int32_t tone_pan, int16_t *out)
{
    extern int16_t gStereoOrMono;
    extern const int16_t sndPanCoefficients[180][2];
    int32_t amplitude;
    register int16_t *output __asm__("$9");
    int32_t left;
    int32_t right;
    int32_t old_right;
    register int32_t left_abs __asm__("$5");
    register int32_t right_abs __asm__("$4");
    int32_t polarity;
    int32_t first_half;
#define KEEP_INT(n) __asm__("" : "=r"(n) : "0"(n))
#define MIX_PAIR(first_out, second_out, old_sample)                                                          \
    do {                                                                                                     \
        const int16_t *base = &sndPanCoefficients[0][0];                                                     \
        int offset;                                                                                          \
        const int16_t *pair;                                                                                 \
        register int first __asm__("$4");                                                                    \
        int second;                                                                                          \
        __asm__("" : "=r"(pan) : "0"(pan), "r"(base));                                                       \
        offset = pan * 4;                                                                                    \
        pair = (const int16_t *)(offset + (uintptr_t)base);                                                  \
        first = amplitude * pair[0];                                                                         \
        second = amplitude * pair[1];                                                                        \
        (first_out) = first / 16383;                                                                         \
        (old_sample) = output[0];                                                                            \
        (second_out) = second / 16383;                                                                       \
    } while (0)
    amplitude = volume * 129;
    amplitude = (amplitude * tone_volume) / 127;
    amplitude = (amplitude * program_volume) / 127;
    amplitude = (amplitude * bank_volume) / 127;
    output = out;
    KEEP_INT(output);
    if (amplitude == 0) {
        output[0] = 0;
        output[1] = 0;
        return;
    }
    if (gStereoOrMono == 1) {
        output[0] = amplitude;
        output[1] = amplitude;
        return;
    }
    pan += tone_pan + program_pan;
    if (pan >= 360)
        pan -= 360;
    if (pan < 270)
        pan += 90;
    else
        pan -= 270;

    first_half = pan < 180;
    KEEP_INT(first_half);
    if (first_half) {
        register int32_t first_sample __asm__("$4");
        int32_t sign_sample;
        MIX_PAIR(left, right, first_sample);
        if (first_sample < 0) {
            sign_sample = output[1];
            KEEP_INT(sign_sample);
            if (sign_sample < 0) {
                left = -left;
                right = -right;
            }
            KEEP_INT(sign_sample);
            if (sign_sample >= 0)
                goto adjust_phase;
        }
        if (output[0] >= 0 && output[1] < 0) {
        adjust_phase:
            amplitude = output[0];
            old_right = output[1];
            left_abs = amplitude;
            if (amplitude < 0) {
                left_abs = -left_abs;
                KEEP_INT(left_abs);
            }
            right_abs = old_right;
            if (old_right < 0) {
                right_abs = -right_abs;
                KEEP_INT(right_abs);
            }
            KEEP_INT(right_abs);
            /* Keep each divisor live until its quotient becomes the shared sign. */
            if (right_abs < left_abs) {
                int q = amplitude / left_abs;
                __asm__("" : "=r"(polarity) : "0"(q), "r"(left_abs));
            } else {
                int q = old_right / right_abs;
                __asm__("" : "=r"(polarity) : "0"(q), "r"(right_abs));
            }
            left *= polarity;
            right *= polarity;
        }
    } else {
        register int32_t first_sample __asm__("$4");
        pan -= 180;

        MIX_PAIR(right, left, first_sample);
        if (first_sample >= 0 && output[1] >= 0) {
            first_half = right < left;
            goto phase_test;
        }
        if (output[0] >= 0)
            goto reverse_right;
        if (output[1] < 0) {
            first_half = left < right;
        phase_test:
            if (first_half)
                goto reverse_right;
        }
        left = -left;
        goto save;
    reverse_right:
        right = -right;
    }
save:
    output[0] = left;
    output[1] = right;
#undef MIX_PAIR
#undef KEEP_INT
}
