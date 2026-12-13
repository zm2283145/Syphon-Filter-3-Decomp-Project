/* PAL menu-state layout. The original notes below describe the US source. */
/* SF3 retail BIN/MENU.OVL +0x3E7C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_menu_ovlb7.c (MIT).
 * SF3 places the volume sliders at interface offset 0x6C74 (SF2: 0x5F9C). */
#include "sf2/recovered.h"

void iMenuOptionVolumeChange(int32_t delta)
{
    extern int32_t mCurItem;
    extern uint8_t gInterface[];
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void iMenuChangeSlider(uint8_t *widget, int32_t amount);
    extern void iMenuVolumeXA(void);
    int32_t channel = mCurItem - 4;
    int16_t volume = SysSoundGetMasterVolume(channel) + delta;
    uint8_t *sliders;
    if (volume <= 0)
        volume = 1;
    if (volume >= 128)
        volume = 127;
    SysSoundSetMasterVolume(channel, volume);
    sliders = (uint8_t *)(*(SfAddress *)(gInterface + 0x21c) + (0x6c74 + SF3_PAL_MENU_DELTA_B));
    iMenuChangeSlider(sliders + channel * 112, volume);
    if (channel == 2 && !(uint8_t)SysSoundIsXAPlaying())
        iMenuVolumeXA();
}
