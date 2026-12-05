/* NPCViewConeCheck: ported from SF2 src/recovered/sf2_sweep_round10.c (SF2 0x8007B218, 1320 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 0x8007D718 twin; body unchanged. */
#include "sf2/recovered.h"

/* NPCViewConeCheck: Checks whether a target is within the NPC visibility distance and view cone, and records player sightings. */
int32_t NPCViewConeCheck(uint8_t *obj, int32_t id)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVcVec;
    typedef struct { int32_t vx, vy, vz, flag; } SfVcLos;
    typedef struct { uint8_t pad_00[4]; uint32_t flags; int32_t *seen; uint32_t w12; } SfVcNpc;
    typedef struct { uint8_t pad_00[12]; int16_t *frame; uint8_t pad_10[8]; int16_t **frames; } SfVcAnim;
    extern int32_t npcVisibilityDistance;
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Info_l[] __asm__("gPlayer2Info");
    extern uint8_t gMultiPlayerFlag_l[] __asm__("gMultiPlayerFlag");
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    extern SfVcVec pcPos_l[] __asm__("pcPos");
    extern SfVcVec npcPos_l[] __asm__("npcPos");
    extern SfVcLos mLosOverride_l[] __asm__("mLosOverride");
    extern int32_t NPCGetVisibilityDistance(int32_t awareness);
    extern void GTEMath_VectorNormal_l(SfVcVec *in, SfVcVec *out) __asm__("GTEMath_VectorNormal");
    extern int32_t TargetViewConeCheck_l(int32_t id, SfVcVec *origin, SfVcVec *dir, int32_t range, int32_t cone, SfVcVec *eye) __asm__("TargetViewConeCheck");
    extern void NPCRecordPlayerSighting(uint8_t *gobj);
#define SF_VC_PLAYER(i) ((i) == *(int16_t *)(gPlayerInfo_l[0] + 2) || (gMultiPlayerFlag_l[0] && (i) == *(int16_t *)(gPlayer2Info_l[0] + 2)))
#define SF_VC_TARGET (**(int16_t **)(obj + 20))
#define SF_VC_DIST (*(int16_t *)((uint8_t *)npc + 14))
    int32_t seen = 0;
    SfVcVec *eye = pcPos_l;
    SfVcNpc *npc = *(SfVcNpc **)(obj + 28);
    int32_t aw;
    int32_t range;
    int32_t cone;
    uint32_t p;
    int32_t bit;
    int32_t mask;
    int32_t idx;
    int32_t s;
    int32_t *m;
    int16_t *f;
    int16_t *g;
    SfVcVec dir;
    SfVcVec tpos;

    if (SF_VC_DIST < npcVisibilityDistance - 160 || !SF_VC_PLAYER(id)) {
        aw = npc->w12 >> 4;
        aw &= 3;
        if (id != SF_VC_TARGET)
            aw = 0;
        range = NPCGetVisibilityDistance(aw);
        if (aw == 0) {
            cone = 682;
            if (id >= 0 && SF_VC_PLAYER(id)) {
                p = *(uint32_t *)(obj + 16);
                bit = 1;
                mask = 1;
                if (p & 3) {
                    bit = (p & 3) * 8 + 1;
                    p &= ~3;
                }
                idx = bit >> 5;
                s = bit & 31;
                if ((((int32_t *)p)[idx] & (mask << s)) && SF_VC_DIST < 320)
                    cone = 1934;
            }
            if (id != SF_VC_TARGET) {
                cone >>= 1;
                range >>= 1;
            }
        } else {
            cone = 1934;
        }
        if (aw == 2) {
            if (id >= 0 && !SF_VC_PLAYER(id)) {
            m = *(int32_t **)(*(uint8_t **)(gGobjArray_l[0][id] + 8) + 12);
            tpos.vx = m[5];
            tpos.vy = m[6];
            tpos.vz = m[7];
            eye = &tpos;
            tpos.vy = -tpos.vy;
            dir.vx = tpos.vx - npcPos_l[0].vx;
            dir.vy = tpos.vy - npcPos_l[0].vy;
            dir.vz = tpos.vz - npcPos_l[0].vz;
            GTEMath_VectorNormal_l(&dir, &dir);
            } else if (SF_VC_PLAYER(id) && (npc->flags & 0x1000)) {
            dir.vx = (*(SfVcNpc **)(obj + 28))->seen[0] - npcPos_l[0].vx;
            dir.vy = (*(SfVcNpc **)(obj + 28))->seen[1] - npcPos_l[0].vy;
            dir.vz = (*(SfVcNpc **)(obj + 28))->seen[2] - npcPos_l[0].vz;
            GTEMath_VectorNormal_l(&dir, &dir);
            } else {
                goto neg;
            }
        } else if (npc->flags & 0x80000) {
        neg:
            f = *(*(SfVcAnim **)(obj + 8))->frames;
            dir.vx = f[2];
            dir.vy = f[5];
            dir.vz = f[8];
            dir.vy = -dir.vy;
            dir.vx = -dir.vx;
            dir.vy = -dir.vy;
            dir.vz = -dir.vz;
        } else {
            g = (*(SfVcAnim **)(obj + 8))->frame;
            dir.vx = g[2];
            dir.vy = g[5];
            dir.vz = g[8];
            dir.vy = 0;
        }
        if (SF_VC_PLAYER(id) && mLosOverride_l[0].flag >= 0
            && (*(uint8_t **)(obj + 28) == 0 || (*(uint32_t *)(*(uint8_t **)(obj + 28) + 12) & 0x30) || mLosOverride_l[0].flag > 0)) {
            tpos.vx = mLosOverride_l[0].vx;
            tpos.vy = mLosOverride_l[0].vy;
            tpos.vz = mLosOverride_l[0].vz;
            eye = &tpos;
        }
        seen = TargetViewConeCheck_l(*(int16_t *)(obj + 2), npcPos_l, &dir, range, cone, eye);
    }
    if (seen)
        NPCRecordPlayerSighting(obj);
    return seen;
}
