#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sf2_npc_force_awareness_level.c, SF2 retail 0x800876C4); names from the SF2 SYPHON.MAP. */

void npcForceAwarenessLevel(char *npc, int level)
{
    extern void NPCSetAwarenessLevel(char *, int, int);
    unsigned int *info = *(unsigned int **)(npc + 0x1c);
    unsigned int flags = info[1] & ~0x4000;
    info[1] = flags;
    if (level != 3) {
        if (info[0] & 0x80) {
            info[1] = flags & ~0x4000;
            NPCSetAwarenessLevel(npc, level, 4);
        } else {
            info[3] = (info[3] & ~0x30) | ((level & 3) << 4);
        }
        info[1] |= 0x4000;
    }
}
