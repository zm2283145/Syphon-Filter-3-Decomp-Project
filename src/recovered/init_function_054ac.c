#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x54AC (652 bytes): InitFunction_054AC. Placeholder offset name; no SF1/SF2
 * name is attested. Interact-objective counter setup: for each level objective object, counts how many of the
 * objective's interact targets are already done (destroyed with no health left, or flagged 0x20 while alive),
 * then formats the "objects remaining" string for each of the two objective slots. Fresh C from the disassembly.
 */

typedef struct SfLevelObjectives {
    int32_t numInteract;
    uint8_t pad04[0x2C];
    int16_t type[11];
    int16_t gobjType[11];
    uint8_t destroyed[11];
    uint8_t pad67[0x7D];
    int32_t interactObj[2];
    int32_t total[2];
    int32_t count[2];
    int16_t list[2][11];
    uint8_t pad128[4];
    char *msg[2];
} SfLevelObjectives;

typedef struct SfObjectiveText {
    uint8_t pad00[0x110];
    int32_t a110[2];
    int32_t a118[2];
    uint8_t pad120[0x30];
    int32_t a150[2];
    int32_t a158[2];
    int32_t a160[2];
    uint8_t pad168[0x10];
    char buf[2][256];
} SfObjectiveText;

typedef struct SfGobjInfo {
    uint8_t pad00[0x2A];
    uint8_t kind;
    uint8_t pad2b[0x1F];
    int16_t type;
} SfGobjInfo;

typedef struct SfGobjAnim {
    uint8_t pad00[8];
    int16_t health;
} SfGobjAnim;

typedef struct SfGobj {
    uint8_t flags;
    uint8_t pad01[0x17];
    SfGobjAnim *anim;
} SfGobj;

extern SfLevelObjectives mLevelObjectives __asm__("levelInteractObjectives");
extern SfObjectiveText *gObjectives;
extern int32_t gLevelGameObjCount;
extern SfGobjInfo *gameObjectsInfo;
extern SfGobj **gGobjArray;
extern void StringObjectiveObjectsRemaining(char *buffer, int32_t format, int32_t plural, int32_t single, int32_t done, int32_t total);

void InitFunction_054AC(void)
{
    SfGobj *gobj;
    int32_t k, i, n, obj, kind, gtype;

    if (mLevelObjectives.numInteract <= 0) {
        return;
    }
    n = mLevelObjectives.numInteract;
    for (k = 0; k < gLevelGameObjCount; k++) {
        gobj = gGobjArray[k];
        if (gobj == 0) {
            continue;
        }
        kind = gameObjectsInfo[k].kind;
        gtype = gameObjectsInfo[k].type;
        for (i = 0; i < n; i++) {
            obj = mLevelObjectives.interactObj[i];
            if (mLevelObjectives.type[obj] != kind) {
                continue;
            }
            if (mLevelObjectives.gobjType[obj] != gtype && mLevelObjectives.gobjType[obj] != -1) {
                continue;
            }
            if (mLevelObjectives.total[i] >= 11) {
                break;
            }
            mLevelObjectives.list[i][mLevelObjectives.total[i]] = k;
            mLevelObjectives.total[i]++;
            if ((!mLevelObjectives.destroyed[obj] && (gobj->flags & 0x20)) || (mLevelObjectives.destroyed[obj] && gobj->anim->health <= 0)) {
                mLevelObjectives.count[i]++;
            }
        }
    }
    for (i = 0; i < mLevelObjectives.numInteract; i++) {
        obj = mLevelObjectives.interactObj[i];
        if (mLevelObjectives.type[obj] != -1) {
            if (mLevelObjectives.msg[i][0] != '.' || mLevelObjectives.msg[i][1] != 0) {
                StringObjectiveObjectsRemaining(gObjectives->buf[i], gObjectives->a150[i], gObjectives->a158[i],
                    gObjectives->a160[i], gObjectives->a118[i], gObjectives->a110[i]);
            }
        }
    }
}
