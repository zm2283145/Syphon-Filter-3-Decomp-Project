#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_voice.c, SF2 retail 0x800FD020); names from the SF2 SYPHON.MAP. */

void snd_FinishVoiceAllocation(int32_t voice, uint8_t *info, int32_t key_on)
{
    typedef struct SfVoiceInfo52 {
        int16_t left_00;
        int16_t right_02;
        int16_t pan_04;
        uint8_t opaque_06[6];
        uint16_t note_0c;
        uint16_t fine_0e;
        uint32_t addr_10;
        uint32_t flags_14;
        uint16_t adsr1_18;
        uint16_t adsr2_1a;
        uint8_t opaque_1c[4];
        uint32_t owner_20;
        int32_t group_24;
        uint8_t opaque_28[12];
    } SfVoiceInfo52;
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t tick_04;
        uint32_t owner_08;
        SfVoiceInfo52 info_0c;
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    typedef struct SfSpuVoiceAttr {
        uint32_t voice;
        uint32_t mask;
        int16_t volume_left;
        int16_t volume_right;
        int16_t volmode_left;
        int16_t volmode_right;
        int16_t volumex_left;
        int16_t volumex_right;
        uint16_t pitch;
        uint16_t note;
        uint16_t sample_note;
        int16_t envx;
        uint32_t addr;
        uint32_t loop_addr;
        int32_t a_mode;
        int32_t s_mode;
        int32_t r_mode;
        uint16_t ar;
        uint16_t dr;
        uint16_t sr;
        uint16_t rr;
        uint16_t sl;
        uint16_t adsr1;
        uint16_t adsr2;
    } SfSpuVoiceAttr;
    extern SfChannelStatus72 finish_channels[] __asm__("gChannelStatus");
    extern uint32_t gReverbVoices;
    extern uint32_t gAwaitingKeyOn;
    uint32_t snd_GetTick(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceAttr(SfSpuVoiceAttr *attr);
    SfSpuVoiceAttr attr;
    uint32_t mask;
    finish_channels[voice].status_00 = 1;
    finish_channels[voice].tick_04 = snd_GetTick();
    finish_channels[voice].owner_08 = ((SfVoiceInfo52 *)info)->owner_20;
    finish_channels[voice].info_0c = *(SfVoiceInfo52 *)info;
    if (((SfVoiceInfo52 *)info)->pan_04 < 17) {
        mask = 1 << voice;
        attr.voice = mask;
        attr.mask = 0x600ef;
        attr.volume_left = snd_AdjustVolToGroup(finish_channels[voice].info_0c.left_00, finish_channels[voice].info_0c.group_24);
        attr.volume_right = snd_AdjustVolToGroup(finish_channels[voice].info_0c.right_02, finish_channels[voice].info_0c.group_24);
        attr.volmode_left = 0;
        attr.volmode_right = 0;
        attr.note = finish_channels[voice].info_0c.note_0c;
        attr.sample_note = finish_channels[voice].info_0c.fine_0e;
        attr.addr = finish_channels[voice].info_0c.addr_10;
        attr.adsr1 = finish_channels[voice].info_0c.adsr1_18;
        attr.adsr2 = finish_channels[voice].info_0c.adsr2_1a;
        SpuSetVoiceAttr(&attr);
        if (finish_channels[voice].info_0c.flags_14 & 1)
            gReverbVoices |= mask;
        else
            gReverbVoices &= ~mask;
        if (key_on)
            gAwaitingKeyOn |= 1 << voice;
    }
}
