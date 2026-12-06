/* SF3 retail BIN/INIT.OVL +0x5894..+0x5B34: InitFunction_05894 (420 bytes) and AnimateLoadingScreen (252), linked as one 672-byte .text that is exactly the retail allocation. Both rows assemble with --dont-force-G0 and the union of their absolute externs (AnimateLoadingScreen's data labels are listed so its lui/addiu addressing is unchanged). */
#include "sf2/recovered.h"

/* InitFunction_05894 (offset placeholder): interface mode-change callback. Renamed labels: func_80163D78->iLevelSoundStartAmbients, func_8016498C->iObjectInitCleanupAssociatedFireData. */
/* InitFunction_05894: interface mode-change callback (mode 8 resets the level-start state and, when the
 * player record has a start sound, queues it; other modes run the mode's leave work and dispatch the
 * level-type mode table). The player-state pointer is read through a struct type: with gcc 2.7.2's
 * struct/scalar alias rule the short argument load may then be scheduled before the store of the
 * fixed-address callback variable, as in retail. */
typedef struct {
    uint8_t unknown0[0x29];
    uint8_t startFlag;
    uint16_t startSound;
    uint8_t leaveFlag;
} InitPlayerState2414;

void InitFunction_05894(int32_t mode)
{
    extern int32_t func_8008B8D4(int32_t);
    extern int32_t func_8008B8E4(int32_t);
    extern int32_t func_8005E1E4(int32_t, int32_t, int32_t, int32_t *);
    extern int32_t func_8007D5FC(void);
    extern int32_t func_80091370(void);
    extern int32_t iLevelSoundStartAmbients(void);
    extern int32_t func_801640B0(void);
    extern int32_t iObjectInitCleanupAssociatedFireData(void);
    extern int32_t D_8002E7E4;
    extern int32_t D_80091370;
    extern int32_t *D_80121B90;
    extern int8_t D_80121BF8;
    extern int8_t D_80121BF9;
    extern int8_t D_80121BFA;
    extern int32_t D_801222A8;
    extern int32_t *D_801222AC;
    extern int8_t D_80122314;
    extern int32_t D_80122360;
    extern int16_t D_8012237C;
    extern int16_t D_80122398;
    extern int8_t D_801223AC;
    extern uint8_t D_801223D4;
    extern int16_t D_80122400;
    extern InitPlayerState2414 *D_80122414;
    extern int8_t D_80122434;
    extern int8_t D_80122438;
    extern int16_t D_8012E2C4;
    extern int32_t (*D_8015E9C0[])(int32_t);
    int32_t (*handler)(int32_t);

    if (mode == 8) {
        func_8008B8D4(0);
        func_8008B8E4(0);
        D_801223AC = 1;
        D_80122314 = 0;
        D_80122360 = 0;
        D_801222A8 = 0;
        D_801222AC = 0;
        D_80122438 = 0;
        D_80122398 = -1;
        D_8012237C = -1;
        D_80122400 = -1;
        D_80122434 = 0;
        D_80121BF8 = 0;
        D_80121BF9 = 0;
        D_80121BFA = 0;
        if (D_80122414->startFlag != 0 && D_80122414->startSound != 0) {
            D_801222AC = &D_8002E7E4;
            func_8005E1E4(0, (int16_t)D_80122414->startSound, 0, &D_8002E7E4);
        }
    } else {
        if (D_80122414->leaveFlag != 0)
            func_8007D5FC();
        iLevelSoundStartAmbients();
        if (mode == 3 || D_801223D4 != 0)
            func_80091370();
        else
            D_80121B90 = &D_80091370;
        handler = D_8015E9C0[D_8012E2C4];
        if (handler != 0)
            handler(mode);
        func_801640B0();
        iObjectInitCleanupAssociatedFireData();
    }
}

/* SF3 retail BIN/INIT.OVL +0x5A38: AnimateLoadingScreen. Ported from the SF2 recovered
 * src/recovered/overlay_init_round130.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */

int32_t AnimateLoadingScreen(uint8_t flag, void *screen)
{
    extern uint8_t InitGlobal_8016EE08;
    extern uint8_t InitGlobal_8016F1F8;
    extern uint8_t InitGlobal_8016F5E8;
    extern int32_t InitGlobal_80117478[];
    extern uint32_t InitGlobal_8016FA08[];
    extern uint8_t InitGlobal_8016FA38[];
    extern SfAddress InitGlobal_80122720;
    extern void InitCallee_8006496C(void *screen, int32_t kind, void *a, void *b);
    extern void InitCallee_80064B4C(void *screen, int32_t kind, int32_t value, void *b);
    extern void InitCallee_800A8984(int32_t value);
    extern void InitCallee_800129C8(SfAddress global, void *item);
    uint8_t *item;
    int32_t index;
    InitCallee_8006496C(screen, 0x15, &InitGlobal_8016EE08, &InitGlobal_8016F1F8);
    InitCallee_80064B4C(screen, 0x1B, 0x11, &InitGlobal_8016F5E8);
    if (flag != 0) return 1;
    {
        int32_t *status = InitGlobal_80117478;
        if (*status != -1) {
            InitCallee_800A8984(*status);
            *status = -1;
        }
    }
    {
        uint32_t *slot = InitGlobal_8016FA08;
        if (*slot != 0) InitCallee_800129C8(InitGlobal_80122720, slot);
    }
    item = InitGlobal_8016FA38;
    index = 0;
    do {
        if (*(uint32_t *)item != 0) {
            InitCallee_800129C8(InitGlobal_80122720, item);
        }
        index++;
        item += 0x18;
    } while (index < 5);
    return 1;
}
