#include "sf3/recovered.h"

/* GobjLOSLoop: SYPHON.MAP name (SF2 claude/sf2-match-main 7458bee twin, sf2_claude_main_r25.c, opcode shape identical,
 * unchanged; claude match-main round 10). Line-of-sight pass over the game objects linked into one sector (list heads
 * at 0x80139C2C): refreshes each object's hit box (InitBxv), skips the two excluded objects of the LOS request
 * (+0xA0/+0xA4), and either collects its sector polygons (EGSDisplayLOSSectorPolys, flag 0x1000000) into
 * losWindowList or tests its box (LOSRotBoxV) and appends a hit to losHitArray (max 20). One register hint: the
 * list node is in $18 (s2). */
static inline int32_t sfLosForced(uint8_t *obj, uint8_t *info) { return (obj[10] & 0x20) || (*(int32_t *)(info + 40) & 0x8000); } void GobjLOSLoop(uint8_t *los, int32_t sector)
{
    typedef struct { int32_t v[8]; } SfLosLine;
    typedef struct { int32_t x, y, z, pad; } SfLosVec;
    typedef struct { uint8_t pad_00[8]; void *sub_08; uint8_t sub_0c[8]; int32_t mode_14; } SfLosFace;
    typedef struct { uint8_t pad_00[8]; int32_t sector_08; uint8_t *box_0c; uint8_t pad_10[56]; uint8_t *obj_48; uint8_t *node_4c; } SfLosHit;
    typedef struct { uint8_t pad_00[8]; uint8_t *obj_08; int32_t sector_0c; } SfLosSectorHit;
    extern uint8_t *D_80139C2C[];
    extern SfLosLine losLine;
    extern SfLosFace losAnimFace;
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint32_t losWindowCount;
    extern SfLosSectorHit losWindowList[];
    extern uint16_t D_801226A4;
    extern uint8_t D_80121EFC;
    extern int32_t D_801226B8;
    extern int16_t losEndPointZ;
    extern void LOSVectorNormal(void *in, void *out);
    extern void InitBxv(uint8_t *box);
    extern void LOSSetupGTE(uint32_t frame);
    extern int32_t LOSOnScreen(int32_t a, int32_t b);
    extern void EGSDisplayLOSSectorPolys(uint8_t *hmd, int32_t a, int32_t b, int32_t c);
    extern int32_t LOSRotBoxV(void *box, int32_t dist, void *out, void *result);
    SfLosLine line;
    SfLosLine dir;
    uint8_t *ex0 = *(uint8_t **)(los + 160);
    uint8_t *ex1 = *(uint8_t **)(los + 164);
    register uint8_t *node asm("$18") = D_80139C2C[sector];
    uint8_t *gobj;
    uint8_t *obj;
    uint8_t vis;
    SfLosHit *hit;
    uint8_t *info;
    uint8_t *box;
    int32_t flags;
    int32_t old;
    int32_t n;

    line = losLine;
    hit = &losHitArray[losHitCount];
    LOSVectorNormal(&losLine.v[4], &dir);
    losAnimFace.mode_14 = 3;
    losAnimFace.sub_08 = losAnimFace.sub_0c;
    for (; node != 0; node = *(uint8_t **)(node + 16)) {
        gobj = *(uint8_t **)node;
        obj = *(uint8_t **)(gobj + 8);
        info = *(uint8_t **)(obj + 16);
        vis = sfLosForced(obj, info);
        if (*(int32_t *)(info + 116) == -1)
            InitBxv(info);
        box = info + 48;
        if (!vis)
            *(int32_t *)(info + 48) = -1;
        else
            *(int32_t *)(info + 48) = 0;
        if (*(int32_t *)obj == 0 || gobj == ex1 || gobj == ex0)
            continue;
        LOSSetupGTE(*(uint32_t *)(*(uint8_t **)(gobj + 8) + 12));
        if (!LOSOnScreen(6000, 150) && !vis)
            continue;
        hit->obj_48 = obj;
        flags = *(int32_t *)(info + 40);
        D_801226A4++;
        if (flags & 0x20000000)
            continue;
        if (D_80121EFC && (flags & 0x40000))
            continue;
        if (flags & 0x1000000) {
            old = losWindowCount;
            EGSDisplayLOSSectorPolys(*(uint8_t **)(*(uint8_t **)(obj + 16) + 32), 1, 1, D_801226B8);
            for (n = losWindowCount - old; n > 0; n--) {
                losWindowList[losWindowCount - n].obj_08 = obj;
                losWindowList[losWindowCount - n].sector_0c = sector;
            }
        } else if (LOSRotBoxV(box, losEndPointZ, hit, &losLine)) {
            hit->node_4c = node;
            hit->sector_08 = sector;
            hit->box_0c = box;
            if (losHitCount < 19)
                losHitCount++;
            hit = &losHitArray[losHitCount];
        }
    }
}
