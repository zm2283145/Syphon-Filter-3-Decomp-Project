/* TITLE2 +0xA658: execute callback for mMpModes[4] and [5], with
 * table references at +0xC86C/+0xC88C. The dispatcher passes a player
 * number and ignores returns. SF2's committed title_mp_modes.c and
 * title_overlay_execmp.c identify the iExecuteMpControl role. */
#include <stdint.h>

void iExecuteMpControl(int32_t player)
{
}
