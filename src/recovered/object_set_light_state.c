#include <stdint.h>

/* Adapted from SF1's matched ObjectSetLightState in counterpart_matches.c,
 * commit b1815287fcb8aeef9b51da62c2b6f74c030e9364. SF3 toggles mask 0x12,
 * updates every cached 64-byte terrain sector, reads light subtypes directly
 * from its 76-byte object-info records and refreshes eligible single-player
 * render-list animations. All field accesses follow the SF3 retail body.
 *
 * Records are minimum observed views. The halfword subtype view follows the
 * SF1 source convention before promotion to an integer comparison value;
 * original SF3 local declarations and complete object allocations are unknown.
 */

typedef struct {
    uint8_t pad00[42];
    uint8_t type;
    uint8_t pad2B[5];
    int32_t lightReference;
    uint8_t pad34[24];
} LightObjectInfo;
extern LightObjectInfo *gameObjectsInfo;
extern int32_t gTerrSectorCount;
extern uint8_t *gTerrSector;
extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo[];
extern uint8_t **gGobjArray;
extern void EGSAnimHideDetailDef(uint8_t *anim);
extern void EGSAnimShowDetailDef(uint8_t *anim);
extern int32_t TerrainSectorIsCached(int32_t sector);
extern int32_t EGSDisplayFindSectorWithLight(uint8_t *model, int32_t ref);
extern void EGSDisplaySectorLight(int32_t sector, int32_t ref, uint8_t on);
extern void EGSDisplayKillAnimatedLight(int32_t sector, int32_t ref);

void ObjectSetLightState(uint8_t *gobj, int32_t on)
{
    int32_t ref;
    int32_t type = -1;
    uint8_t changed = 0;
    uint8_t *model;
    uint8_t *node;
    uint8_t *other;
    uint16_t flags;
    uint8_t kind;
    int16_t otherType;
    int32_t objectKind;
    int32_t subtype;
    int32_t i;

    ref = gameObjectsInfo[*(int16_t *)(gobj + 2)].lightReference;
    if (on && (gobj[0] & 2))
        return;
    if (!on && !(gobj[0] & 2))
        return;
    if (on) {
        gobj[0] |= 0x12;
        *(uint32_t *)(*(uint8_t **)(gobj + 8) + 24) = 0;
        (*(uint8_t **)(gobj + 8))[9] = 23;
        if ((*(uint8_t **)(gobj + 8))[10] & 8)
            EGSAnimHideDetailDef(*(uint8_t **)(gobj + 8));
    } else {
        gobj[0] &= ~0x12;
        (*(uint8_t **)(gobj + 8))[9] = 64;
        if ((*(uint8_t **)(gobj + 8))[10] & 8)
            EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
    for (i = 0; i < gTerrSectorCount; i++) {
        if (TerrainSectorIsCached(i)) {
            model = *(uint8_t **)(gTerrSector + i * 64);
            if (EGSDisplayFindSectorWithLight(model, ref) == 0) {
                type = gameObjectsInfo[*(int16_t *)(gobj + 2)].type;
                if (type != 52 && type != 54 && type != 53)
                    EGSDisplaySectorLight(*(int32_t *)(*(uint8_t **)(model + 16) + 32), ref, on);
                else
                    EGSDisplayKillAnimatedLight(*(int32_t *)(*(uint8_t **)(model + 16) + 32), ref);
                changed = 1;
            }
        }
    }
    if (changed && type != 128 && !gMultiPlayerFlag) {
        node = *(uint8_t **)(**(uint8_t ***)(*(uint8_t **)(gPlayerInfo[0] + 0x20) + 0xF8) + 0x8C);
        while (node) {
            flags = *(uint16_t *)(*(uint8_t **)node + 0x14);
            if (flags & 0x2000) {
                other = gGobjArray[flags & 0x3FF];
                kind = other[0x26];
                objectKind = kind;
                otherType = gameObjectsInfo[*(int16_t *)(other + 2)].type;
                subtype = otherType;
                if (objectKind != 14 && objectKind != 4 && objectKind != 11 && subtype != 10 && subtype != 71 && kind != 1 && kind != 2) {
                    *(uint32_t *)(*(uint8_t **)(other + 8) + 24) = 0;
                    (*(uint8_t **)(other + 8))[9] = 16;
                    (*(uint8_t **)(other + 8))[9] = 64;
                }
            }
            node = *(uint8_t **)(node + 8);
        }
    }
}
