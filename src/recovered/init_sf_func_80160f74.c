/* SF3 INIT +0x8644: ported from SF2 src/recovered/overlay_sweep_round8.c (sf_func_80160F74) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* Creates the animated model for a gobj from a level model name and its X-prefixed variant, places it at the object
 * start position and matrix, and attaches the secondary model when present. */
void sf_func_80160F74(int16_t id, char *name) {
    extern void EGSFrameSetRotationMatrix(void *, int32_t, void *);
    extern void EGSFrameUpdateHierarchy(void *);
    extern void EGSAnimSimpleCreate(int32_t, uint8_t *, int32_t, uint8_t **);
    extern void LevelGetGameObjectStartPosition(int32_t, SfVector3Words12 *);
    extern void LevelGetGameObjectMatrix(int32_t, void *);
    uint8_t *obj = (uint8_t *)gGobjArray[id];
    char buf[0x10];
    int32_t m[8];
    SfOffset4 pos;
    uint32_t model, model2;
    uint8_t *anim;
    strcpy(buf, name);
    buf[0] = 'X';
    LevelGetModel((uint32_t)name, &model);
    LevelGetModel((uint32_t)buf, &model2);
    if (model != 0) {
        uint8_t *info = gameObjectsInfo + id * 0x4C;
        *(int32_t *)(info + 0x24) = 0;
        EGSAnimSimpleCreate(model, info + 4, 0x4010000, &anim);
        if (anim != 0) {
            uint8_t *frame;
            *(int32_t *)(anim + 0x18) = 0;
            anim[9] = 0x11;
            frame = *(uint8_t **)(anim + 0xC);
            *(int16_t *)(anim + 0x14) = id + 0x2000;
            LevelGetGameObjectStartPosition(id, (void *)&pos);
            EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
            LevelGetGameObjectMatrix(id, m);
            EGSFrameSetRotationMatrix((void *)frame, 0, (void *)m);
            EGSFrameUpdateHierarchy((void *)frame);
        }
    } else {
        anim = 0;
    }
    *(uint8_t **)(obj + 8) = anim;
    if (anim != 0 && model2 != 0) {
        *(int32_t *)(*(uint8_t **)(anim + 0x10) + 0x24) = model2;
        (*(uint8_t **)(obj + 8))[0xA] |= 8;
    }
    *(uint8_t **)(obj + 0x18) = gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x38;
}
