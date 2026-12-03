#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_system.c, SF2 retail 0x800FADB0); names from the SF2 SYPHON.MAP. */

int32_t snd_InstallSoundTick(void)
{
    extern int32_t gTickMode;
    extern int32_t gTimerEventDescriptor;
    void EnterCriticalSection(void);
    void ExitCriticalSection(void);
    int32_t OpenEvent(uint32_t desc, int32_t spec, int32_t mode, SfAddress handler);
    int32_t EnableEvent(int32_t event);
    int32_t SetRCnt(uint32_t spec, uint16_t target, int32_t mode);
    int32_t ResetRCnt(uint32_t spec);
    int32_t StartRCnt(uint32_t spec);
    extern uint8_t snd_SoundTickHandler[];
    uint32_t counter = 0xf2000003;
    if (gTickMode == 0)
        counter = 0xf2000002;
    EnterCriticalSection();
    gTimerEventDescriptor = OpenEvent(counter, 2, 0x1000, (SfAddress)(uintptr_t)snd_SoundTickHandler);
    if (gTimerEventDescriptor == -1) {
        ExitCriticalSection();
        return -1;
    }
    if (EnableEvent(gTimerEventDescriptor) == 0) {
        ExitCriticalSection();
        return -2;
    }
    if (counter == 0xf2000002 && SetRCnt(0xf2000002, 0x89d0, 0x1000) == 0) {
        ExitCriticalSection();
        return -3;
    }
    ExitCriticalSection();
    if (counter == 0xf2000002) {
        ResetRCnt(0xf2000002);
        StartRCnt(0xf2000002);
    }
    return 0;
}
