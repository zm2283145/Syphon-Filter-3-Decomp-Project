#include <stdint.h>
#include <stddef.h>

/* Adapted from SF2 src/recovered/sf2_npcreg_pcsound.c: SF3 player records
 * are 0x594 bytes and gExeTick, gMultiPlayerFlag and gGobjArray use
 * incomplete types (absolute addressing). Names from the SF2 SYPHON.MAP. */
void NPCRegPCSound(short id)
{
    extern struct { short *gobj; char pad[0x590]; } gPlayerInfo[];
    extern unsigned int gExeTick[];
    extern unsigned char gMultiPlayerFlag[];
    extern char **gGobjArray[];
    extern void NPCSound(int, int, int, int);
    if (gExeTick[0] & 7)
        return;
    if (id == gPlayerInfo[0].gobj[1] || (gMultiPlayerFlag[0] && id == gPlayerInfo[1].gobj[1])) {
        if (*(unsigned char *)(*(char **)(gGobjArray[0][id] + 0x10) + 12) != 2)
            NPCSound(4, 0, 480, id);
    }
}