/* SF3 retail BIN/TITLE2.OVL +0xB018: iSetupMpOptions. Ported from the SF2 recovered
 * src/recovered/title_overlay_ovla_c.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 and SF3's mMpModes[1] setup slot. SF3 uses a wider window (-89, 178; SF2 -72, 144).
 * Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail
 * lease (padded row, flagged unowned_alignment_pad). */#include "sf2/recovered.h"

void iSetupMpOptions(void)
{
    extern uint8_t *mData;
    extern uint8_t gMpGameInfo;
    extern SfAddress mStrings;
    extern uint8_t mMpSfxString[], mMpMusicString[], mMpVoiceString[];
    int32_t window = TextAddWindow(-89, -60, 178, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    (&gMpGameInfo)[141] = SysSoundGetMasterVolume(0);
    (&gMpGameInfo)[142] = SysSoundGetMasterVolume(1);
    (&gMpGameInfo)[143] = SysSoundGetMasterVolume(2);
    sprintf((char *)mMpSfxString, (char *)(uintptr_t)(&mStrings)[54], 100);
    sprintf((char *)mMpMusicString, (char *)(uintptr_t)(&mStrings)[55], 100);
    sprintf((char *)mMpVoiceString, (char *)(uintptr_t)(&mStrings)[56], 100);
}
