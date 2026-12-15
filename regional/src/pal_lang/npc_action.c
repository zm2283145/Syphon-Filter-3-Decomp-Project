/* SF3 unit: npc_do_action | NPCDoAction */
/* Localized PAL version of src/recovered/npc_do_action.c. Address notes below refer to that source. */
/* Adapted from the SF2 sf2_sweep_round7.c port. German retail omits the shadow colour transition and its shadow helper. */
#include "sf2/recovered.h"
#include "sf3/scratchpad.h"

/* The two scratchpad calls use SF_SCRATCHPAD_CALL1. */
void NPCDoAction(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, w; } V4;
    extern V4 npcPos;
    extern int16_t gTaserGobjID[];
    extern int32_t pathInfo;
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, int32_t *);
    extern void NPCScreamPlay(int32_t);
    extern void func_8008132C(uint8_t *);
    extern void NPCAim(uint8_t *);
    extern void NPCPutFireOnNPCMove(int32_t);
    uint8_t *npc = *(uint8_t **)(gobj + 0x1c);
    int32_t path;

    LevelGetPathInfo(*(int16_t *)(gobj + 2), &path, &pathInfo);
    if (npc != 0 && (*(uint32_t *)npc & 0x80)) {
        npcPos = **(V4 **)(gobj + 0xc);
        if ((int32_t)((*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1c) + 8) + 0x24) >> 23) & 3) > 0) {
            NPCScreamPlay(*(int16_t *)(gobj + 2));
        }
        if ((*(int16_t **)(gobj + 0x18))[4] > 0 && *(int16_t *)(gobj + 2) != gTaserGobjID[0]) {
            SF_SCRATCHPAD_CALL1(func_8008132C, gobj);
            SF_SCRATCHPAD_CALL1(NPCAim, gobj);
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

