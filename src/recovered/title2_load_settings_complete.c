/* Adapted from SF2 src/recovered/overlay_sweep_round12.c and SF3 title_i_load_settings_complete.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf2/recovered.h"

/* TITLE2 +0x2D7C. Apply the two validated settings blocks or retry the
 * card operation. The menu can override the saved controller selection. */
#ifdef SF_PS1_MATCHING
#define SETTINGS_REG(reg) __asm__(reg)
#define SETTINGS_KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#else
#define SETTINGS_REG(reg)
#define SETTINGS_KEEP(x) ((void)0)
#endif
void Title2LoadSettingsComplete(void)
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
    typedef struct { uint8_t preset; uint8_t pad[7]; uint8_t joy[10][5]; } Controls;
    extern struct { uint8_t pad[0x44]; Controls ctrl; } gSettings;
    extern int16_t selectedController, selectedLayout, applyLayout;
    extern int32_t storedLayout, previousCheats;
    extern void Title2Function_06704(void);
#ifdef SF_PS1_MATCHING
    /* Eight bytes separate the outgoing argument area from saved s0. */
    volatile int32_t framePad[2];
#endif
    Data *d = mData;
    register uint8_t *settings SETTINGS_REG("$17") = &d->o0;
    int32_t i;
    uint8_t *cheat = d->cheat;

    if (bcmp(settings, d->copy, 60) == 0 && bcmp(cheat, d->cheatCopy, 4) == 0) {
        uint8_t *s;
        register uint8_t *q SETTINGS_REG("$8");
        register Controls *ctrl SETTINGS_REG("$12");
        register int preset SETTINGS_REG("$6");
        int column;
        register uint8_t *base SETTINGS_REG("$11");
        i = 0;
        s = settings;
        base = (uint8_t *)&gSettings;
        SETTINGS_KEEP(base);
        ctrl = (Controls *)(base + 0x44);
        SETTINGS_KEEP(ctrl);
        q = (uint8_t *)ctrl;
        SETTINGS_KEEP(q);
        column = *(uint8_t *)&D_8012D6F8;
        GOPT.a = d->o0;
        GOPT.b = d->o1;
        GOPT.c = d->o2;
        GOPT2.a = d->o3;
        GOPT2.b = d->o4;
        GOPT2.c = d->o5;
        MPOPT.m0 = d->mp0;
        preset = base[0x44];
        MPOPT.m1 = d->mp1;
        for (; i < 10; i++) {
            uint8_t *r = q + 8;
            uint8_t *p = s + 10;
            register uint8_t *end SETTINGS_REG("$5") = q + 13;
            SETTINGS_KEEP(end);
            do {
                *r++ = *p++;
            } while ((int32_t)(uintptr_t)r < (int32_t)(uintptr_t)end);
            s += 5;
            q += 5;
        }
        if (applyLayout) {
            storedLayout = selectedLayout;
            ctrl->joy[preset][selectedController] = storedLayout;
        } else {
            storedLayout = ctrl->joy[preset][column];
        }
        SETTINGS_KEEP(settings);
        gSplitVertical = (*(uint32_t *)(settings + 4) >> 18) & 1;
        SysSoundSetMasterVolume(0, settings[7]);
        SysSoundSetMasterVolume(1, settings[8]);
        SysSoundSetMasterVolume(2, settings[9]);
        SysSoundSetStereoFlag((*(uint32_t *)(settings + 4) >> 19) & 1);
        {
            register uint8_t *dst SETTINGS_REG("$4") = gCheatInfo;
            SETTINGS_KEEP(dst);
            EGSMiscMemcpy(dst, cheat, 1);
        }
        if (previousCheats != -1 && previousCheats != *(int32_t *)gCheatInfo)
            Title2Function_06704();
        return;
    }
    if (++*(int32_t *)((uint8_t *)mData + 0x9A80) < 10) {
        (*(void (**)(int32_t))((uint8_t *)mData + 0x9A8C))(1);
    }
    #undef GOPT
    #undef GOPT2
    #undef MPOPT
}
