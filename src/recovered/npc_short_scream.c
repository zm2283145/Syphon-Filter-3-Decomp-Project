#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_npcshort_scream.c with the SF3 0x594-byte player record (pad 0x558->0x590); names from the SF2 SYPHON.MAP. */

void NPCShortScream(int id, int pitch)
{
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag+0"); /* retail reaches these with lui here */
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern unsigned char npcDeathfallScreamFlag;
    uint8_t *gobj;
    uint8_t *ai;
    if (id == *(short *)(gPlayerInfo[0].gobj + 2))
        return;
    if (gMultiPlayerFlagFar[0] && id == *(short *)(gPlayerInfo[1].gobj + 2))
        return;
    gobj = (uint8_t *)(*gGobjArrayFar)[id];
    if (npcDeathfallScreamFlag)
        return;
    if ((unsigned char)SysSoundIsXAPlaying())
        return;
    if (*(short *)(*(uint8_t **)(gobj + 24) + 14) == 89 || *(short *)(*(uint8_t **)(gobj + 24) + 14) == 18)
        return;
    *(unsigned int *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) =
        (*(unsigned int *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) & ~0x1800000) | (((pitch + 1) & 3) << 23);
    ai = *(uint8_t **)(gobj + 28);
    npcDeathfallScreamFlag = 1;
    *(unsigned int *)(ai + 4) |= 0x80000000;
}
