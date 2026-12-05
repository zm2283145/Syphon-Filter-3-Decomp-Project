/* SF3 MAIN 0x80084770: ported from SF2 src/recovered/sf2_sweep_round7.c (NPCDoAction) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_801150A0->D_80117D74, func_8007ED60->func_8008132C. */
#include "sf2/recovered.h"
#include "sf3/scratchpad.h"

/* NPCDoAction: per-frame NPC action update. Retail places it directly after the matched NPCDoDamage (0x80081EBC, 696 bytes), as in the January SYPHON.MAP. The two scratchpad calls use SF_SCRATCHPAD_CALL1. */
void NPCDoAction(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, w; } V4;
    typedef struct { uint8_t r, g, b; } C3;
    extern V4 npcPos;
    extern int16_t gTaserGobjID[];
    extern int32_t pathInfo;
    extern uint8_t tbl[] __asm__("D_80117D74");
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, int32_t *);
    extern void NPCProcessShortScream(int32_t);
    extern void func_8008132C(uint8_t *);
    extern void NPCAim(uint8_t *);
    extern void sf_shadow_set_color(uint8_t *, C3 *, int32_t);
    extern void NPCPutFireOnNPCMove(int32_t);
    uint8_t *npc = *(uint8_t **)(gobj + 0x1c);
    int32_t path;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path, &pathInfo);
    if (npc != 0 && (*(uint32_t *)npc & 0x80)) {
        npcPos = **(V4 **)(gobj + 0xc);
        if ((int32_t)((*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8) + 0x24) >> 23) & 3) > 0) {
            NPCProcessShortScream(*(int16_t *)(gobj + 2));
        }
        if ((*(int16_t **)(gobj + 0x18))[4] > 0 && *(int16_t *)(gobj + 2) != gTaserGobjID[0]) {
            SF_SCRATCHPAD_CALL1(func_8008132C, gobj);
            SF_SCRATCHPAD_CALL1(NPCAim, gobj);
        } else if (*(uint32_t *)(npc + 0xc) & 0x2000) {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (!(*(uint32_t *)(ai + 0x24) & 0x400000) && (*(int16_t **)(gobj + 0x18))[7] != 0x59
                && !(*(uint32_t *)npc & 4)) {
                if (*(uint16_t *)(gobj + 2) & 4) {
                    *(int16_t *)(ai + 0x2e) = -1;
                }
                if (*(int16_t *)(ai + 0x2e) >= 0) {
                    int32_t flag = 0;
                    int32_t a = (rcos(*(int16_t *)(ai + 0x2e)) + 0x1000) >> 5;
                    C3 col;
                    if (a >= 0xff) a = 0xff;
                    if (*(int16_t *)(ai + 0x2e) < 0xfc0) {
                        if (*(int16_t *)(ai + 0x2e) < 0x801) {
                            col.r = a;
                            flag = 1;
                            *(int16_t *)(ai + 0x2e) += 0x80;
                        } else {
                            col.r = 0;
                            *(int16_t *)(ai + 0x2e) += 0x40;
                            a = a * tbl[*(uint16_t *)(gobj + 2) & 3] >> 8;
                        }
                        col.g = col.b = a;
                        sf_shadow_set_color(gobj, &col, flag);
                    }
                }
            }
        }
        if (*(uint32_t *)npc & 2) {
            NPCPutFireOnNPCMove(*(int16_t *)(gobj + 2));
        }
        {
            uint8_t *ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8);
            if (ai[0x37] < 0xff) ai[0x37]++;
        }
    }
}
