#include "sf3/recovered.h"

typedef struct SfAsTerr {
    uint8_t *sector;
    uint32_t parts[14];
    uint8_t mode_3c;
    uint8_t pad_3d[3];
} SfAsTerr;

typedef struct SfTuFrame {
    uint8_t pad[20];
    int32_t x, y, z;
} SfTuFrame;

typedef struct SfTuVec {
    int32_t x, y, z, w;
} SfTuVec;

/* TerrainUpdateActivation (SF3 0x800A5228, 2548 bytes): per-frame sector streaming and object activation.
 * Ported from SF2 TerrainUpdateActivation (src/recovered/terrain_update_activation.c) with SF2's register bindings and
 * asm statements removed and the SF3 additions written as C: a pending VRAM page flag (D_80121F30 -> StreamVramPage(29, 0)),
 * a level-5 camera-position cache at 0x8013A0BC whose hit reuses the current camera sector, the early
 * iSectorPostObjectMessages call when no sector is found, and that call in place of SF2's camera-node message loop.
 * KEYS (natural): frame position read through a struct view (the gTUTime store then schedules above the camera stores),
 * 'on' variable for the constant-1 stores and 'changed' tested between force and the sector compare (retail reloads both
 * as constants), the -1 sector store through gCameraArray+416.
 * FORCED (owner rule 2026-12-13, last resort): 3 constructs, see the comments at each; best natural form 16 aligned diff
 * lines (map-loop id register, SH-loop &gPlayerInfo hoisting, one dead reload of multi).
 */
void TerrainUpdateActivation(uint8_t force)
{
    typedef struct {
        int16_t id;
        uint8_t hold, pad;
    } Request;
    typedef struct {
        int count;
        uint8_t **entries;
    } List;
    extern uint8_t gCameraArray[];
    extern uint8_t *cameraView[];
    extern int16_t cameraSector[];
    extern uint8_t *gPlayerInfo[], *gOtherPlayerInfo[], *primaryPlayer[];
    extern uint8_t multiplayer[] __asm__("gMultiPlayerFlag");
    extern uint8_t **objects[] __asm__("gGobjArray");
    extern uint8_t *gLevData[];
    extern int32_t targetDistanceLimit[], levelObjCount[] __asm__("gLevelGameObjCount");
    extern int16_t sf3_level_index[];
    extern SfTuVec sfTuCameraCache[];
    extern List *objActivationList[];
    extern int gSHCount, gTUTime;
    extern uint8_t gForceStream, gStreamEnabled, D_80121F30;
    extern SfAsTerr *gTerrSector;
    extern Request gSHArray[];
    extern void StreamVramPage(int32_t, int32_t);
    extern int EGSDisplayGetFuzzyFoggedOutDistance(void);
    extern void ActivateSector(int32_t, uint8_t, uint8_t);
    extern int16_t TerrainGetCollisionSector(uint8_t *);
    extern void iSectorPostObjectMessages(uint8_t *);
    extern void FindBadCacheEntries(void);
    extern int FindSectorInNewMap(int16_t, uint8_t *, uint8_t);
    extern void DeactivateSector(int);
    extern int NPCActivationOK(int);
    extern int EGSDisplayAddAnim(char *, SfAddress *);
    extern int EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
    extern void ObjectTurnOnString(int16_t *);
    extern void ObjectTurnOffString(int16_t *);
    extern void SHReq(int, int);
    extern void StreamSynchronous(void);
#define PTR(p, n) (*(uint8_t **)((p) + (n)))
#define H(p, n) (*(int16_t *)((p) + (n)))
#define W(p, n) (*(int32_t *)((p) + (n)))
#define POSITION(v, model)                                                                                 \
    {                                                                                                      \
        uint8_t *frame = PTR(model, 12);                                                                   \
        v.x = W(frame, 20);                                                                                \
        v.y = W(frame, 24);                                                                                \
        v.z = W(frame, 28);                                                                                \
        v.y = -v.y;                                                                                        \
    }
#define RANGE(obj) ((obj)[37] ? (obj)[37] << 5 : *targetDistanceLimit)
    SfTuVec camera, pos;
    uint8_t *view = *cameraView;
    int16_t old = *cameraSector;
    uint8_t same = 0, done = 0, multi = *multiplayer;
    uint8_t changed = 0, on = 1;
    int16_t current;
    uint8_t *map;
    int i, tick;

    if (D_80121F30) {
        D_80121F30 = 0;
        StreamVramPage(29, 0);
    }
    *targetDistanceLimit = EGSDisplayGetFuzzyFoggedOutDistance();
    if (force)
        gForceStream = on;
    {
        SfTuFrame *frame = *(SfTuFrame **)(view + 12);
        camera.x = frame->x;
        camera.y = frame->y;
        ++gTUTime;
        camera.z = frame->z;
        camera.y = -camera.y;
    }
    if (*sf3_level_index == 5) {
        if (camera.x == sfTuCameraCache->x && camera.y == sfTuCameraCache->y && camera.z == sfTuCameraCache->z)
            same = 1;
        *sfTuCameraCache = camera;
    }
    if (gForceStream) {
        current = *cameraSector;
        ActivateSector(current, gForceStream, 0);
        H(gCameraArray, 416) = -1;
    } else if (same)
        current = *cameraSector;
    else
        current = TerrainGetCollisionSector(gCameraArray);
    if (gStreamEnabled) {
        uint8_t mode;
        if (current < 0) {
            iSectorPostObjectMessages(gCameraArray);
            return;
        }
        mode = 0;
        if (force || changed || current != old) {
            uint8_t *prior = *gLevData + 144 + old * 16;
            uint8_t *next = *gLevData + 144 + current * 16;
            if (old >= 0) {
                int16_t id;
                int i, j;
                if (*cameraSector >= 0)
                    FindBadCacheEntries();
                i = 0;
                do {
                    id = *prior;
                    if (id == 255 || i == 14)
                        id = old;
                    if (id != 254 && !(uint8_t)FindSectorInNewMap(id, next, 0) && id != current) {
                        List *list = &(*objActivationList)[id];
                        DeactivateSector(id);
                        for (j = 0; j < list->count; ++j) {
                            uint8_t *obj = PTR(list->entries[j], 52);
                            int index = H(obj, 2);
                            if (index != H(*gPlayerInfo, 2) &&
                                (!*multiplayer || index != H(*gOtherPlayerInfo, 2)) && PTR(PTR(obj, 8), 0))
                                SHReq(index, 0);
                        }
                    }
                    ++prior;
                    ++i;
                } while (id != old);
            }
            {
                int i;
                ActivateSector(current, gForceStream, 0);
                for (i = 0; i < 14; ++i, ++next) {
                    int16_t id = *next;
                    if (id == 255)
                        break;
                    if (id == 254)
                        mode = 1;
                    else if (!PTR(gTerrSector[id].sector, 0))
                        ActivateSector(id, gForceStream, mode);
                }
            }
        }
    }
    map = *gLevData + 144 + current * 16;
    tick = gTUTime;
    {
        int i, j;
        for (i = 0;; ++map, ++i) {
            int16_t id = *map;
            List *list;
            if (id == 254 || id == 255 || i == 14) {
                done = on;
                id = current;
            }
            list = &(*objActivationList)[id];
            /* FORCED (1/3, empty asm barrier): keeps the list address ahead of the gStreamEnabled load so the sector id
             * stays in a0 as in retail. */
            __asm__("" : "=r"(list) : "0"(list) : "memory");
            if (!gStreamEnabled)
                done = on;
            else if (PTR(gTerrSector[id].sector, 0)) {
                uint8_t *sector = gTerrSector[id].sector;
                for (j = 0; j < list->count; ++j) {
                    uint8_t *obj = PTR(list->entries[j], 52);
                    uint8_t *model;
                    int distance, limit;
                    if (!obj || (!(obj[39] & 4) && obj[38] != 2 && (j & 1) == (tick & 1)))
                        continue;
                    model = PTR(obj, 8);
                    if (!model)
                        continue;
                    POSITION(pos, model);
                    distance = GameSysFuzzyDistPt2Pt(&camera.x, &pos.x);
                    limit = RANGE(obj);
                    if (!PTR(model, 4))
                        PTR(model, 4) = sector;
                    if (multi)
                        SHReq(H(obj, 2), !(obj[39] & 2));
                    else if (model && !(obj[39] & 2) && (distance <= limit || (obj[39] & 1)))
                        SHReq(H(obj, 2), 1);
                    else if (obj != *gPlayerInfo && obj != *gOtherPlayerInfo && model && PTR(model, 0))
                        SHReq(H(obj, 2), 0);
                }
            }
            if (done)
                break;
        }
    }
    iSectorPostObjectMessages(gCameraArray);
    if (multi || !force) {
        for (i = 0; i < gSHCount; ++i) {
            Request *req = &gSHArray[i];
            int id = req->id;
            uint8_t *obj = (*objects)[id];
            uint8_t *model = PTR(obj, 8);
            if (id == H(*gPlayerInfo, 2) || (*multiplayer && id == H(*gOtherPlayerInfo, 2)) || id < 0 ||
                id >= *levelObjCount)
                continue;
            if (req->hold) {
                uint8_t ok;
                if (PTR(model, 0))
                    continue;
                ok = 0;
                if (obj[38] == 2)
                    ok = NPCActivationOK(H(obj, 2));
                /* FORCED (2/3, duplicate alias): primaryPlayer is gPlayerInfo's address under a second name, so loop.c does not
                 * hoist &gPlayerInfo into s5 (retail loads it absolutely at both compares). */
                if (obj == *primaryPlayer || obj == *gOtherPlayerInfo || (obj[38] == 2 && !ok))
                    continue;
                if (obj[36] & 2) {
                    SysPostMessage(5, 1, 0xfffe, req->id, 0, 0, 0, 0);
                    if ((obj[39] & 64) && obj[38] != 2)
                        ObjectTurnOnString((int16_t *)obj);
                }
                EGSDisplayAddAnim((char *)gCameraArray, (SfAddress *)model);
            } else if (PTR(model, 0)) {
                uint8_t remove = 1;
                if (!multi && !(obj[39] & 2) && (obj[1] & 128) && (obj[38] == 7 || obj[38] == 17)) {
                    int distance;
                    POSITION(pos, model);
                    distance = GameSysFuzzyDistPt2Pt(&camera.x, &pos.x);
                    remove = RANGE(obj) < distance;
                }
                if (remove) {
                    if (obj[36] & 4) {
                        SysPostMessage(4, 4, 0xfffe, req->id, 0, 0, 0, 0);
                        if ((obj[39] & 64) && obj[38] != 2)
                            ObjectTurnOffString((int16_t *)obj);
                    }
                    EGSDisplayDeleteAnim(gCameraArray, model);
                    if (obj[39] & 8)
                        obj[39] = (obj[39] & ~8) | 2;
                }
            }
        }
        gSHCount = 0;
    }
    /* FORCED (3/3, empty asm keep-live): retail reloads the spilled multiplayer snapshot once more after the request loop. */
    __asm__("" : : "r"(multi) : "memory");
    if (gForceStream) {
        StreamSynchronous();
        gForceStream = 0;
    }
#undef PTR
#undef W
#undef H
#undef POSITION
#undef RANGE
}
