#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800F928C); names from the SF2 SYPHON.MAP. */

void snd_ProcessXATick(void)
{
    extern SfAddress gUserXACallback;
    extern int32_t gUserXACallbackFrame;
    extern uint32_t gUserXACallbackData;
    extern uint32_t sf_xa_word_8011F3A4;
    SfAddress callback;
    int32_t position;
    if (gUserXACallback) {
        callback = gUserXACallback;
        if (gUserXACallbackFrame == -1 && !(snd_PlayingXA() || sf_xa_word_8011F3A4)) {
            gUserXACallback = 0;
            ((void (*)(int32_t, int32_t, uint32_t))(uintptr_t)callback)(gUserXACallbackFrame, -1, gUserXACallbackData);
        } else if (gUserXACallbackFrame != -1) {
            if (snd_PlayingXA() || sf_xa_word_8011F3A4) {
                position = snd_GetXAPos();
                if (position >= gUserXACallbackFrame) {
                    gUserXACallback = 0;
                    ((void (*)(int32_t, int32_t, uint32_t))(uintptr_t)callback)(gUserXACallbackFrame, position, gUserXACallbackData);
                }
            } else {
                gUserXACallback = 0;
                ((void (*)(int32_t, int32_t, uint32_t))(uintptr_t)callback)(gUserXACallbackFrame, -1, gUserXACallbackData);
            }
        }
    }
}
