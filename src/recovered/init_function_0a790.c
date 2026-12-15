/* SF3 INIT +0xA918: ported from SF2 src/recovered/overlay_init_sweep.c (InitFunction_0A790) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: func_80040CBC->func_80041DA0, func_800AD9F4->SaveRestoreContinue, func_8015DCE8->func_80163E24. */
#include "sf2/recovered.h"

/* INIT.OVL +0xA918. MAIN gameSysTable[1] calls this entry at 0x80169290.
 * End-of-level save handling: re-arm the players for a fresh or multiplayer
 * game, otherwise continue or restore the saved player, then post message 0xF. */
void InitFunction_0A790(void)
{
    extern int32_t mSaveEOLLock;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t SaveIsPlayerVirginal(void);
    extern void func_80041DA0(uint8_t *gobj);
    extern int32_t SaveRestoreContinue(void);
    extern void SaveReturnToSOL(void);
    extern void SavePlayerRestore(void);
    extern void func_80163E24(void);

    if ((SaveIsPlayerVirginal() & 0xFF) || gMultiPlayerFlag != 0) {
        func_80041DA0(gPlayerInfo);
        if (gMultiPlayerFlag != 0) {
            func_80041DA0(sf_gPlayer2Info);
        }
    } else if (gContinueLevel[0] != 0) {
        SaveRestoreContinue();
    } else {
        SaveReturnToSOL();
        SavePlayerRestore();
    }
    mSaveEOLLock = 0;
    func_80163E24();
    SysPostMessage(0xF, 0, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
