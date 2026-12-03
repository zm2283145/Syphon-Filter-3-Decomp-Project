#include <stdint.h>
#include <stddef.h>

/* Per-frame system update. TerrainUpdateActivation runs on the scratchpad
 * stack (0x1F8003DC) as in retail. Names from the SF2 prototype SYPHON.MAP;
 * player records are 0x594 bytes (authored view); gMultiPlayerFlag uses an incomplete type to keep absolute addressing. */
#define SCRATCHPAD_CALL(call)                                                \
    do {                                                                     \
        __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                          "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at"); \
        call;                                                                \
        __asm__ volatile ("lui $29, 0x1f80\n\tlw $29, 1020($29)");           \
    } while (0)

extern void TerrainUpdateActivation(int);
extern void TerrainGetCollisionSector(int);
extern void CheckStreamRequests(int);
extern void SysPostMessage(int, int, int, int, int, int, int, int);
extern unsigned char gMultiPlayerFlag[];
extern struct { char *gobj; char pad[0xf4]; int *sector; char pad2[0x498]; } gPlayerInfo[];

void GameSysUpdate(void)
{
    SCRATCHPAD_CALL(TerrainUpdateActivation(0));
    if (gMultiPlayerFlag[0])
        TerrainGetCollisionSector(*gPlayerInfo[1].sector);
    CheckStreamRequests(0);
    SysPostMessage(15, 0, 0xfffe, 0xfffe, 0, 0, 0, 0);
}