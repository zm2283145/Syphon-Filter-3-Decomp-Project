#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice.c, SF2 retail 0x800FD2A4); names from the SF2 SYPHON.MAP. */

void snd_StopAndFreeVoice(int32_t voice)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x3c];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 gChannelStatus[];
    void SpuSetKey(int32_t on, uint32_t voices);
    SpuSetKey(0, 1 << voice);
    gChannelStatus[voice].status_00 = 0;
    if (gChannelStatus[voice].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)gChannelStatus[voice].owner_proc_44)(voice, gChannelStatus[voice].owner_40, 4);
}
