/* SF3 unit: post_event_cas | PostEventCAS */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_post_event_cas.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void PostEventCAS(short id, int event)
{
    SysPostMessage(1, 2, 0xffff, 0xffff, ((id | (event << 9)) & 0xffff) | 0x1d0000, 0, 0, 0);
}

/* SF3 unit: object_init_data | ObjectInitData */
#include "sf3/recovered.h"

/* ObjectInitData: SF2 SYPHON.MAP name (same position). Ported from SF2 main-a without the SF2-only per-level fan/vehicle sound modes; SF3's string tables hold 20 entries. Level-start reset of the object module tables: targetable list, flashlight
 * special-light data, the ten looping object sound blocks and the string/sound/hanging-string object tables. */
void ObjectInitData(void)
{
    typedef struct { int count; int id[3]; } TargetableList;
    typedef struct { int count; int16_t a[8]; int16_t b[8]; int16_t c[8]; uint8_t on[8]; int mode[8]; } SoundTable;
    typedef struct { int count; int16_t a[20]; int16_t b[20]; int c[20]; } StringTable;
    typedef struct { int count; int a[4]; int b[20]; } HStringInfo; /* SF3 clears 20 entries from +4 and +20 (as retail) */
    extern uint8_t gNotKilledByMovingObject;
    extern TargetableList mObjectTargetableList;
    extern uint32_t mFlashlightData[];
    extern uint32_t mFallingCatwalkSndData[];
    extern uint32_t mFallingDebrisSndData[];
    extern uint32_t mFanSndData[];
    extern uint32_t mGenSndData[];
    extern uint32_t mSmallFireSndData[];
    extern uint32_t mMedFireSndData[];
    extern uint32_t mSirenSndData[];
    extern uint32_t mTgtSpecialSndData[];
    extern uint32_t mVehicleSndData[];
    extern uint32_t mWaterSndData[];
    extern SoundTable gObjectSoundTable;
    extern StringTable gObjectStringTable;
    extern HStringInfo mHStringObjectInfo;
    extern void iObjectFlashlightShow(void);
    extern void iObjectFlashlightHide(void);
    int i;

    gNotKilledByMovingObject = 1;
    mObjectTargetableList.count = 0;
    for (i = 0; i < 3; i++) {
        mObjectTargetableList.id[i] = -1;
    }
    ObjectSpecialLightDataInit(mFlashlightData, (uint32_t)iObjectFlashlightShow, (uint32_t)iObjectFlashlightHide, 0);
    ObjectSoundBlockInit(mFallingCatwalkSndData);
    ObjectSoundBlockInit(mFallingDebrisSndData);
    ObjectSoundBlockInit(mFanSndData);
    ObjectSoundBlockInit(mGenSndData);
    ObjectSoundBlockInit(mSmallFireSndData);
    ObjectSoundBlockInit(mMedFireSndData);
    ObjectSoundBlockInit(mTgtSpecialSndData);
    ObjectSoundBlockInit(mSirenSndData);
    ObjectSoundBlockInit(mVehicleSndData);
    ObjectSoundBlockInit(mWaterSndData);
    gObjectSoundTable.count = 0;
    for (i = 0; i < 8; i++) {
        gObjectSoundTable.a[i] = -1;
        gObjectSoundTable.b[i] = -1;
        gObjectSoundTable.c[i] = 0;
        gObjectSoundTable.on[i] = 0;
        gObjectSoundTable.mode[i] = 4;
    }
    gObjectStringTable.count = 0;
    for (i = 0; i < 20; i++) {
        gObjectStringTable.a[i] = 0;
        gObjectStringTable.b[i] = 0;
        gObjectStringTable.c[i] = 0;
    }
    mHStringObjectInfo.count = 0;
    for (i = 0; i < 20; i++) {
        mHStringObjectInfo.a[i] = -1;
        mHStringObjectInfo.b[i] = -1;
    }
}



/* SF3 unit: obj_id_get_init_position | objIDGetInitPosition */
#include "sf3/recovered.h"

/* gameObjectsInfo is the SF2 prototype SYPHON.MAP name; game object
 * records are 76 bytes with the start position words at +0x18 (authored). */
void objIDGetInitPosition(int16_t id, int32_t *position)
{
    int32_t offset = id * 76;
    uint8_t *base = gameObjectsInfo;
    int32_t *start = (int32_t *)((uint32_t)offset + (uint32_t)base + 0x18);
    position[0] = start[0];
    position[1] = start[1];
    position[2] = start[2];
}
/* SF3 unit: object_id_get_position | ObjectIDGetPosition */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_idget_position.c with the SF3 0x594-byte player record (pad 0x558->0x590); names from the SF2 SYPHON.MAP. */

void ObjectIDGetPosition(short id, int *out)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern uint8_t *gameObjectsModelInfo;
    extern void objIDGetInitPosition(short, int *);
    int *f;
    if (id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && id == *(short *)(gPlayerInfo[1].gobj + 2))
        || **(uint8_t **)(gameObjectsModelInfo + *(int *)(gameObjectsInfo + id * 76) * 20 + 4)) {
        f = *(int **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 12);
        out[0] = f[5];
        out[1] = f[6];
        out[2] = f[7];
        out[1] = -out[1];
    } else {
        objIDGetInitPosition(id, out);
    }
}

/* SF3 unit: obj_id_get_init_orientation | objIDGetInitOrientation */
#include "sf3/recovered.h"

/* gameObjectsInfo is the SF2 prototype SYPHON.MAP name; game object
 * records are 76 bytes with orientation halves at +8/+0x0e/+0x14 (authored). */
void objIDGetInitOrientation(int16_t id, int32_t *orientation)
{
    int32_t offset = id * 76;
    uint8_t *base = gameObjectsInfo;
    uint8_t *info = (uint8_t *)((uint32_t)offset + (uint32_t)base);
    orientation[0] = *(int16_t *)(info + 0x08);
    orientation[1] = *(int16_t *)(info + 0x0e);
    orientation[2] = *(int16_t *)(info + 0x14);
}
/* SF3 unit: object_id_get_orientation | ObjectIDGetOrientation */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_idget_orientation.c with the SF3 0x594-byte player record (pad 0x558->0x590); names from the SF2 SYPHON.MAP. */

void ObjectIDGetOrientation(short id, int *out)
{
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    extern uint8_t *gameObjectsModelInfo;
    extern void objIDGetInitOrientation(short, int *);
    short *f;
    if (id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && id == *(short *)(gPlayerInfo[1].gobj + 2))
        || **(uint8_t **)(gameObjectsModelInfo + *(int *)(gameObjectsInfo + id * 76) * 20 + 4)) {
        f = *(short **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 12);
        out[0] = f[2];
        out[1] = f[5];
        out[2] = f[8];
        out[1] = -out[1];
    } else {
        objIDGetInitOrientation(id, out);
    }
}

/* SF3 unit: object_get_transformed_bounding_box | ObjectGetTransformedBoundingBox */
#include "sf2/recovered.h"

void ObjectGetTransformedBoundingBox(uint8_t *object, int32_t *box)
{
    typedef struct { int32_t x, y, z, pad; } SfBoxVector;
    extern void EGSCollideGetTransformedBox(void *collide, int32_t mode, SfBoxVector *out);
    extern void EGSGeometry_GetBoundingBox(SfBoxVector *points, int32_t count, int32_t *box);
    SfBoxVector corner[8];
    SfBoxVector axes[4];

    EGSCollideGetTransformedBox(*(void **)(object + 8), 0, axes);
    corner[0] = axes[0];
    corner[1].x = axes[0].x + axes[1].x;
    corner[1].y = axes[0].y + axes[1].y;
    corner[1].z = axes[0].z + axes[1].z;
    corner[2].x = axes[0].x + axes[3].x;
    corner[2].y = axes[0].y + axes[3].y;
    corner[2].z = axes[0].z + axes[3].z;
    corner[3].x = axes[1].x + corner[2].x;
    corner[3].y = axes[1].y + corner[2].y;
    corner[3].z = axes[1].z + corner[2].z;
    corner[4].x = corner[0].x + axes[2].x;
    corner[4].y = corner[0].y + axes[2].y;
    corner[4].z = corner[0].z + axes[2].z;
    corner[5].x = corner[1].x + axes[2].x;
    corner[5].y = corner[1].y + axes[2].y;
    corner[5].z = corner[1].z + axes[2].z;
    corner[6].x = corner[2].x + axes[2].x;
    corner[6].y = corner[2].y + axes[2].y;
    corner[6].z = corner[2].z + axes[2].z;
    corner[7].x = corner[3].x + axes[2].x;
    corner[7].y = corner[3].y + axes[2].y;
    corner[7].z = corner[3].z + axes[2].z;
    EGSGeometry_GetBoundingBox(corner, 8, box);
}



/* SF3 unit: object_radar_add_remove | ObjectRadarAdd ObjectRadarRemove */
/* ObjectRadarAdd / ObjectRadarRemove: names from the SF2 prototype SYPHON.MAP.
 * gPlayerInfo +240 holds the interface (radar) handle passed to the radar
 * helpers (SF2: +216); field meaning is a guess. */
#include <stdint.h>

extern uint8_t gMultiPlayerFlag;
extern uint8_t gPlayerInfo[];
extern void InterfaceRadarAddGobj(void *interface, int id);
extern void InterfaceRadarRemoveGobj(void *interface, int id);

void ObjectRadarAdd(int id)
{
    if (!gMultiPlayerFlag) {
        InterfaceRadarAddGobj(*(void **)(gPlayerInfo + 240), id);
    }
}

void ObjectRadarRemove(int id)
{
    if (!gMultiPlayerFlag) {
        InterfaceRadarRemoveGobj(*(void **)(gPlayerInfo + 240), id);
    }
}


/* SF3 unit: object_set_blinking_radar_on | ObjectSetBlinkingRadarOn */
/* ObjectSetBlinkingRadarOn: name from the SF2 prototype SYPHON.MAP. Flags the game object's radar blip as blinking
 * (+39 bit 0x20, plus 0x10 unless its class (+38) is 2 or 17) and adds it to the radar (ObjectRadarAdd) unless its
 * model is flagged and the object has no active state. Field names are guesses. */
#include <stdint.h>

extern uint8_t **gGobjArray;
extern uint8_t *gameObjectsInfo;
extern uint8_t *gameObjectsModelInfo;
extern void ObjectRadarAdd(int32_t id);

void ObjectSetBlinkingRadarOn(int32_t id)
{
    uint8_t *gobj = gGobjArray[id];
    uint8_t flags = gobj[39];

    gobj[39] = flags | 0x20;
    if (gobj[38] != 2 && gobj[38] != 17) {
        gobj[39] = flags | 0x30;
    }
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + id * 76) * 20 + 4) == 0
        || **(int32_t **)(gobj + 8) != 0) {
        ObjectRadarAdd(id);
    }
}
/* SF3 unit: object_clear_blinking_radar | ObjectClearBlinkingRadar */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_clear_blinking_radar.c; names from the SF2 SYPHON.MAP. */

void ObjectClearBlinkingRadar(int id)
{
    extern void ObjectRadarRemove(int);
    unsigned char *object = (unsigned char *)gGobjArray[id];
    int flags = object[0x27];
    int type = object[0x26];
    object[0x27] = flags & ~0x20;
    if (type != 2 && type != 17)
        object[0x27] = flags & ~0x30;
    if (**(int **)(object + 8))
        ObjectRadarRemove(id);
}

/* SF3 unit: special_light | ObjectSpecialLightDataInit */
#include "sf3/recovered.h"

void ObjectSpecialLightDataInit(uint32_t *block, uint32_t a1, uint32_t a2,
                                uint32_t a3)
{
    int32_t i;
    uint32_t fill;
    block[0] = 0;
    fill = (uint32_t)-1;
    for (i = 11; i >= 0; --i)
        block[1 + i] = fill;
    block[13] = (uint32_t)-1;
    block[14] = a1;
    block[15] = a2;
    block[16] = a3;
}

/* SF3 unit: object_special_light_start | ObjectSpecialLightStart */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_special_light_start.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectSpecialLightStart(int *light, short *data)
{
    extern void iObjectSpecialLightCallback();
    extern void SysExeTickQueueTimer(void *, int, int *);
    if (light[0] != 12) {
        light[light[0] + 1] = data[1];
        light[0]++;
        SysExeTickQueueTimer(iObjectSpecialLightCallback, 1, light);
    }
}

/* SF3 unit: object_special_light_stop | ObjectSpecialLightStop */
#include <stdint.h>
#include <stddef.h>
/* ObjectSpecialLightStop: SYPHON.MAP name (SF2 0x800431D0, 380 bytes in both games). Removes object 'data' (id at +2)
 * from the special-light list (count +0, up to 12 ids from +4, current id +52, hide callback +60, may-hide check +64).
 * The current light is then hidden (when the removed one was not the current light, only if there is one and the
 * may-hide check allows it) and the light timer is restarted with no current light. */
typedef struct {
    int count;
    int ids[12];
    int current;
    int pad[1];
    void (*hide)(uint32_t gobj);
    unsigned char (*mayHide)(short *data, int current);
} SfSpecialLight;

void ObjectSpecialLightStop(SfSpecialLight *light, short *data)
{
    extern void iObjectSpecialLightCallback();
    extern void SysExeTickQueueTimer(void *, int, SfSpecialLight *);
    extern uint32_t *gGobjArray;
    unsigned char wasCurrent = 0;
    unsigned char found = 0;
    int n;
    int i;
    int j;
    int k;

    n = light->count;
    for (i = 0; i < n; i++) {
        if (light->ids[i] == data[1]) {
            found = 1;
            wasCurrent = light->ids[i] == light->current;
            break;
        }
    }
    if (!found)
        return;
    if (--light->count < 0)
        light->count = 0;
    n = light->count;
    for (j = i, k = i + 1; j < n; j++, k++)
        light->ids[j] = light->ids[k];
    light->ids[n] = -1;
    if (!wasCurrent) {
        if (light->current == -1)
            return;
        if (light->mayHide == 0)
            return;
        if (!light->mayHide(data, light->current))
            return;
    }
    light->hide(gGobjArray[light->current]);
    light->current = -1;
    SysExeTickQueueTimer(iObjectSpecialLightCallback, 1, light);
}
/* SF3 unit: i_object_special_light_callback | iObjectSpecialLightCallback */
#include "sf3/recovered.h"

/* iObjectSpecialLightCallback: SF2 SYPHON.MAP name by position (512 bytes in both games). Periodic timer callback of
 * a "special light" group: finds the closest (fuzzy XZ distance from the player's position) live object of the
 * group whose flag 0x40 is set, and when it differs from the current one asks the optional filter callback (+64),
 * calls the hide callback (+60) for the old object and the show callback (+56) for the new one. Re-queues itself
 * every 11 ticks. Field names are guesses. */
typedef struct {
    int32_t count;
    int32_t ids[12];
    int32_t current;
    void (*show)(uint8_t *gobj);
    void (*hide)(uint8_t *gobj);
    uint8_t (*filter)(uint8_t *gobj, int32_t current);
} SpecialLightGroup;

typedef struct { int32_t v[4]; } SpecialLightVec;

void iObjectSpecialLightCallback(SpecialLightGroup *group)
{
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern void ObjectIDGetPosition(int32_t id, int32_t *pos);
    extern int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *left, int *right, int *distance);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    int32_t best = -1;
    int32_t bestDist;
    int32_t i;
    int32_t n;
    uint8_t *gobj;
    int32_t pos[4];
    SpecialLightVec cam;
    int32_t dist;
    int32_t cur;

    if (group->count) {
        cam = *(SpecialLightVec *)*(uint8_t **)(gPlayerInfo + 12);
        bestDist = 0x7FFFFFFF;
        n = group->count;
        for (i = 0; i < n; i++) {
            gobj = gGobjArray_l[group->ids[i]];
            ObjectIDGetPosition((int16_t)group->ids[i], pos);
            EGSGeometry_GetFuzzyXZDistancePoint2Point(cam.v, pos, &dist);
            if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 && (gobj[0] & 0x40) && dist < bestDist) {
                best = group->ids[i];
                bestDist = dist;
            }
        }
        if (best != -1 && (cur = group->current) != best) {
            if (group->filter == NULL || !group->filter(gGobjArray_l[best], cur)) {
                if (group->current != -1)
                    group->hide(gGobjArray_l[group->current]);
                group->current = best;
                group->show(gGobjArray_l[best]);
            }
        }
        SysExeTickQueueTimer(iObjectSpecialLightCallback, 11, group);
    }
}
/* SF3 unit: i_object_flashlight_show | iObjectFlashlightShow */
#include "sf3/recovered.h"

/* iObjectFlashlightShow: SYPHON.MAP name. Sets the flashlight object's on bit (posting message 9/4 for type-64
 * objects, clearing the bit otherwise), adds its movement, resets its light offset (+224 of the movement info) to
 * (0, 0xE38E3, 0) and switches its light (gameObjectsInfo[id] +36) on. */
void iObjectFlashlightShow(uint8_t *obj)
{
    struct vec4 { int32_t x, y, z, w; };
    extern void MovementAddGobj(uint8_t *obj);
    extern void EGSDisplayFlashlightOn(void *light);
    struct vec4 v;

    if ((gameObjectsInfo + *(int16_t *)(obj + 2) * 76)[42] == 64) {
        obj[0] |= 1;
        SysPostMessage(9, 4, *(int16_t *)(obj + 2), *(int16_t *)(obj + 2), 0, 0, 0, 0);
    } else {
        obj[0] &= ~1;
    }
    MovementAddGobj(obj);
    v.z = 0;
    v.x = 0;
    v.y = 0xE38E3;
    *(struct vec4 *)(*(uint8_t **)(obj + 12) + 224) = v;
    EGSDisplayFlashlightOn(*(void **)(gameObjectsInfo + *(int16_t *)(obj + 2) * 76 + 36));
}
/* SF3 unit: i_object_flashlight_hide | iObjectFlashlightHide */
#include "sf3/recovered.h"

/* iObjectFlashlightHide: SYPHON.MAP name. Clears the flashlight object's on bit, removes its movement and switches its
 * light (gameObjectsInfo[id] +36) off. */
void iObjectFlashlightHide(uint8_t *obj)
{
    extern void MovementRemoveGobj(uint8_t *obj);
    extern void EGSDisplayFlashlightOff(void *light);

    obj[0] &= ~1;
    MovementRemoveGobj(obj);
    EGSDisplayFlashlightOff(*(void **)(gameObjectsInfo + *(int16_t *)(obj + 2) * 76 + 36));
}
/* SF3 unit: object_rotating_flashlight_sectors_show | ObjectRotatingFlashlightSectorsShow */
#include <stdint.h>

/* ObjectRotatingFlashlightSectorsShow: SF2 SYPHON.MAP name by position (iObjectFlashlightHide,
 * ObjectRotatingFlashlightSectorsShow, iObjectFlashlightSectorsShow in both games; 164 bytes in both). Lights every
 * sector of room 'room' (gLevData + room * 16 + 144, up to 14 entries, 255 ends, 254 skipped) for 'camera' and returns
 * the current sector of player 1's camera (+416). The first argument is unused. */
int32_t ObjectRotatingFlashlightSectorsShow(uint8_t *obj, uint8_t *camera, int32_t room)
{
    extern uint8_t *gLevData;
    extern struct { uint8_t pad[248]; uint8_t **camera; } gPlayerInfo;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    uint8_t *list = gLevData + room * 16 + 144;
    int i;
    int end;

    i = 0;
    end = 255;
loop:
    {
        int sector = *list;
        if (sector == end || i == 14)
            goto done;
        if (sector != 254)
            EGSDisplayFlashlightSector(camera, sector, 1);
        list++;
        i++;
        goto loop;
    }
done:
    return *(int16_t *)(*gPlayerInfo.camera + 416);
}
/* SF3 unit: i_object_flashlight_sectors_show | iObjectFlashlightSectorsShow */
#include "sf2/recovered.h"

int iObjectFlashlightSectorsShow(uint8_t *obj, uint8_t *camera, int room, unsigned char once)
{
    struct act { int count; uint8_t **objs; };
    extern uint8_t *gLevData;
    extern struct act *objActivationList;
    extern struct { uint8_t pad[248]; uint8_t **camera; } gPlayerInfo;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    uint8_t *list = gLevData + room * 16 + 144;
    int i;

    for (i = 0; ; list++, i++) {
        int sector = *list;
        if (sector == 255 || i == 14) {
            break;
        }
        if (sector != 254) {
            struct act *a = &objActivationList[sector];
            int j;
            for (j = 0; j < a->count; j++) {
                if (*(short *)(*(uint8_t **)(a->objs[j] + 52) + 2) == *(short *)(obj + 2)) {
                    EGSDisplayFlashlightSector(camera, sector, 1);
                    if (!once) {
                        return sector;
                    }
                    break;
                }
            }
        }
    }
    return *(short *)(*gPlayerInfo.camera + 416);
}



/* SF3 unit: object_flashlight_sectors_show | ObjectFlashlightSectorsShow */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_flashlight_sectors_show.c; names from the SF2 SYPHON.MAP. */

void ObjectFlashlightSectorsShow(uint8_t *obj, uint8_t *display)
{
    struct activation { int count; uint8_t **list; };
    extern uint8_t *gLevData;
    extern struct activation *objActivationList;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    int count = *(int *)(gLevData + 136);
    int i;
    int j;
    for (i = 0; i < count; i++) {
        struct activation *act = &objActivationList[i];
        for (j = 0; j < act->count; j++) {
            if (*(short *)(*(uint8_t **)(act->list[j] + 52) + 2) == *(short *)(obj + 2)) {
                EGSDisplayFlashlightSector(display, i, 1);
                break;
            }
        }
    }
}

/* SF3 unit: object_flashlight_sectors_hide | ObjectFlashlightSectorsHide */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_flashlight_sectors_hide.c; names from the SF2 SYPHON.MAP. */

void ObjectFlashlightSectorsHide(uint8_t *obj)
{
    extern int gNumSectors;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    uint32_t *sectors = (uint32_t *)(obj + 64);
    int i;
    for (i = 0; i < gNumSectors; i++) {
        if (iBitArrayTest(i, sectors))
            EGSDisplayFlashlightSector(obj, i, 0);
    }
}


/* SF3 unit: object_get_song | ObjectGetSong */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_get_song.c, adapted to SF3 (SF3 clears *song to -1 first); names from the SF2 SYPHON.MAP. */

int ObjectGetSong(int category, int subtype, int type, int *flag, int *song)
{
    extern struct { int count; short category[8]; short subtype[8]; short song[8]; unsigned char flag[8]; int type[8]; } gObjectSoundTable;
    int count;
    int i;
    *song = -1;
    count = gObjectSoundTable.count;
    for (i = 0; i < count; i++) {
        if (gObjectSoundTable.type[i] == type && gObjectSoundTable.category[i] == category
            && (gObjectSoundTable.subtype[i] == subtype || gObjectSoundTable.subtype[i] == -1)) {
            if (gObjectSoundTable.song[i] != -1) {
                *song = gObjectSoundTable.song[i];
                *flag = gObjectSoundTable.flag[i];
                return 1;
            }
            *song = gObjectSoundTable.song[i];
            return 0;
        }
    }
    return 0;
}

/* SF3 unit: object_play_song | ObjectPlaySong */
/* ObjectPlaySong: name from the SF2 prototype SYPHON.MAP. Looks up the bank/song for the object with ObjectGetSong
 * (which fills 'bank' and 'song' through pointers); bank 0 / song 0 plays the periodic song instead, song -1 plays
 * nothing, and song 36 of bank 0 is played without its source object. Returns the voice from SysPlaySong (or the
 * song id). Parameter names are guesses. */
#include <stdint.h>

extern void ObjectGetSong(int32_t a, int32_t b, int32_t c, int32_t *bank, int32_t *song);
extern int32_t SysPlaySong(int32_t bank, int32_t song, int32_t source, int32_t flags);
extern void SysSoundPlayPeriodicSong(int32_t a, int32_t b, int32_t source, int32_t flags);

int16_t ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t bank, int32_t song, int32_t source, int32_t flags)
{
    int32_t src;

    ObjectGetSong(a, b, c, &bank, &song);
    if (bank != 0 || song != 0) {
        if (song == -1) {
            return -1;
        }
        src = source;
        if (bank == 0 && song == 36) {
            src = 0;
        }
        return SysPlaySong(bank, song, src, flags);
    }
    SysSoundPlayPeriodicSong(0, 0, source, flags);
    return song;
}
/* SF3 unit: object_stop_song | ObjectStopSong */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_stop_song.c, adapted to SF3 (periodic song id 13->0); names from the SF2 SYPHON.MAP. */

void ObjectStopSong(int a, int b, int c, int owner, int song)
{
    extern void ObjectGetSong(int, int, int, int *, int *);
    extern void SysStopSong(int, int);
    extern void SysSoundStopPeriodicSong(int, int);
    ObjectGetSong(a, b, c, &owner, &song);
    if (owner != 0 || song != 0) {
        if (song != -1)
            SysStopSong(owner, song);
    } else {
        SysSoundStopPeriodicSong(0, 0);
    }
}

/* SF3 unit: object_start_ambient_sound_check | ObjectStartAmbientSoundCheck */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_start_ambient_sound_check.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectStartAmbientSoundCheck(int a, int b, int c, int d, int e)
{
    extern void ObjectPlaySong(int, int, int, int, int, int, int);
    ObjectPlaySong(a, b, c, -1, -1, d, e);
}

/* SF3 unit: object_stop_ambient_sound_check | ObjectStopAmbientSoundCheck */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_stop_ambient_sound_check.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectStopAmbientSoundCheck(int a, int b, int c)
{
    extern void ObjectStopSong(int, int, int, int, int);
    ObjectStopSong(a, b, c, -1, -1);
}

/* SF3 unit: sound_block | ObjectSoundBlockInit */
#include "sf3/recovered.h"

void ObjectSoundBlockInit(uint32_t *block)
{
    int32_t i;
    uint32_t fill;
    block[1] = 0;
    fill = (uint32_t)-1;
    for (i = 11; i >= 0; --i)
        block[2 + i] = fill;
}

/* SF3 unit: object_snd_gen_start | ObjectSndGenStart */
/* ObjectSndGenStart: names from the SF2 prototype SYPHON.MAP (0x80043D1C); parameter names are guesses. */
#include <stdint.h>
#include <stddef.h>

extern uint8_t *gameObjectsInfo;
extern short ObjectPlaySong(int song, int volume, int loop, int a, int b, uint8_t *obj, int c);

int ObjectSndGenStart(int a, int b, uint8_t *obj)
{
    int handle = obj[1] & 0x7F;

    if (handle == 0) {
        int song = (short)ObjectPlaySong((gameObjectsInfo + *(short *)(obj + 2) * 76)[42], *(short *)((gameObjectsInfo + *(short *)(obj + 2) * 76) + 74), 1, a, b, obj[38] != 17 ? obj : NULL, 0);
        if (song != -1) {
            obj[1] = (obj[1] & 0x80) | (song & 0x7F);
        }
        handle = song;
    }
    return handle;
}






/* SF3 unit: object_snd_gen_stop | ObjectSndGenStop */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_snd_gen_stop.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectSndGenStop(int object, unsigned char *sound)
{
    extern void SysStopSong(int, int);
    int song = sound[1] & 0x7f;
    if (song) {
        SysStopSong(object, song);
        sound[1] &= 0x80;
    }
}

/* SF3 unit: object_sound_block_loop_start | ObjectSoundBlockLoopStart */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_sound_block_loop_start.c; names from the SF2 SYPHON.MAP. */

void ObjectSoundBlockLoopStart(int *block, int a, int b, short *object)
{
    extern void iObjectSoundBlockLoopCallback();
    extern void SysExeTickQueueTimer(void *, int, int *);
    int count;
    int i;
    block[14] = a;
    block[15] = b;
    if (block[1] == 12)
        return;
    count = block[1];
    for (i = 0; i < count; i++) {
        if (block[i + 2] == object[1])
            return;
    }
    block[count + 2] = object[1];
    block[1]++;
    SysExeTickQueueTimer(iObjectSoundBlockLoopCallback, 1, block);
}

/* SF3 unit: object_sound_block_loop_stop | ObjectSoundBlockLoopStop */
/* ObjectSoundBlockLoopStop: ported from SF2 src/recovered/sf2_object_sound_block_loop_stop.c (ObjectSoundBlockLoopStop, SF2 0x80045244, 208 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 twin and the existing SF3 linker label. */
#include "sf2/recovered.h"

void ObjectSoundBlockLoopStop(int *block, unsigned char *sound)
{
    extern void ObjectSndGenStop(int, unsigned char *);
    int count;
    int i;
    int j;

    block[1]--;
    if (block[1] < 0)
        block[1] = 0;
    count = block[1];
    for (i = 0; i < count; i++) {
        if (block[i + 2] == ((short *)sound)[1])
            break;
    }
    j = i + 1;
    if (i < count) {
        for (; i < count; i++, j++)
            block[i + 2] = block[j + 2];
    }
    block[count + 2] = -1;
    if (sound[1] & 0x7f)
        ObjectSndGenStop(block[14], sound);
}

/* SF3 unit: i_object_sound_block_loop_stop_all | iObjectSoundBlockLoopStopAll */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_object_sound_block_loop_stop_all.c; names from the SF2 SYPHON.MAP. */

void iObjectSoundBlockLoopStopAll(int *block)
{
    extern void ObjectSndGenStop(int, unsigned char *);
    int count = block[1];
    int i;
    for (i = 0; i < count; i++) {
        unsigned char *gobj = (unsigned char *)gGobjArray[block[i + 2]];
        if (gobj[1] & 0x7f) {
            ObjectSndGenStop(block[14], gobj);
            block[i + 2] = -1;
        }
    }
    block[1] = 0;
}

/* SF3 unit: i_object_sound_block_loop_callback | iObjectSoundBlockLoopCallback */
/* iObjectSoundBlockLoopCallback: ported from SF2 src/recovered/sf2_sweep_round3.c (iObjectSoundBlockLoopCallback, SF2 0x800453C4, 888 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 twin and the existing SF3 linker label. */
#include "sf2/recovered.h"

/* SYPHON.MAP iObjectSoundBlockLoopCallback. Starts the looping sound on the
 * live members of a sound block (all of them, or only the one nearest the
 * player) and re-queues itself every five ticks. */
void iObjectSoundBlockLoopCallback(uint8_t *block)
{
#define ALIVE(g) (*(int16_t *)(*(uint8_t **)((g) + 0x18) + 8) > 0 || (g)[0x26] == 7 || (g)[0x26] == 0x11 || (gameObjectsInfo + *(int16_t *)((g) + 2) * 0x4C)[0x2A] == 0x1F)
    extern uint8_t *gPlayerInfo;
    extern void ObjectIDGetPosition(int16_t id, int32_t *pos);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *a, int32_t *b, int32_t *dist);
    extern void ObjectSndGenStart(int32_t snd, int32_t arg, uint8_t *gobj);
    extern void ObjectSndGenStop(int32_t snd, uint8_t *gobj);
    extern void SysExeTickQueueTimer(void (*cb)(uint8_t *), int32_t ticks, uint8_t *arg);
    struct { int32_t v[4]; } pos;
    struct { int32_t v[4]; } player;
    int32_t dist;
    int32_t bestId;
    int32_t best;
    int32_t active;
    int32_t count;
    int32_t i;
    uint8_t *gobj;

    bestId = -1;
    if (*(int32_t *)(block + 4) == 0) return;
    best = 0x7FFFFFFF;
    player = *(typeof(player) *)*(uint8_t **)(gPlayerInfo + 0xC);
    active = 0;
    count = *(int32_t *)(block + 4);
    for (i = 0; i < count; i++) {
        gobj = (uint8_t *)gGobjArray[((int32_t *)(block + 8))[i]];
        ObjectIDGetPosition(((int32_t *)(block + 8))[i], pos.v);
        EGSGeometry_GetFuzzyXZDistancePoint2Point(player.v, pos.v, &dist);
        if ((gobj[0] & 0x40) && ALIVE(gobj)) {
            if (*(int32_t *)block >= 2) {
                if (active == *(int32_t *)block) continue;
                if (!(gobj[1] & 0x7F)) {
                    ObjectSndGenStart(*(int32_t *)(block + 0x38), *(int32_t *)(block + 0x3C), gobj);
                }
            } else if (dist < best) {
                bestId = ((int32_t *)(block + 8))[i];
                best = dist;
            }
            if (gobj[1] & 0x7F) {
                active++;
            }
        }
        if ((gobj[1] & 0x7F) && !(gobj[0] & 0x40) && ALIVE(gobj)) {
            ObjectSndGenStop(*(int32_t *)(block + 0x38), gobj);
        }
    }
    if (*(int32_t *)block == 1 && bestId != -1) {
        if (active > 0) {
            for (i = 0; i < count; i++) {
                gobj = (uint8_t *)gGobjArray[((int32_t *)(block + 8))[i]];
                if (*(int16_t *)(gobj + 2) != bestId && (gobj[1] & 0x7F)) {
                    ObjectSndGenStop(*(int32_t *)(block + 0x38), gobj);
                }
            }
        }
        gobj = (uint8_t *)gGobjArray[bestId];
        if (!(gobj[1] & 0x7F)) {
            ObjectSndGenStart(*(int32_t *)(block + 0x38), *(int32_t *)(block + 0x3C), gobj);
        }
    }
    SysExeTickQueueTimer(iObjectSoundBlockLoopCallback, 5, block);
#undef ALIVE
}

/* SF3 unit: object_remove_and_ignore_bullet_holes | ObjectRemoveAndIgnoreBulletHoles */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_remove_and_ignore_bullet_holes.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectRemoveAndIgnoreBulletHoles(unsigned char *object)
{
    extern void EGSDisplayRemoveDamage(unsigned char *);
    if (object[0x24] & 0x80) {
        object[0x24] &= 0x7f;
        EGSDisplayRemoveDamage(object);
    }
}

/* SF3 unit: object_force_anim_display_state | ObjectForceAnimDisplayState */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_force_anim_display_state.c; names from the SF2 SYPHON.MAP. */

void ObjectForceAnimDisplayState(uint8_t *obj, int show)
{
    extern void EGSDisplayAddAnim(uint8_t *, uint8_t *);
    extern void EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
    if (obj[39] & 2)
        return;
    if (show) {
        EGSDisplayAddAnim(gCameraArray, *(uint8_t **)(obj + 8));
        (*(uint8_t **)(obj + 8))[8] &= ~8;
        SysPostMessage(5, 5, *(short *)(obj + 2), *(short *)(obj + 2), 0, 0, 0, 0);
    } else {
        SysPostMessage(4, 5, *(short *)(obj + 2), *(short *)(obj + 2), 0, 0, 0, 0);
        (*(uint8_t **)(obj + 8))[8] |= 8;
        EGSDisplayDeleteAnim(gCameraArray, *(uint8_t **)(obj + 8));
    }
}

/* SF3 unit: object_hierarchial_parts_processing | ObjectHierarchialPartsProcessing */
#include "sf3/recovered.h"

/* ObjectHierarchialPartsProcessing: SF2 prototype SYPHON.MAP name. Calls fn on every game object
 * that hangs off the given parent (parent id in its object info: field 72 for class-4 objects,
 * field 48 otherwise) and passes test, then on that part's own linked object. Field names are
 * guesses. */
typedef struct {
    uint8_t pad0[42];
    uint8_t kind;
    uint8_t pad43[5];
    int32_t parent;
    uint8_t pad52[20];
    int16_t link;
    int16_t pad74;
} ObjectInfo76;

extern int32_t gLevelGameObjCount;

void ObjectHierarchialPartsProcessing(uint8_t *parent, void *arg, uint8_t (*test)(uint8_t *, int),
                                      void (*fn)(uint8_t *, void *))
{
    int i;
    int id;
    uint8_t *part;

    for (i = 0; i < gLevelGameObjCount; i++) {
        part = (uint8_t *)gGobjArray[i];
        if (part == NULL)
            continue;
        if (part[38] != 4)
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].parent;
        else
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].link;
        if (id != *(int16_t *)(parent + 2))
            continue;
        if (!test(part, ((ObjectInfo76 *)gameObjectsInfo)[i].kind))
            continue;
        fn(part, arg);
        if (part[38] != 4) {
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].link;
            if (id != -1)
                fn((uint8_t *)gGobjArray[id], arg);
        }
    }
}

/* SF3 unit: object_invisible_match_to_ref_id | ObjectInvisibleMatchToRefID */
/* ObjectInvisibleMatchToRefID: names from the SF2 prototype SYPHON.MAP (0x80044628). The inactive-gobj test is a statement-expression macro, as in the SF1 match of ObjectMatchToRefIDByCatID; it also produces retail's empty 8-byte frame. */
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t pad0[42];
    uint8_t type;
    uint8_t pad1[5];
    int32_t refID;
    uint8_t pad2[24];
} GameObjectInfo; /* 76-byte record; field names are guesses */

extern GameObjectInfo *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern int gLevelGameObjCount;

#define OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = gGobjArray[_i]; \
    if (_g == NULL || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })

int ObjectInvisibleMatchToRefID(short refID, short type)
{
    int i;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (OBJECT_GOBJ_INACTIVE(i) && type == gameObjectsInfo[i].type &&
            gameObjectsInfo[i].refID == refID) {
            return i;
        }
    }
    return refID;
}




/* SF3 unit: object_match_to_ref_id | ObjectMatchToRefID */
/* ObjectMatchToRefID: names from the SF2 prototype SYPHON.MAP (0x800446E8). */
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t pad0[42];
    uint8_t type;
    uint8_t pad1[5];
    int32_t refID;
    uint8_t pad2[24];
} GameObjectInfo; /* 76-byte record; field names are guesses */

extern GameObjectInfo *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern int gLevelGameObjCount;

#define OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = gGobjArray[_i]; \
    if (_g == NULL || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })

uint8_t *ObjectMatchToRefID(short refID, short type)
{
    int i;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!OBJECT_GOBJ_INACTIVE(i) && type == gameObjectsInfo[i].type && gameObjectsInfo[i].refID == refID) {
            uint8_t *gobj = gGobjArray[i];

            if (gobj != NULL && gobj[38] != 4) {
                return gobj;
            }
        }
    }
    return gGobjArray[refID];
}


/* SF3 unit: object_match_to_ref_id_by_cat_id | ObjectMatchToRefIDByCatID */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_match_to_ref_idby_cat_id.c; names from the SF2 SYPHON.MAP. */

uint8_t *ObjectMatchToRefIDByCatID(short ref, short category)
{
    extern int gLevelGameObjCount;
    extern int LevelGameObjectIsInvisibleClass(short);
    int i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!(unsigned char)LevelGameObjectIsInvisibleClass(i)) {
            uint8_t *gobj = (uint8_t *)gGobjArray[i];
            if (gobj && category == gobj[38] && *(int *)(gameObjectsInfo + i * 76 + 48) == ref)
                return gobj;
        }
    }
    return (uint8_t *)gGobjArray[ref];
}

/* SF3 unit: object_match_to_ref_id2_by_cat_id | ObjectMatchToRefID2ByCatID */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_match_to_ref_id2_by_cat_id.c; names from the SF2 SYPHON.MAP. */

int ObjectMatchToRefID2ByCatID(int ref, int category, int *out)
{
    extern int gLevelGameObjCount;
    extern int LevelGameObjectIsInvisibleClass(short);
    int i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!(unsigned char)LevelGameObjectIsInvisibleClass(i)) {
            uint8_t *gobj = (uint8_t *)gGobjArray[i];
            if (gobj && category == gobj[38] && *(short *)(gameObjectsInfo + i * 76 + 72) == ref) {
                *out = i;
                return 1;
            }
        }
    }
    *out = ref;
    return 0;
}

/* SF3 unit: object_match_two_to_ref_id | ObjectMatchTwoToRefID */
/* ObjectMatchTwoToRefID: names from the SF2 prototype SYPHON.MAP (0x800449CC). */
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t pad0[42];
    uint8_t type;
    uint8_t pad1[5];
    int32_t refID;
    uint8_t pad2[24];
} GameObjectInfo; /* 76-byte record; field names are guesses */

extern GameObjectInfo *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern int gLevelGameObjCount;

#define OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = gGobjArray[_i]; \
    if (_g == NULL || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })

int ObjectMatchTwoToRefID(int refID, int type, int *first, int *second, unsigned char reset)
{
    int i;

    if (reset) {
        *first = -1;
    }
    *second = -1;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (type == gameObjectsInfo[i].type && gameObjectsInfo[i].refID == refID) {
            if (OBJECT_GOBJ_INACTIVE(i) || gGobjArray[i][38] != 4) {
                if (*first == -1) {
                    *first = i;
                } else if (*first != i) {
                    *second = i;
                    return 1;
                }
            }
        }
    }
    return 0;
}


/* SF3 unit: object_ref_multi_syspostmsg4_ex | ObjectRefMultiSYSPOSTMSG4Ex */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_ref_multi_syspostmsg4_ex.c; names from the SF2 SYPHON.MAP. */

void ObjectRefMultiSYSPOSTMSG4Ex(short id, short from, unsigned char type, unsigned char message,
                                 uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7)
{
    short cur = id;
    unsigned char more = 1;

    do {
        cur = *(int *)(gameObjectsInfo + cur * 76 + 48);
        if (cur != -1) {
            uint8_t *g = (uint8_t *)gGobjArray[cur];
            if (g && g[38] == 4) {
                more = 0;
            }
            SysPostMessage(type, message, from, cur, arg4, arg5, arg6, arg7);
        } else {
            more = 0;
        }
    } while (more);
}

/* SF3 unit: object_turn_on_string | ObjectTurnOnString */
#include "sf3/recovered.h"

void ObjectTurnOnString(int16_t *object)
{
    extern struct {
        int32_t count;
        int32_t object_id[4];
        int32_t string_id[4];
    } mHStringObjectInfo;
    extern struct {
        int32_t count;
        int16_t object_class[20];
        int16_t object_subtype[20];
        char *string[20];
    } gObjectStringTable;
    extern struct { uint8_t unknown_00[0xf0]; int32_t interface; uint8_t unknown_f4[0x468]; } gPlayerInfo[];
    extern int32_t InterfaceAddMarker(int32_t interface, int16_t *object, char *string, int32_t color);
    int32_t count = mHStringObjectInfo.count;
    uint8_t *info;
    char *string;
    int32_t object_class, object_subtype;
    int32_t i;

    if (count >= 4)
        return;
    for (i = 0; i < count; i++)
        if (mHStringObjectInfo.object_id[i] == object[1])
            return;
    i = 0;
    count = gObjectStringTable.count;
    info = (uint8_t *)(object[1] * 76 + (uintptr_t)gameObjectsInfo);
    object_class = info[42];
    object_subtype = *(int16_t *)(info + 74);
    string = 0;
    for (; i < count; i++) {
        if (gObjectStringTable.object_class[i] == object_class
            && (gObjectStringTable.object_subtype[i] == object_subtype
                || gObjectStringTable.object_subtype[i] == -1)) {
            string = gObjectStringTable.string[i];
            break;
        }
    }
    if (string) {
        count = mHStringObjectInfo.count;
        mHStringObjectInfo.object_id[count] = object[1];
        mHStringObjectInfo.string_id[count] = InterfaceAddMarker(gPlayerInfo[0].interface, object, string, -1);
        mHStringObjectInfo.count++;
    }
}



/* SF3 unit: object_turn_off_string | ObjectTurnOffString */
#include "sf2/recovered.h"

void ObjectTurnOffString(int16_t *object)
{
    extern struct {
        int32_t count;
        int32_t object_id[4];
        int32_t string_id[4];
    } mHStringObjectInfo;
    extern void TextRemoveString(int32_t id);
    int32_t count = mHStringObjectInfo.count;
    uint8_t found;
    int32_t i, j, k;

    if (count > 0) {
        found = 0;
        for (i = 0; i < count; i++) {
            if (mHStringObjectInfo.object_id[i] == object[1]) {
                if (mHStringObjectInfo.string_id[i] != -1)
                    TextRemoveString(mHStringObjectInfo.string_id[i]);
                found = 1;
            }
        }
        if (found) {
            count = --mHStringObjectInfo.count;
            for (j = i, k = i + 1; j < count; j++, k++) {
                mHStringObjectInfo.object_id[j] = mHStringObjectInfo.object_id[k];
                mHStringObjectInfo.string_id[j] = mHStringObjectInfo.string_id[k];
            }
            mHStringObjectInfo.object_id[count] = -1;
            mHStringObjectInfo.string_id[count] = -1;
        }
    }
}




/* SF3 unit: i_object_explosion_fx | iObjectExplosionFX */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_object_explosion_fx.c with the SF3 player camera offset (0xe0->0xf8); names from the SF2 SYPHON.MAP. */

void iObjectExplosionFX(int object, int song, int intensity)
{
    extern char *gPlayerInfo;
    extern void SysPlaySong(int, int, int, int);
    extern int gExploShakeVector[];
    extern void GameCameraShakeStart(int, int, int, int, int *, int, int);
    int camera = *(int *)(*(char **)(gPlayerInfo + 0x20) + 0xf8);
    SysPlaySong(1, song, 0, object);
    GameCameraShakeStart(camera, 0, intensity, 1, gExploShakeVector, 0, 0);
}

/* SF3 unit: object_huge_explosion | ObjectHugeExplosion */
#include "sf3/recovered.h"

/* ObjectHugeExplosion: name from the SF2 prototype SYPHON.MAP (positional, between
 * iObjectExplosionFX and ObjectExplosion; SF2 size 148 = SF3 size). The position copy is built
 * but not passed on in retail. */
extern uint8_t gDeviceDetonated;
extern void iObjectExplosionFX(int, int, int);
extern void ObjectBigFireSndStart(void);
extern void ParticleFireWaveDeath(void);
extern void DamageKillAllPeople(int, int);

void ObjectHugeExplosion(uint8_t *gobj, int arg)
{
    int32_t pos[3];
    int32_t *frame;
    int32_t y;

    if (!gDeviceDetonated) {
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        pos[0] = frame[5];
        gDeviceDetonated = 1;
        y = frame[6];
        *(volatile int32_t *)&pos[1] = y;
        *(volatile int32_t *)&pos[1] = -y;
        pos[2] = frame[7];
        iObjectExplosionFX(0, 21, 10);
        ObjectBigFireSndStart();
        ParticleFireWaveDeath();
        DamageKillAllPeople(arg, 18);
    }
}

/* SF3 unit: object_explosion | ObjectExplosion */
#include "sf3/recovered.h"

void ObjectExplosion(int object, int size, int damage)
{
    extern void iObjectExplosionFX(int, int, int);
    extern int gExploDir[];
    extern void ParticleExplosion(int, int, int *, int, int);
    extern void DamageExplosion(int, int, int);
    iObjectExplosionFX(object, 20, 5);
    ParticleExplosion(-1, object, gExploDir, size, 0);
    DamageExplosion(damage, object, 0);
}

/* SF3 unit: object_night_vision_state | ObjectNightVisionGetState ObjectNightVisionSetState */
#include "sf3/recovered.h"

/* Game object records are 76 bytes (authored view). gNightVisionGobjID is
 * the SF2 prototype SYPHON.MAP name of the selected night-vision object. */
typedef struct SfGameObjectFlags76 {
    uint8_t unknown_00[0x24];
    uint8_t flags_24;
    uint8_t unknown_25[0x27];
} SfGameObjectFlags76;

extern SfGameObjectFlags76 *gameObjectsInfoFlags;
extern int16_t gNightVisionGobjID;

uint32_t ObjectNightVisionGetState(void)
{
    int32_t id = gNightVisionGobjID;
    uint32_t state = 0;
    if (id != -1) {
        SfGameObjectFlags76 *info = &gameObjectsInfoFlags[id];
        state = info->flags_24 & 2;
    }
    return state;
}

void ObjectNightVisionSetState(uint8_t enable)
{
    int32_t id = gNightVisionGobjID;
    if (id != -1)
        SysPostMessage(enable ? 16 : 17, 5, id, id, 0, 0, 0, 0);
}
/* SF3 unit: object_save_position | ObjectSavePosition */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_save_position.c; names from the SF2 SYPHON.MAP. */

void ObjectSavePosition(uint8_t *obj, uint8_t *save)
{
    struct { short x, y, z; } pos;
    int v[3];
    if ((obj[0] & 8) && *(short *)(*(uint8_t **)(obj + 24) + 8) > 0) {
        int *m = *(int **)(*(uint8_t **)(obj + 8) + 12);
        v[0] = m[5];
        v[1] = m[6];
        v[2] = m[7];
        v[1] = -v[1];
        pos.x = v[0];
        pos.y = v[1];
        pos.z = v[2];
    } else {
        pos.x = obj[0];
        pos.y = -32768;
        pos.z = obj[1];
    }
    **(int **)(save + 12) = (unsigned short)pos.x | ((unsigned short)pos.y << 16);
    **(short **)(save + 16) = pos.z;
}

/* SF3 unit: object_restore_position | iObjectRestorePosition */
#include "sf3/recovered.h"

int32_t iObjectRestorePosition(uint32_t unused, const uint8_t *saved,
                                int32_t *output)
{
    int16_t position[3];
    register uint32_t first __asm__("$3") =
        *(const uint16_t *)(uintptr_t)
        *(const volatile SfAddress *)(saved + 0x0c);
    position[0] = first;
    __asm__ volatile ("" : : "r" (first), "m" (position[0]) : "memory");
    position[1] = *(const int16_t *)((uintptr_t)
        *(const volatile SfAddress *)(saved + 0x0c) + 2);
    __asm__ volatile ("" : : "r" (first), "m" (position[1]) : "memory");
    position[2] = *(const int16_t *)(uintptr_t)
        *(const SfAddress *)(saved + 0x10);
    output[0] = (int16_t)first;
    __asm__ volatile ("" : : : "memory");
    output[1] = position[1];
    output[2] = position[2];
    return position[1] != -32768;
}

/* SF3 unit: object_restore_position_npath_info | ObjectRestorePositionNPathInfo */
#include "sf3/recovered.h"

int ObjectRestorePositionNPathInfo(uint8_t *obj, const uint8_t *saved)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { uint8_t low : 3; uint8_t restored : 1; uint8_t high : 4; } ObjFlags;
    extern void EGSFrameUpdateHierarchy(uint8_t *frame);
    extern int32_t PathGetNumPoints(uint8_t *obj);
    extern void PathGetPoint(uint8_t *obj, int32_t index, Vec *point);
    Vec pos;
    Vec a;
    Vec b;
    Vec d;
    uint8_t *frame;
    int32_t i;
    int32_t n;

    if ((uint8_t)iObjectRestorePosition((uint32_t)obj, saved, &pos.x)) {
        ((ObjFlags *)obj)->restored = 1;
        frame = *(uint8_t **)(*(uint8_t **)(obj + 8) + 12);
        EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
        if (*(int32_t *)(frame + 32) != 0)
            EGSFrameUpdateHierarchy(frame);
        *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = 0;
        *(int32_t *)(*(uint8_t **)(obj + 12) + 300) = 0;
        n = PathGetNumPoints(obj);
        PathGetPoint(obj, 0, &a);
        for (i = 1; i < n; i++) {
            PathGetPoint(obj, i, &b);
            d.x = b.x - a.x;
            d.y = b.y - a.y;
            d.z = b.z - a.z;
            GTEMath_VectorNormal((uint32_t *)&d, (uint32_t *)&d);
            if ((pos.x - a.x) * d.x + (pos.z - a.z) * d.z >= 0) {
                *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = i;
                break;
            }
            a = b;
        }
        if (i >= n)
            *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = n - 1;
        return 1;
    }
    obj[0] = pos.x;
    obj[1] = pos.z;
    ((ObjFlags *)obj)->restored = 0;
    return 0;
}

/* SF3 unit: object_multi_state_set_model | ObjectMultiStateSetModel */
#include "sf3/recovered.h"

void ObjectMultiStateSetModel(struct SfMultiStateObject {
                                  int16_t unknown_00;
                                  int16_t id;
                                  uint32_t flags_04;
                                  uint8_t *anim;
                                  uint8_t unknown_0c[27];
                                  uint8_t flags_27;
                              } *object, int32_t state)
{
    extern void EGSAnimHideDetailDef(uint8_t *anim);
    extern void EGSAnimShowDetailDef(uint8_t *anim);

    switch (state) {
    case 0:
        EGSAnimHideDetailDef(object->anim);
        break;
    case 1:
        if (object->anim[10] & 8)
            EGSAnimShowDetailDef(object->anim);
        break;
    case 2: {
        int32_t source = *(int32_t *)(gameObjectsInfo + object->id * 76 + 48);
        if (source != -1) {
            *(uint32_t *)(object->anim + 16) = *(uint32_t *)(*(uint8_t **)((uint8_t *)gGobjArray[source] + 8) + 16);
            EGSAnimHideDetailDef(object->anim);
            object->anim[10] &= ~8;
        }
        break;
    }
    case 3:
        object->flags_04 = (object->flags_04 & ~0xf00) | 0x300;
        object->flags_27 |= 2;
        break;
    }
    object->flags_04 = (object->flags_04 & ~0xf00) | ((state << 8) & 0xf00);
}


/* SF3 unit: object_flashlight_set_params | ObjectBeamSetFlashlightParams */
/* ObjectBeamSetFlashlightParams: SYPHON.MAP name (SF2 0x8004559C; byte-identical to the SF2 integrator's matched source).
 * Renamed from the guess ObjectFlashlightSetParams (main-a round 13). Sets the object's flashlight to the 'on' (220, 13) or 'off' (200, 14) parameters.
 * gameObjectsInfo records are 76 bytes; the light pointer at +36 is a guess. */
#include <stdint.h>
typedef struct { uint8_t pad[36]; void **light; uint8_t pad2[36]; } GameObjectInfo; /* 76 bytes */
extern GameObjectInfo *gameObjectsInfo;
extern void EGSDisplayFlashlightParams(void *light, int a, int b, int c);

void ObjectBeamSetFlashlightParams(int16_t *obj, int on)
{
    if (on == 1)
        EGSDisplayFlashlightParams(*gameObjectsInfo[obj[1]].light, 220, 13, 3);
    else
        EGSDisplayFlashlightParams(*gameObjectsInfo[obj[1]].light, 200, 14, 3);
}


/* SF3 unit: object_beam_light_consider | ObjectBeamLightConsider */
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

/* SF3 unit: object_beam_light_show | ObjectBeamLightShow */
#include "sf3/recovered.h"

/* ObjectBeamLightShow: SF2 SYPHON.MAP name by position (SF2 order ObjectBeamLightConsider, ObjectBeamLightShow,
 * ObjectBeamLightHide, ObjectBeamSourceCanHaveLensFlare; SF3 364 vs SF2 452 bytes). Turns a beam light on unless it
 * is already lit (beam params +4 bit 16) or its switch object (info +72) is an active object with health left:
 * re-evaluates it (ObjectBeamLightConsider, SF2 positional name of 0x80047A14) and, when that lit it, enables the
 * display flashlight and shows the light in the source object's sectors. */
void ObjectBeamLightShow(uint8_t *gobj)
{
    extern void ObjectBeamLightConsider(uint8_t *gobj);
    extern void EGSDisplayFlashlightOn(int32_t light);
    extern void ObjectFlashlightSectorsShow(uint8_t *gobj, int32_t light);
    uint8_t *beam = *(uint8_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36);
    uint8_t *source;
    uint8_t *other;

    if (*(int16_t *)(beam + 4) != -1)
        source = gGobjArray[*(int16_t *)(beam + 4)];
    else
        source = NULL;
    if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72) != -1)
        other = gGobjArray[*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72)];
    else
        other = NULL;
    if (beam != NULL && !(*(uint32_t *)(beam + 4) & 0x10000)
        && (other == NULL || !(other[0] & 0x40) || *(int16_t *)(*(uint8_t **)(other + 24) + 8) <= 0)) {
        ObjectBeamLightConsider(gobj);
        if (*(uint32_t *)(beam + 4) & 0x10000) {
            EGSDisplayFlashlightOn(*(int32_t *)beam);
            if (source != NULL)
                ObjectFlashlightSectorsShow(source, *(int32_t *)beam);
        }
    }
}
/* SF3 unit: object_beam_light_hide | ObjectBeamLightHide */
#include "sf3/recovered.h"

/* ObjectBeamLightHide: SF2 SYPHON.MAP name by position (SF2 order ObjectBeamLightConsider, ObjectBeamLightShow,
 * ObjectBeamLightHide, ObjectBeamSourceCanHaveLensFlare). Turns a lit beam light (beam params +4 bit 16) off when the
 * beam object is dead or its switch object (info +72) is not an active object with health left: hides it in the source
 * object's sectors, disables the display flashlight and clears the lit bit. When the beam object is dead but the
 * switch object is alive, the light is handed to the switch object (ObjectBeamLightShow). */
void ObjectBeamLightHide(uint8_t *gobj)
{
    extern void ObjectBeamLightShow(uint8_t *gobj);
    extern void EGSDisplayFlashlightOff(int32_t light);
    /* Retail passes the source object as a second argument (a1); the matched definition only reads the first. */
    extern void ObjectFlashlightSectorsHide(int32_t light, uint8_t *gobj);
    uint8_t *beam = *(uint8_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36);
    uint8_t *source;
    uint8_t *other;

    if (*(int16_t *)(beam + 4) != -1)
        source = gGobjArray[*(int16_t *)(beam + 4)];
    else
        source = NULL;
    if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72) != -1)
        other = gGobjArray[*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72)];
    else
        other = NULL;
    if (beam != NULL && (*(uint32_t *)(beam + 4) & 0x10000)) {
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0 || other == NULL || !(other[0] & 0x40)
            || *(int16_t *)(*(uint8_t **)(other + 24) + 8) <= 0) {
            if (source != NULL)
                ObjectFlashlightSectorsHide(*(int32_t *)beam, source);
            EGSDisplayFlashlightOff(*(int32_t *)beam);
            *(uint32_t *)(beam + 4) &= ~0x10000;
        }
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0 && other != NULL && (other[0] & 0x40)
            && *(int16_t *)(*(uint8_t **)(other + 24) + 8) > 0)
            ObjectBeamLightShow(other);
    }
}
/* SF3 unit: object_beam_source_lens_flare | ObjectBeamSourceCanHaveLensFlare */
#include "sf3/recovered.h"

/* Name from the SF2 prototype SYPHON.MAP; game object records are 76 bytes
 * with the class byte at +0x2a (authored view). Classes 36, 58, 59 and 65
 * can carry a lens flare. */
extern uint8_t *gameObjectsInfoAbs[]; /* alias of gameObjectsInfo */

uint8_t ObjectBeamSourceCanHaveLensFlare(int32_t source)
{
    uint8_t result = 0;
    uint32_t kind = *((uint32_t)(source * 76) + gameObjectsInfoAbs[0] + 0x2a);
    if (kind == 65 || kind == 58 || kind == 59 || kind == 36)
        result = 1;
    return result;
}
/* SF3 unit: object_beam_lens_flare_source | ObjectBeamGetLensFlareSourceObject */
#include "sf3/recovered.h"

/* Names from the SF2 prototype SYPHON.MAP; game object records are 76 bytes
 * with the lens-flare source index at +0x30 (authored view). gGobjArrayFar
 * aliases gGobjArray with an incomplete type (absolute addressing). */
extern SfAddress *gGobjArrayFar[];
extern uint8_t *gameObjectsInfoAbs[]; /* alias of gameObjectsInfo */
extern uint8_t ObjectBeamSourceCanHaveLensFlare(int32_t source);

SfAddress ObjectBeamGetLensFlareSourceObject(int16_t *beam)
{
    int32_t source = *(int32_t *)((uint32_t)(beam[1] * 76) + (uint32_t)gameObjectsInfoAbs[0] + 0x30);
    if (source == -1)
        return 0;
    if (!ObjectBeamSourceCanHaveLensFlare(source))
        return 0;
    return gGobjArrayFar[0][source];
}
/* SF3 unit: object_beam_check_and_destroy | ObjectBeamCheckAndDestroy ObjectBeamRemoveLensFlare */
#include "sf3/recovered.h"

/* ObjectBeamRemoveLensFlare / ObjectBeamCheckAndDestroy: names from the SF2 prototype SYPHON.MAP
 * (positional, after ObjectBeamGetLensFlareSourceObject). Lens flare calls resolve to MultiPlayerLensFlare at 0x80042A90. */
typedef struct { uint8_t pad42[42]; uint8_t kind; uint8_t pad43[29]; int16_t link; int16_t pad74; } BeamObjectInfo;

extern SfAddress ObjectBeamGetLensFlareSourceObject(int16_t *beam);
extern void iObjectBeamSetLensFlare(void *frame, uint8_t on, int32_t offset, int32_t flag, uint8_t occlude);
extern void ObjectBeamLightHide(uint8_t *gobj);
extern int EGSDisplayDeleteAnim(uint8_t *camera, uint8_t *anim);
extern uint8_t gCameraArray[];

void ObjectBeamRemoveLensFlare(uint8_t *gobj)
{
    uint8_t *source = (uint8_t *)(uintptr_t)ObjectBeamGetLensFlareSourceObject((int16_t *)gobj);

    if (source != NULL) {
        void *frame = *(void **)(*(uint8_t **)(source + 8) + 12);
        iObjectBeamSetLensFlare(frame, 0, 0, 0, 0);
    }
}

void ObjectBeamCheckAndDestroy(uint8_t *gobj)
{
    extern BeamObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    int link = gameObjectsInfo_l[*(int16_t *)(gobj + 2)].link;
    uint8_t *beam;

    if (link == -1)
        return;
    if (gameObjectsInfo_l[link].kind != 9)
        return;
    beam = gGobjArray_l[link];
    *(int16_t *)(*(uint8_t **)(beam + 24) + 8) = -1;
    beam[39] |= 2;
    EGSDisplayDeleteAnim(gCameraArray, *(uint8_t **)(beam + 8));
    if (beam[0] & 0x40) {
        if (beam[0] & 2)
            ObjectBeamLightHide(beam);
        ObjectBeamRemoveLensFlare(beam);
    }
}

/* SF3 unit: electronic_stop_shock_sound | iElectronicStopShockSnd */
#include "sf3/recovered.h"

extern uint32_t SysStopSong(uint32_t song, uint32_t channel);

uint32_t iElectronicStopShockSnd(uint32_t channel)
{
    return SysStopSong(1u, channel);
}
/* SF3 unit: object_electric_start_shocked_snd | ObjectElectricStartShockedSnd */
#include "sf3/recovered.h"

void ObjectElectricStartShockedSnd(int object)
{
    extern int SysPlaySong(int, int, int, int);
    extern void iElectronicStopShockSnd();
    extern void SysExeTickQueueTimer(void *, int, int);
    short song = SysPlaySong(1, 48, object, 0);
    SysExeTickQueueTimer(iElectronicStopShockSnd, 10, song);
}

/* SF3 unit: object_electronic_destruction | ObjectElectronicDestruction */
#include "sf3/recovered.h"

void ObjectElectronicDestruction(uint8_t *obj)
{
    struct vec4 { int x, y, z, w; };
    extern struct vec4 gExploDir;
    extern void ParticleSmoke(int, struct vec4 *, struct vec4 *, int, int);
    extern void SysPlaySong(int, int, uint8_t *, int);
    extern void ObjectElectricStartShockedSnd(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    struct vec4 v;
    struct vec4 *p = &v;
    int *m = *(int **)(*(uint8_t **)(obj + 8) + 12);
    v.x = m[5];
    v.y = m[6];
    v.z = m[7];
    v.y = -v.y;
    if (obj[38] != 11) {
        if (obj[38] != 4)
            ParticleSmoke(-1, p, &gExploDir, 1433, 0);
        else
            SysPlaySong(0, 14, obj, 0);
    }
    ObjectElectricStartShockedSnd(obj);
    if ((*(uint8_t **)(obj + 8))[10] & 8)
        EGSAnimShowDetailDef(*(uint8_t **)(obj + 8));
    else if (obj[38] != 4)
        *(short *)(*(uint8_t **)(obj + 24) + 8) = *(short *)(*(uint8_t **)(obj + 24) + 6);
}

/* SF3 unit: object_small_fire_snd_start | ObjectSmallFireSndStart */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_small_fire_snd_start.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectSmallFireSndStart(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStart(mSmallFireSndData, 2, 29, object);
}

/* SF3 unit: object_fire_snd | ObjectBigFireSndStart ObjectBigFireSndStop ObjectMedFireSndStart ObjectMedFireSndStop ObjectSmallFireSndStop */
/* Fire loop sound helpers: names from the SF2 prototype SYPHON.MAP; bodies follow the SF2 sources
 * (sf2_object_*_fire_snd_*.c) with SF3 sound ids (med fire 31, big fire song 35). */
#include <stdint.h>

extern unsigned char gUsingSndBigFire;
extern char mSmallFireSndData[];
extern char mMedFireSndData[];
extern void ObjectSoundBlockLoopStart(char *, int, int, int);
extern void ObjectSoundBlockLoopStop(char *, int);
extern void iObjectSoundBlockLoopStopAll(char *);
extern void SysPlaySong(int, int, int, int);
extern void SysStopSong(int, int);

void ObjectSmallFireSndStop(int object)
{
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStop(mSmallFireSndData, object);
}

void ObjectMedFireSndStart(int object)
{
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStart(mMedFireSndData, 0, 31, object);
}

void ObjectMedFireSndStop(int object)
{
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStop(mMedFireSndData, object);
}

void ObjectBigFireSndStart(void)
{
    if (!gUsingSndBigFire) {
        iObjectSoundBlockLoopStopAll(mSmallFireSndData);
        iObjectSoundBlockLoopStopAll(mMedFireSndData);
        gUsingSndBigFire = 1;
        SysPlaySong(0, 35, 0, 0);
    }
}

void ObjectBigFireSndStop(void)
{
    if (gUsingSndBigFire) {
        gUsingSndBigFire = 0;
        SysStopSong(0, 35);
    }
}


/* SF3 unit: object_glass_force_shatter | ObjectGlassForceShatter */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_glass_force_shatter.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectGlassForceShatter(int object, unsigned char *glass, int c, int d, int e)
{
    extern void iDamageShowParticle(int, unsigned char *, int, int, int);
    short *pane;
    glass[1] &= 0x7f;
    pane = *(short **)(glass + 0x18);
    pane[4] = pane[3];
    iDamageShowParticle(object, glass, c, d, e);
    (*(short **)(glass + 0x18))[4] = -1;
    glass[1] |= 0x80;
}

/* SF3 unit: object_set_light_state | ObjectSetLightState */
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

/* SF3 unit: object_set_sector_lighting | ObjectSetSectorLighting */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800489D8 (428 bytes). ObjectSetSectorLighting: SF2 prototype SYPHON.MAP name (opcode-shape 1.000, 428 B);
 * SF1 retail counterpart 0x8002BDC0 (436 B, shape 0.778). Own SF3 reconstruction in the SF1 Claude match-main round-4
 * form (SF1 src/recovered/claude_main_r4.c, 2026-12-06): for the light sector of a terrain sector with a light array,
 * re-applies the light of every object of state 4 through gGobjArray: objects with flag bits 0x12 set are skipped
 * unless +0x27 bit 1 is set, plain bit-1 objects get bit 1 cleared, and each object's light reference (gameObjectsInfo
 * +0x30, skipped when -1) is re-lit with EGSDisplaySectorLight or, for animated light types 52..54 (gameObjectsInfo
 * +0x2A of the loop index), killed with EGSDisplayKillAnimatedLight. Returns 9. Field names are guesses. Whole
 * function rebuilds byte-exact. */

int32_t ObjectSetSectorLighting(int32_t sector)
{
    typedef struct SfSlDisplay {
        uint8_t pad00[32];
        int32_t lightSector;
    } SfSlDisplay;
    typedef struct SfSlModel {
        uint8_t pad00[16];
        SfSlDisplay *display;
    } SfSlModel;
    typedef struct SfSlSector {
        SfSlModel *model;
        uint8_t pad04[60];
    } SfSlSector;
    typedef struct SfSlObj {
        union {
            uint32_t word;
            struct {
                uint8_t flags0;
                uint8_t pad01;
                int16_t id;
            } s;
        } h;
        uint8_t pad04[34];
        uint8_t state;
        uint8_t flags27;
    } SfSlObj;
    typedef struct SfSlInfo {
        uint8_t pad00[42];
        uint8_t type;
        uint8_t pad2B[5];
        int32_t refId;
        uint8_t pad34[24];
    } SfSlInfo;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern int32_t EGSDisplayGetSectorLightArray(int32_t sector);
    extern void EGSDisplaySectorLight(int32_t sector, int32_t light, int32_t on);
    extern void EGSDisplayKillAnimatedLight(int32_t sector, int32_t light);
    extern SfSlInfo *sfSlInfos __asm__("gameObjectsInfo");
    extern SfSlObj **sfSlGobjs __asm__("gGobjArray");
    SfSlSector *ts;
    int32_t lightSector;
    int32_t i;
    SfSlObj *gobj;
    uint32_t flags;
    int32_t type;
    int16_t ref;

    if (sector < gTerrSectorCount && sector >= 0) {
        ts = &((SfSlSector *)gTerrSector)[sector];
    } else {
        ts = 0;
    }
    lightSector = ts->model->display->lightSector;
    if (EGSDisplayGetSectorLightArray(lightSector)) {
        for (i = 0; i < gLevelGameObjCount; i++) {
            gobj = sfSlGobjs[i];
            if (gobj != 0 && gobj->state == 4) {
                flags = gobj->h.word & 0x12;
                if (flags == 0x12 && !(gobj->flags27 & 2)) {
                    continue;
                }
                if (flags == 2) {
                    gobj->h.s.flags0 &= ~2;
                }
                ref = sfSlInfos[gobj->h.s.id].refId;
                if (ref != -1) {
                    type = sfSlInfos[i].type;
                    if (type != 52 && type != 54 && type != 53) {
                        EGSDisplaySectorLight(lightSector, ref, 0);
                    } else {
                        EGSDisplayKillAnimatedLight(lightSector, ref);
                    }
                }
            }
        }
    }
    return 9;
}

/* SF3 unit: object_blinking_light_update_for_show | ObjectBlinkingLightUpdateForShow */
/* ObjectBlinkingLightUpdateForShow: name from the SF2 prototype SYPHON.MAP. A blinking light whose object is
 * flagged (+0 bit 0x20) or whose model counter (+24 -> +8) ran out is destroyed through DamageDestroyImmediately
 * (credited to player 1) unless it is marked persistent (bit 0x01); otherwise it is switched on again
 * (ObjectSetLightState - callee name is a GUESS by position) and marked shown (bit 0x40). */
#include <stdint.h>

extern uint8_t *gPlayerInfo[];
extern void ObjectSetLightState(uint8_t *obj, int state);
extern void DamageDestroyImmediately(int16_t by, int16_t id);

void ObjectBlinkingLightUpdateForShow(uint8_t *obj)
{
    if ((!(obj[0] & 0x20) && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0) || (obj[0] & 1)) {
        obj[39] &= ~2;
        ObjectSetLightState(obj, 1);
        obj[0] |= 0x40;
    } else {
        DamageDestroyImmediately(*(int16_t *)(gPlayerInfo[0] + 2), *(int16_t *)(obj + 2));
    }
}
/* SF3 unit: object_beacon_update | ObjectBeaconUpdate */
#include "sf2/recovered.h"

void ObjectBeaconUpdate(uint8_t *obj, unsigned char on)
{
    extern int ObjectMatchToRefID2ByCatID(int, int, int *);
    extern void ObjectBlinkingLightUpdateForShow(uint8_t *);
    int id;
    uint8_t *gobj;
    if (!(unsigned char)ObjectMatchToRefID2ByCatID(*(short *)(obj + 2), 4, &id))
        return;
    gobj = (uint8_t *)gGobjArray[id];
    if (on) {
        if (gobj[0] & 0x80)
            goto send;
        goto skip;
    } else {
        if (gobj[0] & 0x80)
            goto skip;
    }
send:
    SysPostMessage(18, 5, *(short *)(gobj + 2), *(short *)(gobj + 2), 0, 0, 0, 0);
skip:
    if ((obj[0] & 0x40) || **(int **)(obj + 8))
        ObjectBlinkingLightUpdateForShow(gobj);
}


/* SF3 unit: helicopter_parts | ObjectHelicopterPartsCheck */
#include "sf3/recovered.h"

uint32_t ObjectHelicopterPartsCheck(uint32_t unused, int32_t part)
{
    (void)unused;
    return part == 46 || part == 25;
}

/* SF3 unit: object_vehicle_parts_check | ObjectVehiclePartsCheck */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_vehicle_parts_check.c; names from the SF2 SYPHON.MAP. */

int ObjectVehiclePartsCheck(unsigned char *object, int event)
{
    int result = 0;
    int type = object[0x26];
    if (type == 14 || type == 4)
        result = 1;
    else if ((unsigned int)(event - 32) < 2 && *(short *)(gameObjectsInfo + *(short *)(object + 2) * 76 + 0x4a) == 0)
        result = 1;
    return result;
}

/* SF3 unit: object_vehicle_anim_display_state | ObjectVehicleAnimDisplayState */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_vehicle_anim_display_state.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectVehicleAnimDisplayState(char *object, int show)
{
    extern int ObjectVehiclePartsCheck();
    extern void ObjectForceAnimDisplayState();
    extern void ObjectHierarchialPartsProcessing(char *, int, void *, void *);
    ObjectHierarchialPartsProcessing(object, show, ObjectVehiclePartsCheck, ObjectForceAnimDisplayState);
    if (show)
        *(*(unsigned char **)(object + 8) + 8) &= ~8;
    else
        *(*(unsigned char **)(object + 8) + 8) |= 8;
}

/* SF3 unit: object_orient_human | ObjectOrientHuman */
/* ObjectOrientHuman: name from the SF2 prototype SYPHON.MAP; argument meanings are guesses. */
#include <stdint.h>
typedef struct { int32_t vx, vy, vz, pad; } SVECTOR_; /* 16-byte rotation record (guess) */
extern void ObjectIDGetOrientation(int id, SVECTOR_ *rot);
extern void MovementGobjTeleport();
extern void movementExecuteResetFunction_ByDirection(void (*fn)(), void *gobj, int a, SVECTOR_ *rot, int b);

void ObjectOrientHuman(void *gobj, int16_t id)
{
    SVECTOR_ rot;
    ObjectIDGetOrientation(id, &rot);
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, gobj, 0, &rot, 0);
}


/* SF3 unit: object_teleport_player | ObjectTeleportPlayer */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80048E70 (908 bytes). ObjectTeleportPlayer: SF2 prototype SYPHON.MAP name (0x80046B84, opcode-shape ratio
 * 0.835, best candidate). Own SF3 reconstruction following the SF1 decomp's ObjectTeleportPlayer (zm2283145 SF1
 * project branch claude/sf1-match-main, src/recovered/counterpart_matches.c, SF1 0x8002CFAC). SF3 differences: takes
 * the gobj, the object id (int), the sector and a zoom flag passed through to TerrainZoom/TerrainZoomAndOrient; in
 * multiplayer the magic sector 666 teleports to the object's initial orientation/position, otherwise it first saves
 * the current point (gSavedPointSector from the player camera, gSavedPointPos from the gobj position, gSavedPointDir
 * from the frame's third column with y negated) and reads the object's current orientation/position; the linked door
 * has category 8; for sectors >= 0 the target height is raised by 32 (gSysInfo level >= 19) or by the gobj pivot
 * height, and sector 666 / negative sectors use the player camera sector. */
typedef struct { int32_t x, y, z, pad; } SfTeleportVector;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTeleportMatrix;
void ObjectTeleportPlayer(uint8_t *gobj, int32_t id, int32_t sector, uint8_t flag)
{
    extern uint8_t **gPlayerCameraF8;
    extern int16_t gSavedPointSector;
    extern SfTeleportVector gSavedPointPos;
    extern SfTeleportVector gSavedPointDir;
    extern int16_t gSysInfo[];
    extern void objIDGetInitOrientation(int16_t id, SfTeleportVector *dir);
    extern void objIDGetInitPosition(int16_t id, SfTeleportVector *pos);
    extern void ObjectIDGetOrientation(int16_t id, SfTeleportVector *dir);
    extern void ObjectIDGetPosition(int16_t id, SfTeleportVector *pos);
    extern uint8_t *ObjectMatchToRefIDByCatID(int16_t ref, int16_t category);
    extern void TerrainZoomAndOrient(uint8_t *gobj, SfTeleportVector *pos, SfTeleportVector *dir, int32_t sector, uint8_t flag);
    extern void TerrainZoom(uint8_t *gobj, SfTeleportVector *pos, int32_t sector, uint8_t flag);
    SfTeleportVector dir;
    SfTeleportVector door_dir;
    SfTeleportVector pos;
    SfTeleportVector door_pos;
    SfTeleportVector local;
    SfTeleportVector player;
    SfTeleportMatrix *frame;
    uint8_t *door;
    SfTeleportVector *cur;
    SfTeleportMatrix *sm;
    uint8_t orient = 1;

    if (gMultiPlayerFlag && sector == 666) {
        objIDGetInitOrientation(id, &dir);
        objIDGetInitPosition(id, &pos);
    } else {
        cur = *(SfTeleportVector **)(gobj + 0xC);
        gSavedPointSector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
        gSavedPointPos = *cur;
        sm = *(SfTeleportMatrix **)(*(uint8_t **)(gobj + 8) + 0xC);
        gSavedPointDir.x = sm->m[0][2];
        gSavedPointDir.y = sm->m[1][2];
        gSavedPointDir.z = sm->m[2][2];
        gSavedPointDir.y = -gSavedPointDir.y;
        ObjectIDGetOrientation(id, &dir);
        ObjectIDGetPosition(id, &pos);
    }
    if (sector < 0) {
        player = **(SfTeleportVector **)(gobj + 0xC);
        pos.y = player.y;
        if (sector < -1) {
            orient = 0;
        } else {
            door = ObjectMatchToRefIDByCatID(id, 8);
            if (door != 0 && id != *(int16_t *)(door + 2)) {
                frame = *(SfTeleportMatrix **)(*(uint8_t **)(door + 8) + 0xC);
                door_dir.x = frame->m[0][2];
                door_dir.y = frame->m[1][2];
                door_dir.z = frame->m[2][2];
                door_dir.y = -door_dir.y;
                door_pos.x = frame->t[0];
                door_pos.y = frame->t[1];
                door_pos.z = frame->t[2];
                door_pos.y = -door_pos.y;
                if (((player.x - door_pos.x) * door_dir.x + (player.z - door_pos.z) * door_dir.z > 0)
                    != ((pos.x - door_pos.x) * door_dir.x + (pos.z - door_pos.z) * door_dir.z > 0)) {
                    EGSFrameTransformPoint((uint32_t *)&pos, 0, *(SfFrame **)(*(uint8_t **)(door + 8) + 0xC), (uint32_t *)&local);
                    local.z = -local.z;
                    EGSFrameTransformPoint((uint32_t *)&local, *(SfFrame **)(*(uint8_t **)(door + 8) + 0xC), 0, (uint32_t *)&pos);
                    dir.x = -dir.x;
                    dir.y = -dir.y;
                    dir.z = -dir.z;
                }
            }
        }
        sector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
    } else {
        if (gSysInfo[0] >= 19)
            pos.y += 32;
        else
            pos.y += MovementGobjGetPivotPointHeightAboveLowestPoint(gobj);
        if (sector == 666)
            sector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
    }
    if (orient)
        TerrainZoomAndOrient(gobj, &pos, &dir, sector, flag);
    else
        TerrainZoom(gobj, &pos, sector, flag);
}

/* SF3 unit: object_do_quip | ObjectDoQuip */
#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_do_quip.c; names from the SF2 SYPHON.MAP. */

void ObjectDoQuip(int id)
{
    extern void SysSoundQueueXA(int, int);
    extern void StringContactMeiXingMsg(void);
    SysSoundQueueXA(*(short *)(gameObjectsInfo + id * 76 + 0x4a), 0);
    StringContactMeiXingMsg();
}

/* SF3 unit: object_update_ambient_object_setting | ObjectUpdateAmbientObjectSetting */
/* ObjectUpdateAmbientObjectSetting: names from the SF2 prototype SYPHON.MAP (0x80046F00); GameObjectInfo field names are guesses. */
#include <stdint.h>

typedef struct {
    uint8_t pad0[36];
    uint8_t flags;
    uint8_t pad1[5];
    uint8_t type;
    uint8_t pad2[31];
    short setting;
    uint8_t pad3[0];
} GameObjectInfo; /* 76-byte record; field names are guesses */

extern GameObjectInfo *gameObjectsInfo;
extern int gLevelGameObjCount;

#define OBJECT_INFO(index) ({ int16_t _i = (index); &gameObjectsInfo[_i]; })

void ObjectUpdateAmbientObjectSetting(int index, int type)
{
    int i;
    int setting = gameObjectsInfo[index].setting;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (type == gameObjectsInfo[i].type) {
            GameObjectInfo *obj = OBJECT_INFO(i);

            if (setting == gameObjectsInfo[i].setting) {
                obj->flags |= 0x20;
            } else {
                obj->flags &= ~0x20;
            }
        }
    }
}





/* SF3 unit: virtual_obj_dispatch | VIRTUALObjDispatch */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800493B4 (792 bytes). VIRTUALObjDispatch: SF2 prototype SYPHON.MAP name. Virtual-object message
 * dispatcher: by message type (16/17/39/40/2) and the target's class byte (0x5B/0x1E/0x17) it marks the target
 * record (+36 bit 0x20), arms a linked object whose tick is current, teleports or re-cameras the player, or calls
 * the virtual-object hooks. Fresh C from the disassembly. Keys: both dispatch levels are if/else chains; the target
 * record is indexed directly (gameObjectsInfo[id * 76 + n]) so retail's idx+base add order is kept; the alias obj
 * (= info) is the record passed to func_80168288 and reproduces retail's register copy of the record pointer.
 * Field names are guesses. Whole function rebuilds byte-exact. */

typedef struct { int32_t vx, vy, vz, pad; } VirtPos;
typedef struct {
    uint16_t type;
    uint16_t pad2;
    int32_t sender;
    int32_t id;
    int32_t data;
} VirtMsg;

extern uint8_t *gPlayerInfo;
extern uint32_t gExeTick;
extern void ObjectIDGetPosition(int16_t id, VirtPos *out);
extern void JoystickSetCamtrollerModeFixedPosition(uint8_t *joy, int32_t mode, VirtPos *pos, int32_t a, int32_t b);
extern void JoystickCameraRequestGetBehind(uint8_t *joy);
extern void ObjectTeleportPlayer(uint8_t *gobj, int32_t id, int32_t a, int32_t b);
extern uint8_t func_8002E24C(int32_t a);
extern void func_80168288(uint8_t *info);

void VIRTUALObjDispatch(VirtMsg *msg)
{
    int16_t sid = msg->id;
    uint8_t *info = gameObjectsInfo + sid * 76;
    uint8_t *obj = info;
    int32_t id = msg->id;
    int32_t cls = gameObjectsInfo[msg->id * 76 + 42];

    if (msg->type == 16) {
        if (cls == 0x5B) {
            if (!(info[36] & 0x20)) {
                int32_t link = *(int32_t *)&gameObjectsInfo[msg->id * 76 + 48];
                uint8_t *g;

                info[36] |= 0x20;
                g = (uint8_t *)gGobjArray[link];
                if (g != 0 && g[38] == 12) {
                    int32_t ok = *(uint32_t *)(g + 4) >= gExeTick;

                    if (ok) {
                        info[36] &= 0xDF;
                        ObjectTeleportPlayer((uint8_t *)gGobjArray[msg->sender], id, -1, 0);
                    }
                }
            }
        } else if (cls == 0x1E) {
            int32_t link = *(int32_t *)&gameObjectsInfo[msg->id * 76 + 48];
            uint8_t *joy = (uint8_t *)gGobjArray[msg->data];
            VirtPos pos;

            ObjectIDGetPosition(sid, &pos);
            JoystickSetCamtrollerModeFixedPosition(joy, 1, &pos, 0, 1);
            if (link != -1) {
                if (gameObjectsInfo[link * 76 + 42] == 0x5B) {
                    int32_t next = *(int32_t *)&gameObjectsInfo[link * 76 + 48];
                    uint8_t ok = 1;

                    if (next != -1) {
                        uint8_t *g = (uint8_t *)gGobjArray[next];

                        if (g[38] == 12)
                            ok = *(uint32_t *)(g + 4) >= gExeTick;
                    }
                    if (ok)
                        ObjectTeleportPlayer(joy, link, -1, 0);
                }
            }
        } else if (cls == 0x17) {
            if (!(info[36] & 0x20) && func_8002E24C(0))
                info[36] |= 0x20;
        }
    } else if (msg->type == 17) {
        if (cls == 0x1E) {
            uint8_t *player = gPlayerInfo;
            VirtPos pos;

            ObjectIDGetPosition(sid, &pos);
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(player + 32) + 248) + 308) == 6)
                JoystickCameraRequestGetBehind(player);
            JoystickSetCamtrollerModeFixedPosition(player, 0, &pos, 0, 1);
        }
    } else if (msg->type == 39) {
        *(int32_t *)msg->data = info[36];
    } else if (msg->type == 40) {
        info[36] = *(int32_t *)msg->data;
    } else if (msg->type == 2) {
        func_80168288(obj);
    }
}
/* SF3 unit: gobj_get_info_field2 | GobjGetInfoField2 */
#include "sf3/recovered.h"

/* SF3-only routine between CollisionGobjGetFaceBelow and CollisionAnimFaceGetTextureClass (no SF2 prototype counterpart). Name is a GUESS: returns the int16 at +2 of the record at gobj->info(+0x0C)->+0x160. Compiled with gcc-2.7.2-psx. */

int32_t GobjGetInfoField2(uint8_t *gobj)
{
    return *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x0c) + 0x160) + 2);
}
/* SF3 unit: gobj_clamp_by_info_field2 | GobjClampByInfoField2 */
#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: unless the gobj class flag 0x1000000 is set, clamps value to GobjGetInfoField2(gobj) + offset when that is positive. Compiled with gcc-2.7.2-psx. */

int32_t GobjGetInfoField2(uint8_t *gobj);

int32_t GobjClampByInfoField2(uint8_t *gobj, int32_t value, int32_t offset)
{
    int32_t limit;
    if (!(*(uint32_t *)(*(uint8_t **)(gobj + 8) + 0x14) & 0x1000000)) {
        limit = GobjGetInfoField2(gobj);
        if (limit > 0) {
            limit += offset;
            if (limit > 0 && limit < value)
                value = limit;
        }
    }
    return value;
}
/* SF3 unit: sector_post_object_messages | iSectorPostObjectMessages */
#include "sf3/recovered.h"

/* iSectorPostObjectMessages: GUESSED name (SF3-only routine between TerrainGetCollisionSector and TerrainUpdateActivation, no SYPHON.MAP counterpart). */

/* GUESSED name: SF3-only routine between TerrainGetCollisionSector and TerrainUpdateActivation (no SYPHON.MAP
 * counterpart). Walks the sector's object list (+0x8C, next link at +8) and posts message 9/2 for every linked game
 * object (flag 0x2000, index in the low 10 bits) whose gobj has flag 0x40 at +0x24. */
typedef struct SfSectorObjNode {
    int16_t *object_00;
    uint32_t data_04;
    struct SfSectorObjNode *next_08;
} SfSectorObjNode;

void iSectorPostObjectMessages(uint8_t *sector)
{
    SfSectorObjNode *node;

    for (node = *(SfSectorObjNode **)(sector + 140); node != 0; node = node->next_08) {
        int32_t flags = node->object_00[10];

        if (flags & 0x2000) {
            uint8_t *gobj = (uint8_t *)gGobjArray[flags & 0x3FF];

            if (gobj[36] & 0x40) {
                SysPostMessage(9, 2, 0xFFFE, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
            }
        }
    }
}
/* SF3 unit: object_id_get_fuzzy_xz_distance | ObjectIDGetFuzzyXZDistance */
#include "sf3/recovered.h"

/* SF3-only routine beside the script commands (no SF2 prototype counterpart). Name is a GUESS: fuzzy XZ distance between two object ids via ObjectIDGetPosition and EGSGeometry_GetFuzzyXZDistancePoint2Point. Compiled with gcc-2.7.2-psx. */

int32_t ObjectIDGetFuzzyXZDistance(int32_t id1, int32_t id2)
{
    extern void ObjectIDGetPosition(int16_t id, int32_t *position);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *a, int32_t *b, int32_t *distance);
    int32_t p1[4];
    int32_t p2[4];
    int32_t distance;
    ObjectIDGetPosition(id1, p1);
    ObjectIDGetPosition(id2, p2);
    EGSGeometry_GetFuzzyXZDistancePoint2Point(p1, p2, &distance);
    return distance;
}
/* SF3 unit: gobj_get_bit30_state | GobjGetBit30State */
#include "sf3/recovered.h"

/* SF3-only routine (no SF2 prototype counterpart). Name is a GUESS: returns 5 when bit 30 of the gobj's tagged state bit array (+0x10) is set, else 4. Bit test written as the BIT_ARRAY_TEST statement-expression macro. Compiled with gcc-2.7.2-psx. */

int32_t GobjGetBit30State(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    int32_t state;
    state = 4;
    if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 0x10), 30))
        state = 5;
    return state;
}

