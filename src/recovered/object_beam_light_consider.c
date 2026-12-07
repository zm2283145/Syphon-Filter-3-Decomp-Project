#include "sf3/recovered.h"

/* ObjectBeamLightConsider 0x80047A14 (972 bytes): fresh C from the SF3 disassembly (copilot round 10).
 * Places a beam light object 0x1C0 units along the facing of the object's light carrier, averaging
 * the positions of the two linked objects when both are alive, and attaches it to the holder's frame.
 * Keys: the "both dead" and "no partner, dead" paths each clear the holder (gcc cross-jumps them into
 * one copy, which keeps the holder in s1); the partner's position uses its own block-local frame
 * pointer and vectors. */

typedef struct SfBlVec { int32_t x, y, z; } SfBlVec;
typedef struct SfBlFrame { uint8_t pad_0[4]; int16_t sx; uint8_t pad_6[4]; int16_t sy; uint8_t pad_c[4]; int16_t sz; uint8_t pad_12[2]; int32_t x, y, z; } SfBlFrame;
typedef struct SfBlNode { uint8_t pad_0[12]; SfBlFrame *frame; uint8_t pad_10[16]; void *parent; } SfBlNode;
typedef struct SfBlHealth { uint8_t pad_0[8]; int16_t health; } SfBlHealth;
typedef struct SfBlGobj { uint8_t flags; uint8_t pad_1; int16_t id; uint8_t pad_4[4]; SfBlNode *node; uint8_t pad_c[12]; SfBlHealth *healthInfo; } SfBlGobj;
typedef struct SfBlLight { SfBlGobj *gobj; union { int16_t idx; int32_t flags; } u; } SfBlLight;
typedef struct SfBlInfo { uint8_t pad_0[36]; SfBlLight *light; uint8_t pad_28[8]; int32_t lightGobj; uint8_t pad_34[20]; int16_t target; uint8_t pad_4a[2]; } SfBlInfo;

extern SfBlInfo *sfBlInfo __asm__("gameObjectsInfo");
extern SfBlGobj **sfBlGobjs __asm__("gGobjArray");
extern int32_t gExploDir[];
extern void ObjectBeamSetFlashlightParams(SfBlGobj *gobj, int32_t mode);
extern void EGSFrameRemoveNode(SfBlNode *node);
extern void sfBlSetPosition(SfBlNode *node, int32_t a, SfBlVec *pos) __asm__("EGSFrameSetPosition");
extern void EGSFrameSetOrientation(SfBlNode *node, int32_t a, int32_t *rot, int32_t b);
extern void EGSFrameAddNode(SfBlNode *node, SfBlFrame *parent);

void ObjectBeamLightConsider(SfBlGobj *gobj)
{
    SfBlLight *light = sfBlInfo[gobj->id].light;
    int16_t idx = light->u.idx;
    int32_t target = sfBlInfo[gobj->id].target;
    uint8_t single;
    SfBlGobj *holder;
    SfBlGobj *other = 0;
    SfBlFrame *f;
    SfBlVec pos;
    SfBlVec at;
    SfBlVec dir;
    SfBlVec step;

    single = 1;
    if (idx != -1)
        holder = sfBlGobjs[idx];
    else
        holder = 0;
    if (target != -1) {
        other = sfBlGobjs[target];
        if (gobj->healthInfo->health > 0) {
            if (other->healthInfo->health > 0)
                single = 0;
        } else if (other->healthInfo->health > 0) {
            gobj = other;
        } else {
            if (holder != 0) {
                holder->flags &= ~2;
                sfBlInfo[holder->id].lightGobj = 0;
            }
            return;
        }
    } else if (gobj->healthInfo->health <= 0) {
        if (holder != 0) {
            holder->flags &= ~2;
            sfBlInfo[holder->id].lightGobj = 0;
        }
        return;
    }
    f = gobj->node->frame;
    pos.x = f->x;
    pos.y = f->y;
    pos.z = f->z;
    pos.y = -pos.y;
    if (single) {
        ObjectBeamSetFlashlightParams(gobj, 1);
    } else {
        ObjectBeamSetFlashlightParams(gobj, 2);
        {
            SfBlFrame *f2 = other->node->frame;
            SfBlVec p2;
            SfBlVec sum;

            p2.x = f2->x;
            p2.y = f2->y;
            p2.z = f2->z;
            p2.y = -p2.y;
            sum.x = pos.x + p2.x;
            sum.y = pos.y + p2.y;
            sum.z = pos.z + p2.z;
            pos.x = sum.x / 2;
            pos.y = sum.y / 2;
            pos.z = sum.z / 2;
        }
    }
    f = sfBlGobjs[sfBlInfo[gobj->id].lightGobj]->node->frame;
    dir.x = f->sx;
    dir.y = f->sy;
    dir.z = f->sz;
    dir.y = -dir.y;
    step.x = EGSMathFIXMul(dir.x, 0x1C0);
    step.y = EGSMathFIXMul(dir.y, 0x1C0);
    step.z = EGSMathFIXMul(dir.z, 0x1C0);
    at.x = pos.x + step.x;
    at.y = pos.y + step.y;
    at.z = pos.z + step.z;
    if (light->gobj->node->parent)
        EGSFrameRemoveNode(light->gobj->node);
    sfBlSetPosition(light->gobj->node, 0, &at);
    EGSFrameSetOrientation(light->gobj->node, 0, gExploDir, 0);
    light->u.flags |= 0x10000;
    if (holder != 0) {
        sfBlInfo[holder->id].lightGobj = (int32_t)light->gobj;
        EGSFrameAddNode(light->gobj->node, holder->node->frame);
    }
}
