#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_system.c, SF2 retail 0x800FAC6C); names from the SF2 SYPHON.MAP. */

int32_t snd_StartSoundSystem(int32_t mode)
{
    extern int32_t gTickMode;
    extern int32_t gTickRate;
    extern int32_t gMicsPerTick;
    extern uint32_t gLockMasterTick;
    void StoreMyGP(void);
    void snd_SRAMInitMalloc(void);
    void snd_InitEventEngine(void);
    void SpuInit(void);
    int32_t previous = gTickMode;
    int32_t rate, result;
    if (previous != -1)
        return -5;
    StoreMyGP();
    snd_SRAMInitMalloc();
    snd_InitLoader();
    snd_InitVoiceAllocator();
    snd_InitEventEngine();
    SpuInit();
    gTickMode = mode;
    rate = snd_GetTickRate();
    gTickRate = rate;
    gMicsPerTick = 100000000 / (rate * 999 / 10);
    result = snd_InstallSoundTick();
    if (result != 0) {
        gTickMode = previous;
        return result;
    }
    snd_SetPlaybackMode(0);
    snd_SetMasterVolume(0, 127);
    snd_SetMasterVolume(1, 127);
    snd_SetMasterVolume(2, 127);
    snd_SetMasterVolume(3, 127);
    gLockMasterTick = 0;
    return 0;
}
