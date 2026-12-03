#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/use_object_reactivate.c, SF2 retail 0x800AB430); names from the SF2 SYPHON.MAP. */

void UseObjReactivate(uint8_t *gobj)
{
    typedef struct { int32_t model; uint8_t pad[0x26]; uint8_t kind; uint8_t pad2[0x21]; } SfInfo;
    typedef struct { int32_t a; uint8_t *flags; uint8_t pad[0xC]; } SfModelInfo;
    extern uint8_t *gameObjectsInfo_far[];
    extern SfModelInfo *gameObjectsModelInfo_far[];
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern void EGSAnimHideDetailDef(SfAddress);
    extern void HotboxIDMatchToObjectID(int32_t, int32_t *);
    extern void iUseObjectReactivateMessage(uint8_t *, uint32_t, int32_t);
    int32_t flags = gobj[0];
    int32_t kind = gobj[0x26];
    int32_t index;
    gobj[0] = flags & 0xDF;
    if (kind == 13)
        gobj[0] = flags & 0x5F;
    else if (kind == 10) {
        gobj[0] = flags & 0xDB;
        if (*gameObjectsModelInfo_far[0][((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].model].flags != 0) {
            if (((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].kind != 0x47) {
                EGSDisplayRemoveDamage(gobj);
                EGSAnimHideDetailDef(*(SfAddress *)(gobj + 8));
            } else
                *(uint8_t *)(*(uint8_t **)(gobj + 8) + 8) &= 0xF7;
        }
    }
    HotboxIDMatchToObjectID(*(int16_t *)(gobj + 2), &index);
    if (index != -1) {
        iUseObjectReactivateMessage((uint8_t *)gPlayerInfo[0], *(int16_t *)(gobj + 2), index);
        if (gMultiPlayerFlag_far[0] != 0)
            iUseObjectReactivateMessage((uint8_t *)gPlayerInfo[0x165], *(int16_t *)(gobj + 2), index);
    }
}
