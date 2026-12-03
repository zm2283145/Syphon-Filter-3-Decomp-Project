#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_ame.c, SF2 retail 0x800F87E4); names from the SF2 SYPHON.MAP. */

void snd_AMEFunctionsNeeded(void)
{
    extern uint32_t gLockMasterTick[2];
    extern SfAddress g_sndproc_AMEFunction[2];
    extern uint32_t sf_ame_word_8011F394;
    extern uint8_t snd_AMEFunction[];
    gLockMasterTick[0] = 1;
    g_sndproc_AMEFunction[0] = (SfAddress)(uintptr_t)snd_AMEFunction;
    sf_ame_word_8011F394 = 0;
    ((void (*)(uint32_t, uint32_t))(uintptr_t)snd_AMEFunction)(0, 0);
    gLockMasterTick[0] = 0;
}
