/* SF3 retail BIN/TITLE.OVL +0x20D0..+0x2338: iLoadSettingsComplete (616 bytes); the assembler pads its .text to 624 (8 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iLoadSettingsComplete (SF2 twin): applies loaded settings when data and check copy agree; SF3 also restores the 10x5 controller settings. Renamed labels: D_8012A504->D_8012D6F8, mpOptionIndex_8012A544->mpOptionIndex_8012D738. */
/* iLoadSettingsComplete: Applies loaded settings when the data and its check copy agree (option flags, split screen, volumes, stereo, cheats); otherwise counts a retry and re-requests the load. */
void iLoadSettingsComplete(void)
{
    extern int bcmp();
    extern void SysSoundSetMasterVolume();
    extern void SysSoundSetStereoFlag();
    typedef struct {
        uint8_t pad[4];
        uint8_t o0, o1, o2, o3;
        unsigned int o4 : 8, o5 : 8, mp0 : 1, mp1 : 1, split : 1, stereo : 1, pad2 : 4, vol0 : 8;
        uint8_t vol1, vol2;
        uint8_t joy[10][5];
        uint8_t copy[0x44];
        uint8_t cheat[4];
        uint8_t cheatCopy[4];
    } Data;
    typedef struct { unsigned int pad : 9, a : 1, b : 1, c : 1, rest : 20; } Opt;
    typedef struct { unsigned char m0 : 1, m1 : 1, rest : 6; } MpOpt;
    extern uint8_t gCheatInfo[];
    extern Data *mData;
    #define GOPT (*(Opt *)&gGameOptionFlags)
    #define GOPT2 (*(Opt *)&D_8012D6F8)
    #define MPOPT (*(MpOpt *)&mpOptionIndex_8012D738)
    extern int32_t gGameOptionFlags;
    extern int32_t D_8012D6F8;
    extern uint8_t mpOptionIndex_8012D738;
    extern int8_t gSplitVertical;
    extern struct { uint8_t pad[8]; uint8_t joy[10][5]; } gControllerSettings;
    Data *d = mData;
    int32_t i, k;
    uint8_t *cheat = d->cheat;

    if (bcmp(&d->o0, d->copy, 60) == 0 && bcmp(cheat, d->cheatCopy, 4) == 0) {
        GOPT.a = d->o0;
        GOPT.b = d->o1;
        GOPT.c = d->o2;
        GOPT2.a = d->o3;
        GOPT2.b = d->o4;
        GOPT2.c = d->o5;
        MPOPT.m0 = d->mp0;
        MPOPT.m1 = d->mp1;
        gSplitVertical = d->split;
        SysSoundSetMasterVolume(0, d->vol0);
        SysSoundSetMasterVolume(1, d->vol1);
        SysSoundSetMasterVolume(2, d->vol2);
        SysSoundSetStereoFlag(d->stereo);
        {
            uint8_t *s, *q;
            i = 0;
            s = &d->o0;
            q = (uint8_t *)&gControllerSettings;
            for (; i < 10; i++) {
                uint8_t *p, *r;
                p = s + 10;
                r = q + 8;
                for (k = 0; k < 5; k++)
                    r[k] = p[k];
                s += 5;
                q += 5;
            }
        }
        EGSMiscMemcpy(gCheatInfo, cheat, 1);
        return;
    }
    if (++*(int32_t *)((uint8_t *)mData + 0x9A80) < 10) {
        (*(void (**)(int32_t))((uint8_t *)mData + 0x9A8C))(1);
    }
    #undef GOPT
    #undef GOPT2
    #undef MPOPT
}
