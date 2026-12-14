/* SF3 retail BIN/INIT.OVL +0x31F8: LevelCreateGOBJ (1,280 bytes), the last routine of INIT. Name: the INIT symbol 0x80161B70 that
 * OBJ_SCEN / OBJ_FNPC call (bnr_module_scope init_references, SF2 LevelCreateGOBJ binding); no SF1/SF2 C for it (SF1's INIT twin
 * 0x8014C94C has no counting loops - shape guide only). Written for SF3 from the retail disassembly. Creates the animation of
 * game object 'id': HMD (shared block or counted instances), EMD or simple model; then position/matrix, display flags, aux model.
 * FORCED (owner rule, last resort): five constructs, each marked below; each removal was tested to break the match. */
#include <stdint.h>

typedef struct LcgObjectInfo {
    int32_t model;
    uint8_t attributes[0x20];
    int32_t f24;
    uint8_t unknown28[0x10];
    uint8_t state[0x14];
} LcgObjectInfo;

typedef struct LcgModelInfo {
    uint16_t unknown00;
    uint16_t flags;
    char *name;
    uint32_t data;
    uint32_t unknown0C;
    uint32_t aux;
} LcgModelInfo;

typedef struct LcgGenerator {
    uint8_t unknown00[5];
    uint8_t count;
    uint8_t unknown06[6];
    uint8_t *models;
} LcgGenerator;

typedef struct LcgSub {
    uint8_t unknown00[0x28];
    int32_t f28;
} LcgSub;

typedef struct LcgFrame {
    uint8_t unknown00[0x20];
    LcgSub *sub;
} LcgFrame;

typedef struct LcgAnimModel {
    uint8_t unknown00[0x24];
    uint32_t aux;
    uint32_t flags;
} LcgAnimModel;

typedef struct LcgAnim {
    uint8_t unknown00[8];
    uint8_t flags;
    uint8_t unknown09;
    uint8_t displayFlags;
    uint8_t extraFlags;
    LcgFrame *frame;
    LcgAnimModel *model;
    uint16_t id;
} LcgAnim;

typedef struct LcgGobj {
    uint8_t unknown00[2];
    int16_t id;
    uint8_t unknown04[4];
    LcgAnim *anim;
    uint8_t unknown0C[0xC];
    uint8_t *info;
} LcgGobj;

typedef struct LcgMatrix {
    int16_t m[9];
    int16_t pad;
    int32_t t[3];
} LcgMatrix;

extern LcgObjectInfo *gameObjectsInfo;
extern LcgGobj **gGobjArray;
extern LcgModelInfo *gameObjectsModelInfo;
extern LcgGenerator *generatorInfo;
extern int32_t gLevelGameObjCount, gNPCGeneratorCount;
extern uint32_t sf_level_permanent_hog_word;
extern char D_8015EB5C[];
extern int strlen(const char *);
extern char *strcat(char *, const char *);
extern void EGSHogGetBlockByName(uint32_t, const char *, uint32_t *);
extern void EGSAnimHMDCreate(uint32_t, uint32_t, int32_t, int32_t, LcgAnim **, int32_t);
extern void EGSAnimSimpleCreate(uint32_t, void *, uint32_t, LcgAnim **);
extern void FixupEMDGameObject(uint32_t, LcgAnim *);
extern void LevelGetGameObjectStartPosition(int32_t, int32_t *);
extern void EGSFrameSetPosition(LcgFrame *, int32_t, int32_t *);
extern void LevelGetGameObjectMatrix(int32_t, LcgMatrix *);
extern void EGSFrameSetRotationMatrix(LcgFrame *, int32_t, LcgMatrix *);
extern void EGSFrameUpdateHierarchy(LcgFrame *);

void LevelCreateGOBJ(int16_t id, uint32_t hmd)
{
    LcgMatrix matrix;
    int32_t position[4];
    uint32_t block;
    LcgAnim *anim;
    LcgModelInfo *model;
    LcgGobj *object;
    LcgGenerator *generator;
    LcgObjectInfo *info;
    LcgFrame *frame;
    uint32_t data, aux;
    int32_t kind, instances, i, j;
    /* FORCED: register hint - without it count/i take a3/a2 swapped in the first counting loop (12 words). */
    register int32_t count asm("$6");
    uint8_t found;
    uint16_t flags;
    char *name;
    int32_t ext;
    int32_t n;
    uint8_t *models;
    /* FORCED: test variable - node is set once to 0 (see below) and is the first loop's start index. local-alloc
     * update_equiv_regs then substitutes the constant at its single use and recog swaps the test to retail's
     * 'slt v0,zero,v1'; with a literal 0 cse keeps count canonical ('slt v0,a3,v1', 50 lines off). */
    int32_t node;

    object = gGobjArray[id];
    /* FORCED (part of the node construct): set here, after object, so sched1 picks it (deleted later as a constant
     * equivalence) for the name-load delay slot -> retail's gGobjArray load next to the gameObjectsInfo load and nop at +0x88. */
    node = 0;
    kind = gameObjectsInfo[id].model;
    /* FORCED: integer address arithmetic (as SF1's twin) - &gameObjectsModelInfo[kind] swaps an addu operand order (1 word). */
    model = (LcgModelInfo *)(kind * 20 + (uint32_t)gameObjectsModelInfo);
    name = model->name;
    if (name[0] == 0) {
        object->anim = 0;
        return;
    }
    data = model->data;
    aux = model->aux;
    if (data) {
        ext = model->name[strlen(name) - 3];
        if (ext == 'H') {
            if (hmd == 0) {
                /* FORCED: integer address arithmetic again (the &gameObjectsModelInfo[kind] form is 1 word off). */
                LcgModelInfo *m = (LcgModelInfo *)(kind * 20 + (uint32_t)gameObjectsModelInfo);

                m->name[strlen(m->name) - 4] = 0;
                strcat(gameObjectsModelInfo[kind].name, D_8015EB5C);
                EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[kind].name, &block);
                EGSAnimHMDCreate(data, block, 0, 0, &anim, 0);
                anim->flags |= 0x20;
            } else {
                count = 0;
                found = 0;
                for (i = node; i < gLevelGameObjCount; i++) {
                    if (gameObjectsInfo[i].model == kind)
                        count++;
                }
                for (i = 0; i < gNPCGeneratorCount; i++) {
                    generator = &generatorInfo[i];
                    n = generator->count;
                    models = generator->models;
                    for (j = 0; j < n; j++) {
                        if (models[j] == kind) {
                            found = 1;
                            count += 5;
                        }
                    }
                }
                if (count >= 2) {
                    if (count < 5)
                        instances = count;
                    else
                        instances = 5;
                } else
                    instances = 1;
                EGSAnimHMDCreate(data, hmd, 0, 1, &anim, instances);
                if (found)
                    anim->frame->sub->f28 = 0;
            }
        } else if (ext == 'E') {
            EGSAnimSimpleCreate(data, gameObjectsInfo[id].attributes, 0x1100000, &anim);
            if (aux)
                FixupEMDGameObject(aux, anim);
            FixupEMDGameObject(data, anim);
        } else {
            info = &gameObjectsInfo[id];
            info->f24 = 0;
            EGSAnimSimpleCreate(data, info->attributes, 0x4000000, &anim);
        }
        if (anim) {
            frame = anim->frame;
            anim->id = id + 0x2000;
            LevelGetGameObjectStartPosition(id, position);
            EGSFrameSetPosition(frame, 0, position);
            LevelGetGameObjectMatrix(id, &matrix);
            EGSFrameSetRotationMatrix(frame, 0, &matrix);
            EGSFrameUpdateHierarchy(frame);
            flags = gameObjectsModelInfo[kind].flags;
            if (flags & 1) {
                anim->displayFlags |= 0x20;
                anim->model->flags |= 0x8000;
            } else if (flags & 2) {
                anim->extraFlags |= 1;
            }
            if (gameObjectsModelInfo[kind].flags & 4)
                anim->extraFlags |= 8;
        }
    } else {
        anim = 0;
    }
    object->anim = anim;
    if (anim && aux) {
        anim->model->aux = aux;
        object->anim->displayFlags |= 8;
    }
    object->info = gameObjectsInfo[object->id].state;
    /* FORCED: dead store - keeps node alive past count at cse time so node becomes the class canonical (removing it: 1,272 B). */
    i = node;
}