/* SF3 USA retail BIN/MENU.OVL +0x3834..+0x3858 (36 bytes).
 * MENU +0x91E8 contains the real entry pointer. The former 16-byte
 * PlayerClearNoFallFlag overlay credit at +0x3848 was this routine's
 * conditional store tail, with no independent static entry reference.
 * The separate MAIN PlayerClearNoFallFlag remains a distinct function.
 * This routine's original name is unknown; its signed-byte sentinel
 * check and complete extent are reconstructed from actual retail code.
 */
#include <stdint.h>

extern int8_t sf3_player_no_fall_flag;

void MenuFunction_03834(void)
{
    if (sf3_player_no_fall_flag == -1)
        sf3_player_no_fall_flag = 0;
}
