#include <stdint.h>
#include <stddef.h>
#include "sf3/scratchpad.h"

/* Per-frame system update. TerrainUpdateActivation runs on the scratchpad
 * stack (0x1F8003DC) as in retail. Names from the SF2 prototype SYPHON.MAP;
 * player records are 0x594 bytes (authored view); gMultiPlayerFlag uses an incomplete type to keep absolute addressing. */

extern void TerrainUpdateActivation(int);
extern void TerrainGetCollisionSector(int);
extern void CheckStreamRequests(int);
extern void SysPostMessage(int, int, int, int, int, int, int, int);
extern unsigned char gMultiPlayerFlag[];
extern struct { char *gobj; char pad[0xf4]; int *sector; char pad2[0x498]; } gPlayerInfo[];

void GameSysUpdate(void)
{
    SF_SCRATCHPAD_CALL(TerrainUpdateActivation(0));
    if (gMultiPlayerFlag[0])
        TerrainGetCollisionSector(*gPlayerInfo[1].sector);
    CheckStreamRequests(0);
    SysPostMessage(15, 0, 0xfffe, 0xfffe, 0, 0, 0, 0);
}