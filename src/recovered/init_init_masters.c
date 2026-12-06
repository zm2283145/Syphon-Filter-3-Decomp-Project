/* SF3 retail BIN/INIT.OVL +0xDED8..+0xE0F8: InitMasters (148 bytes) and FindMasterAnim (396 bytes), linked as one 544-byte .text that is exactly the retail allocation. InitMasters was ported from the SF2 recovered src/recovered/overlay_init_round69.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT); name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void InitMasters(void)
{
    extern int16_t initObjectCount_801219E0;
    extern int16_t initObjectIndex_801219E2;
    extern SfAddress initObjectArray_80122204;
    extern SfAddress initObjectArray2_80122220;
    int16_t index;
    initObjectArray_80122204 = EGSMemMalloc(initObjectCount_801219E0 * 4);
    initObjectArray2_80122220 = EGSMemMalloc(initObjectCount_801219E0 * 4);
    initObjectIndex_801219E2 = 0;
    for (index = 0; index < initObjectCount_801219E0; index++) {
        ((uint32_t *)(uintptr_t)initObjectArray_80122204)[index] = 0;
    }
}

/* FindMasterAnim (SF2 twin): finds or creates the master animation record for a model. Renamed labels: initObjectIndex_8011ED0E->initObjectIndex_801219E2. */
/* FindMasterAnim: Finds (or creates) the master animation record for a model: initialises the masters on first use, searches masterAnimTMDs, else allocates a 120-byte record (flags, HMD registration or the 0xBADBAD00 marker flag), then clears the record's +0x20/+0x24/+0x2C and stores it in the caller's object. */
void *FindMasterAnim(int32_t *model, struct AnimObj { uint8_t pad00[0x10]; void *master; } *obj, int32_t flags)
{
    struct Master { uint8_t pad00[0x20]; int32_t f20; int32_t f24; int32_t f28; int32_t f2c; uint8_t pad30[0x44]; int32_t f74; };
    extern int16_t initObjectIndex_801219E2;
    extern int16_t maxMasterAnims;
    extern int32_t **masterAnimTMDs;
    extern struct Master **masterAnims;
    extern void InitMasters(void);
    extern void EGSDisplayRegisterHMD(int32_t *model);
    int32_t idx;
    int32_t i;
    struct Master *m;

    idx = -1;
    if (initObjectIndex_801219E2 == -1)
        InitMasters();
    if (model != (int32_t *)-1) {
        for (i = 0; i < maxMasterAnims; i++) {
            if (masterAnimTMDs[i] == 0)
                break;
            if (masterAnimTMDs[i] == model) {
                idx = i;
                break;
            }
        }
    }
    if (idx == -1) {
        idx = initObjectIndex_801219E2;
        m = (struct Master *)EGSMemMalloc(0x78);
        masterAnims[initObjectIndex_801219E2] = m;
        masterAnimTMDs[initObjectIndex_801219E2++] = model;
        m->f28 = flags;
        m->f74 = -1;
        if (flags & 0x400000) {
            if (*model == 0xBADBAD00)
                m->f28 |= 0x800000;
            else
                EGSDisplayRegisterHMD(model);
        }
    }
    m = masterAnims[idx];
    m->f20 = 0;
    m->f24 = 0;
    m->f2c = 0;
    if (obj != 0)
        obj->master = m;
    return m;
}
