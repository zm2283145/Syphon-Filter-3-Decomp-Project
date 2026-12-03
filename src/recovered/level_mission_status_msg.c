#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP (mNextTick... is a level-module
 * variable, GP-relative in retail). Retail reaches gExeTick with lui at each
 * use: built with cc1 -G16 (compiler_extra_flags) and gExeTick declared as a
 * 12-byte view, so cc1 keeps it as a small-data macro access (no address CSE)
 * while the assembler (G8) expands it with lui. */
extern unsigned int gExeTick[3];
extern unsigned int mNextTickAllowMsgIncompleteObjectives;
extern int strlen(const char *text);
extern void SetNextTickAllowMsgLongText(unsigned int tick);
extern int InterfaceMessage(char *iface, char *text, int width);

void LevelMissionStatusMsg(char *text)
{
    if (gExeTick[0] > mNextTickAllowMsgIncompleteObjectives) {
        int width = strlen(text) * 2 + 24;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgIncompleteObjectives = gExeTick[0] + width + 16);
        InterfaceMessage(0, text, width);
    }
}