#include "sf3/recovered.h"

/* SaveReturnToSOL/SaveSOLState: ported from the SF2 matched source (save_player_virginal.c) with SF3's 0xB0-byte start-of-level slots and 0x2C-byte player block. Names and globals from the SF2 SYPHON.MAP. Compiled with gcc-2.7.2-cdk. */

/* SF3 saves 40 items per player record, so each start-of-level slot is 0xB0 bytes and the
   live player data block is 0x2C bytes (SF2: 0x98 / 0x26). */
void SaveReturnToSOL(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mPlayerData[];
    extern uint8_t mSolData[];
    extern void EGSMiscMemcpy(void *dest, const void *source, uint32_t size);
    EGSMiscMemcpy(mPlayerData, mSolData + gSysInfo * 0xB0, 0x2C);
}

void SaveSOLState(void)
{
    extern int16_t gSysInfo;
    extern uint8_t mPlayerData[];
    extern uint8_t mSolData[];
    extern void EGSMiscMemcpy(void *dest, const void *source, uint32_t size);
    EGSMiscMemcpy(mSolData + gSysInfo * 0xB0, mPlayerData, 0x2C);
}