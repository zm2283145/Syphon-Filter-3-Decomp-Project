/* SF3 unit: vram_swap | VramSwap */
#include "sf3/recovered.h"

/* VramSwap: name from the SF2 prototype SYPHON.MAP (neighbour after iAnimateFrameSaveOffLocalMatrix, same 276-byte size and references as SF2 0x8009CA30; gTexturePageMap/gTextureCache from the same MAP, mVramSwapRect guessed); updates the texture page map and reloads a swapped VRAM page with LoadImage. */

/* gTexturePageMap / gTextureCache are SF2 prototype SYPHON.MAP names; mVramSwapRect (the 8-byte
   rectangle right after vramLoaded in SF2) is a GUESSED name. */
extern SfRectangleView mVramSwapRect;
extern uint8_t gTexturePageMap[2][32];
extern SfAddress gTextureCache;
extern int32_t LoadImage(SfRectangleView *rect, SfAddress data);

void VramSwap(uint8_t *texture)
{
    SfRectangleView rect = mVramSwapRect;
    int32_t page = *(int32_t *)(texture + 0x18);
    int32_t x = page & 0x1F;
    int32_t y = page >> 5;
    int32_t other;

    if ((x & 0xF) < 6)
        other = x + 6;
    else
        other = x - 6;
    if ((x & 0xF) < 12) {
        gTexturePageMap[y][x] = 1;
        gTexturePageMap[y == 0][x] = 0;
        gTexturePageMap[0][other] = 0;
        gTexturePageMap[1][other] = 0;
    }
    if ((x & 0xF) < 6)
        x += 6;
    if (x >= 28)
        rect.height -= 32;
    rect.x = (x & 0xF) << 6;
    if (x >= 16)
        rect.y = 256;
    else
        rect.y = 0;
    LoadImage(&rect, gTextureCache);
}
/* SF3 unit: fuzzy_distance | GameSysFuzzyDistPt2Pt */
#include "sf3/recovered.h"

int32_t GameSysFuzzyDistPt2Pt(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}

/* SF3 unit: terrain_find_bad_cache_entries | FindBadCacheEntries */
#include "sf3/recovered.h"

/* FindBadCacheEntries: SYPHON.MAP name by position (after GameSysFuzzyDistPt2Pt) with the same SF2 references (gLevData, gNumTerrainDataBlocks, gTerrainCache, FindSectorInNewMap, DeactivateSector); deactivates cached sectors that are idle and not visible from the camera gobj's current sector. */

typedef struct SfTerrainCacheBlock {
    uint8_t pad_00[12];
    int32_t id_0c;
    int32_t pending_10;
} SfTerrainCacheBlock;

typedef struct SfLevSectors {
    uint8_t pad_00[144];
    struct { uint8_t data[16]; } sectors_90[1];
} SfLevSectors;

extern int32_t gNumTerrainDataBlocks;
extern SfTerrainCacheBlock *gTerrainCache;
extern uint8_t *gLevData[];
extern uint8_t **gPlayerCameraGobj[] __asm__("gPlayerInfo+0xF8");
extern uint8_t FindSectorInNewMap(int16_t sector, uint8_t *map, int32_t flag);
extern void DeactivateSector(int32_t sector);

void FindBadCacheEntries(void)
{
    int32_t current = *(int16_t *)(*gPlayerCameraGobj[0] + 416);
    uint8_t *map = (uint8_t *)255;
    int32_t i;

    if (current != -1) {
        map = (uint8_t *)&((SfLevSectors *)gLevData[0])->sectors_90[current];
    }
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        SfTerrainCacheBlock *blk = &gTerrainCache[i];
        int32_t pending = blk->pending_10;
        int32_t id = blk->id_0c;

        if (pending <= 0 && id != *(int16_t *)(*gPlayerCameraGobj[0] + 416)) {
            if (!FindSectorInNewMap(id, map, 1)) {
                DeactivateSector(id);
            }
        }
    }
}
/* SF3 unit: terrain_sector_is_cached | TerrainSectorIsCached */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/terrain_sector_cached.c, SF2 retail 0x800A1DC8); names from the SF2 SYPHON.MAP. */

int32_t TerrainSectorIsCached(int32_t sector)
{
    typedef struct { int32_t a; int32_t data; int32_t b; int32_t c; int32_t state; } SfTerrainCache;
    extern uint8_t *gTerrSector;
    extern SfTerrainCache *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    int32_t i;
    sector = ((int32_t *)gTerrSector)[sector * 16];
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].data == sector && (gTerrainCache[i].state == 0 || gTerrainCache[i].state >= 2))
            return 1;
    }
    return 0;
}

/* SF3 unit: allocate_from_terrain_cache | AllocateFromTerrainCache */
#include "sf3/recovered.h"

/* AllocateFromTerrainCache (SYPHON.MAP name by position, SF2 prototype 0x8009CCB4 with the same references; one inline-asm break 255 where the prototype called EGSDebugAssert, listed in INLINE-ASM-FUNCTIONS.txt) */

/* AllocateFromTerrainCache (SYPHON.MAP name by position: SF2 prototype 0x8009CCB4 between FindBadCacheEntries and
 * StreamVramPage, same references). Allocates the terrain cache blocks a sector needs (sector byte +8 divided by
 * gSectorsPerBlock): returns 0 when the owner already holds a block still in use, -1 when it re-activated its own
 * inactive blocks; otherwise frees the oldest inactive blocks (posting a VRAM release message 0x26 for each block
 * with a VRAM slot) until enough are free, then claims free blocks for the owner, storing them through out, and
 * returns how many it claimed. Where the prototype called EGSDebugAssert, SF3 retail has a lone
 * 'break 0,255' instruction (no C equivalent), written as inline asm. Field names are authored. */

#ifdef SF_PS1_MATCHING
#define TERRAIN_CACHE_ASSERT_BREAK() __asm__ volatile("break 255")
#else
#define TERRAIN_CACHE_ASSERT_BREAK() ((void)0)
#endif

typedef struct SfTerrainCacheBlock {
    int32_t opaque_00;
    int32_t owner_04;
    uint8_t *sector_08;
    int32_t vram_0c;
    int32_t time_10;
} SfTerrainCacheBlock;

extern int32_t gSectorsPerBlock;
extern int32_t gNumTerrainDataBlocks;
extern SfTerrainCacheBlock *gTerrainCache;
extern int32_t gTerrainCacheInactiveBlocks;
extern int32_t gTerrainCacheFreeBlocks;
extern void FindBadCacheEntries(void);

int32_t AllocateFromTerrainCache(int32_t owner, uint8_t *sector, SfTerrainCacheBlock **out)
{
    SfTerrainCacheBlock *b;
    int32_t i;
    int32_t count;
    int32_t needed;
    int32_t left;
    int32_t oldest;
    uint8_t found;

    found = 0;
    needed = sector[8] / gSectorsPerBlock;
    count = 0;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].owner_04 == owner) {
            if (gTerrainCache[i].time_10 <= 0) return 0;
            if (gTerrainCache[i].time_10 >= 2) {
                found = 1;
                gTerrainCache[i].time_10 = 0;
                gTerrainCacheInactiveBlocks--;
            }
        }
    }
    if (found) return -1;
    if (gTerrainCacheInactiveBlocks < needed) {
        FindBadCacheEntries();
        if (gTerrainCacheInactiveBlocks < needed) TERRAIN_CACHE_ASSERT_BREAK();
    }
    while (gTerrainCacheFreeBlocks < needed) {
        oldest = 0x7FFFFFFF;
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            if (gTerrainCache[i].time_10 >= 2 && gTerrainCache[i].time_10 < oldest) oldest = gTerrainCache[i].time_10;
        }
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            b = &gTerrainCache[i];
            if (b->time_10 == oldest) {
                b->time_10 = 1;
                b->owner_04 = 0;
                if (b->vram_0c >= 0) SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (b->vram_0c & 0xFFFF) | 0x260000, 0, 0, 0);
                b->vram_0c = -1;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    left = needed;
    for (i = 0; left > 0; i++) {
        if (i >= gNumTerrainDataBlocks) return count;
        if (gTerrainCache[i].time_10 == 1) {
            left--;
            gTerrainCache[i].owner_04 = owner;
            gTerrainCache[i].sector_08 = sector;
            gTerrainCache[i].vram_0c = sector[9];
            gTerrainCache[i].time_10 = -1;
            out[count++] = &gTerrainCache[i];
            gTerrainCacheFreeBlocks--;
            gTerrainCacheInactiveBlocks--;
        }
    }
    return count;
}
/* SF3 unit: terrain_stream_vram_page | StreamVramPage */
#include "sf3/recovered.h"

/* StreamVramPage: SYPHON.MAP name by position (before SectorActivated) and identical SF2 references (gVRAMMap, CdPosToInt, VramSwap, gTextureCache, StreamRequest, SysLoadTextureCacheOverlay); SF3 adds the 12-sector case for page 29 of the first half. */

typedef struct SfVramPageEntry {
    uint32_t data_00;
    uint8_t loc_04[4];
    uint32_t data_08;
    uint32_t data_0c;
} SfVramPageEntry;

extern SfVramPageEntry gVRAMMap[][33];
extern SfAddress gTextureCache;
extern void VramSwap(SfStreamRequestView *request);

void StreamVramPage(int32_t page, int32_t half)
{
    int32_t sectors = 16;

    if (page == 29 && half == 0) {
        sectors = 12;
    }
    StreamRequest(gTextureCache, CdPosToInt(gVRAMMap[half][page].loc_04), sectors, 0, VramSwap, page + half * 32);
    SysLoadTextureCacheOverlay(0, 0);
}
/* SF3 unit: sector_activated | SectorActivated */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/terrain_zoom.c, SF2 retail 0x800A21B4); names from the SF2 SYPHON.MAP. */

void SectorActivated(int32_t index)
{
    extern uint8_t *gTerrSector;
    extern uint8_t gTexturePageMap[][32];
    extern void StreamVramPage(int32_t, uint32_t);
    extern void GSAddAnim(uint8_t *);
    extern void HotboxInit(uint8_t *);
    uint8_t *sector = gTerrSector + (index << 6);
    uint8_t *terr = *(uint8_t **)(sector + 0);
    uint8_t *data = *(uint8_t **)(sector + 4);
    uint32_t pages = *(uint32_t *)(data + 0x88);
    uint32_t clut;
    uint8_t *map;
    int32_t i;
    *(uint8_t **)(*(uint8_t **)(terr + 0x10) + 0x20) = data;
    if (!(*(uint32_t *)(*(uint8_t **)(terr + 0x10) + 0x28) & 0x08000000))
        *(int16_t *)(data + 2) = index;
    clut = data[0] >> 4;
    for (i = 0; i < 32; i++, pages >>= 1) {
        if ((pages & 1) && gTexturePageMap[clut][i] == 0)
            StreamVramPage(i, clut);
    }
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (index & 0xFFFF) | 0x250000, 0, 0, 0);
    if (sector[0x3C] == 0)
        GSAddAnim(terr);
    HotboxInit(terr);
}

/* SF3 unit: terrain_cache_pending | ClearTerrainCachePending FlushedStreamCallback TerrainPartCallback */
#include "sf3/recovered.h"

/* Names from the SF2 prototype SYPHON.MAP by position (SectorActivated .. FindSectorInNewMap): ClearTerrainCachePending (SF3 drops SF2's EGSDebugAssert), TerrainPartCallback, FlushedStreamCallback; globals gNumTerrainDataBlocks/gTerrainCache/gTerrainCacheFreeBlocks by the same SF2 references. */

typedef struct SfTerrainCacheBlock {
    uint8_t pad_00[12];
    int32_t id_0c;
    int32_t pending_10;
} SfTerrainCacheBlock;

extern int32_t gNumTerrainDataBlocks;
extern SfTerrainCacheBlock *gTerrainCache;
extern int32_t gTerrainCacheFreeBlocks;

void ClearTerrainCachePending(int32_t id)
{
    int32_t i;

    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].id_0c == id) {
            if (gTerrainCache[i].pending_10 == 1) {
                gTerrainCacheFreeBlocks--;
            }
            gTerrainCache[i].pending_10 = 0;
        }
    }
}

void TerrainPartCallback(SfStreamRequestView *request)
{
    request->context = 0;
}

void FlushedStreamCallback(SfStreamRequestView *request)
{
    request->context = 0;
}
/* SF3 unit: terrain_stream_callback | TerrainStreamCallback */
#include "sf3/recovered.h"

/* TerrainStreamCallback: SYPHON.MAP name by position (after FlushedStreamCallback) with the same SF2 references; SF3 drops SF2's EGSDebugAssert. Divisions use --expand-div (divu with the divide-by-zero break). */

/* TerrainStreamCallback: SYPHON.MAP name by position (after FlushedStreamCallback) with the same SF2 references
 * (gTerrSector, gSectorsPerBlock, SectorActivated, EGSDisplayGetSectorBox, InitBxv, gGobjArray,
 * ObjectSetSectorLighting, ClearTerrainCachePending); SF3 drops SF2's EGSDebugAssert. Relocates the streamed
 * sector's 33 block offsets through its 4 cache-block addresses. */
typedef struct SfTerrSectorEntry {
    uint8_t *model_00;
    uint32_t *blocks_04[4];
    uint8_t pad_14[44];
} SfTerrSectorEntry;

extern SfTerrSectorEntry *gTerrSector;
extern int32_t gSectorsPerBlock;
extern void SectorActivated(int32_t sector);
extern void EGSDisplayGetSectorBox(uint32_t *data, uint32_t box);
extern void InitBxv(uint32_t box);
extern void ObjectSetSectorLighting(int32_t sector);
extern void ClearTerrainCachePending(int32_t id);

void TerrainStreamCallback(SfStreamRequestView *request)
{
    int32_t sector = request->context;
    SfTerrSectorEntry *entry = &gTerrSector[sector];
    uint32_t *data = entry->blocks_04[0];
    uint8_t *model = entry->model_00;
    uint32_t block;
    int32_t i;

    for (i = 0; i < 4; i++) {
        data[35 + i] = (uint32_t)entry->blocks_04[i];
    }
    block = gSectorsPerBlock << 11;
    for (i = 0; i < 33; i++) {
        uint32_t offset = data[1 + i];
        uint32_t index = offset / block;
        uint32_t rest = offset % block;

        if (offset != (uint32_t)-1 && offset != 0) {
            data[1 + i] = data[35 + index] + rest;
        }
    }
    SectorActivated(sector);
    EGSDisplayGetSectorBox(data, *(uint32_t *)(model + 16));
    InitBxv(*(uint32_t *)(model + 16));
    if (gGobjArray) {
        ObjectSetSectorLighting(sector);
    }
    ClearTerrainCachePending(sector);
}
/* SF3 unit: terrain_gabe_sector | GabeSector */
#include "sf3/recovered.h"

/* GabeSector: SYPHON.MAP name by position (between TerrainStreamCallback and FindSectorInNewMap) with the same SF2 references (gPlayerInfo+0xF8 camera gobj slot, SysPostMessage); a sized gPlayerInfo view keeps retail's per-access lui. */

/* GabeSector: SYPHON.MAP name by position (between TerrainStreamCallback and FindSectorInNewMap); posts the
 * sector-exit message (0x14xxxx) for the camera gobj's old sector and the sector-enter message (0x13xxxx) for the new one. */

void GabeSector(int32_t sector)
{
    extern struct { uint8_t pad_00[0xF8]; uint8_t **camera_f8; } gPlayerInfo;
#define GABE_CAMERA_SECTOR (*(int16_t *)(*gPlayerInfo.camera_f8 + 0x1A0))

    if (GABE_CAMERA_SECTOR >= 0) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (GABE_CAMERA_SECTOR & 0xFFFF) | 0x140000, 0, 0, 0);
    }
    GABE_CAMERA_SECTOR = sector;
    if (GABE_CAMERA_SECTOR >= 0) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (GABE_CAMERA_SECTOR & 0xFFFF) | 0x130000, 0, 0, 0);
    }
#undef GABE_CAMERA_SECTOR
}
/* SF3 unit: find_sector_in_new_map | FindSectorInNewMap */
#include "sf3/recovered.h"

/* FindSectorInNewMap: SYPHON.MAP name (ported from SF2/SF1). */

int32_t FindSectorInNewMap(int16_t sector, uint8_t * map, uint8_t flag)
{
    int32_t i = 0;
    for (;;) {
        int16_t v = *map;
        if (v == 0xFF || i == 14 || (flag == 0 && v == 0xFE))
            return 0;
        if (v == sector)
            return 1;
        map++;
        i++;
    }
}

/* SF3 unit: terrain_get_collision_sector | TerrainGetCollisionSector */
#include "sf3/recovered.h"

/* TerrainGetCollisionSector (SYPHON.MAP; gp refs gTerrSectorCount, gTerrSector). Picks the terrain sector a game
 * object collides with from its per-sector hit counts (+0x13D): the best and second-best sectors; when the second
 * has at least two hits and the object's position (root frame translation, Y negated) is outside the best
 * sector's XZ box, the previous sector (+0x1A0) or the second one is kept instead. Stores the sector index and
 * its data pointer (+0x1A4). Matched in SF2 first from the SF3 draft; the box pointers are computed before x/z are copied. */

int16_t TerrainGetCollisionSector(uint8_t *gobj)
{
    typedef struct SfTerrPoint { int32_t x, y, z; } SfTerrPoint;
    typedef struct SfTerrSectorRec {
        int32_t *data_00;
        uint8_t pad_04[0x3C];
    } SfTerrSectorRec;
    extern int32_t gTerrSectorCount;
    extern SfTerrSectorRec *gTerrSector;
    SfTerrPoint point;
    uint8_t *frame;
    uint8_t *counts;
    int32_t *box1;
    int32_t *box2;
    int16_t prev;
    int32_t i, c;
    int32_t best_count, second_count, best, second;
    int32_t x, z;
    uint8_t in1, in2;

    frame = *(uint8_t **)(*(uint8_t **)(gobj + 0x9C) + 0xC);
    prev = *(int16_t *)(gobj + 0x1A0);
    point.x = *(int32_t *)(frame + 0x14);
    point.y = *(int32_t *)(frame + 0x18);
    point.z = *(int32_t *)(frame + 0x1C);
    point.y = -point.y;
    best = -1;
    best_count = 0;
    second = -1;
    second_count = 0;
    counts = gobj + 0x13D;
    for (i = 0; i < gTerrSectorCount; i++) {
        c = counts[i];
        if (best_count < c) {
            second_count = best_count;
            second = best;
            best_count = c;
            best = i;
        } else if (second_count < c && second != best) {
            second_count = c;
            second = i;
        }
    }
    if (second_count >= 2 && second >= 0) {
        box1 = (int32_t *)gTerrSector[best].data_00[4];
        box2 = (int32_t *)gTerrSector[second].data_00[4];
        x = point.x;
        z = point.z;
        in1 = x >= box1[0] && x < box1[4] && z >= box1[2] && z < box1[6];
        in2 = x >= box2[0] && x < box2[4] && z >= box2[2] && z < box2[6];
        if (!in1) {
            if (counts[prev])
                best = prev;
            else if (in2 || second == prev)
                best = second;
        }
    }
    *(int16_t *)(gobj + 0x1A0) = best;
    if (best >= 0)
        *(int32_t **)(gobj + 0x1A4) = gTerrSector[best].data_00;
    else
        *(int32_t **)(gobj + 0x1A4) = 0;
    return best;
}


/* SF3 unit: terrain_update_activation | TerrainUpdateActivation */
#include "sf3/main_names.h"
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
 * TerrainDoActionMessages call when no sector is found, and that call in place of SF2's camera-node message loop.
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
    extern void TerrainDoActionMessages(uint8_t *);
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
            TerrainDoActionMessages(gCameraArray);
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
    TerrainDoActionMessages(gCameraArray);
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

/* SF3 unit: sh_req | SHReq */
#include "sf3/recovered.h"

/* SHReq: SYPHON.MAP name by position (SF2 prototype 0x8009E014, between TerrainUpdateActivation and GSActivateGameObject); gSHArray/gSHCount are the SYPHON.MAP global names. Records a sector-hold request for a game object: unless the request is a release (hold 0) for a gobj whose flag byte +0x27 bit 0 is set, updates the hold byte of an existing gSHArray entry for the id or appends a new {id, hold} entry. */

typedef struct SfSHEntry {
    int16_t id_00;
    uint8_t hold_02;
    uint8_t pad_03;
} SfSHEntry;

extern int32_t gSHCount;
extern SfSHEntry gSHArray[];
void SHReq(int32_t id, uint8_t hold)
{
    extern uint8_t **gGobjArray_far[] __asm__("gGobjArray");
    uint8_t *gobj = gGobjArray_far[0][id];
    int32_t unused[1];
    int32_t i;
    SfSHEntry *list;
    SfSHEntry *e;

    if (hold == 0 && (gobj[39] & 1))
        return;
    list = gSHArray;
    for (i = 0; i < gSHCount; i++) {
        if (list[i].id_00 == id) {
            list[i].hold_02 = hold;
            return;
        }
    }
    e = &gSHArray[gSHCount++];
    e->id_00 = id;
    e->hold_02 = hold;
}

/* SF3 unit: game_object_activate | GSActivateGameObject GSDeactivateGameObject */
#include "sf3/recovered.h"

/* The mapped SHReq callee is referenced here, not reconstructed by this file. */
extern void SHReq(int32_t object_id, uint32_t active);

void GSActivateGameObject(const uint8_t *object)
{
    SHReq(*(const int16_t *)(object + 2), 1);
}

void GSDeactivateGameObject(const uint8_t *object)
{
    if (!(object[39] & 1)) {
        SHReq(*(const int16_t *)(object + 2), 0);
    }
}

/* SF3 unit: deactivate_current_terrain | DeactivateCurrentTerrain */
#include "sf3/recovered.h"

/* DeactivateCurrentTerrain: name from the SF2 prototype SYPHON.MAP (neighbour after GSDeactivateGameObject, same 408-byte size and references as SF2 0x8009E14C); deactivates the camera sector and its adjacent sectors and turns off sound for their non-player objects via SHReq. */

/* Names from the SF2 prototype SYPHON.MAP (same 408-byte size and references as SF2 0x8009E14C). */
typedef struct SfActivationList {
    int32_t count_00;
    uint8_t **objects_04;
} SfActivationList;

extern uint8_t gPlayerInfo[];
extern uint8_t *gLevData;
extern SfActivationList *objActivationList;
extern void DeactivateSector(int32_t index);
extern void SHReq(int32_t id, int32_t on);

extern uint8_t **gPlayerCamera[] __asm__("gPlayerInfo+0xF8");
#define CURRENT_SECTOR (*(int16_t *)(*gPlayerCamera[0] + 0x1A0))

void DeactivateCurrentTerrain(void)
{
    int32_t k = 0;
    int32_t n = 0;
    int32_t sector;
    int32_t i;
    SfActivationList *list;
    uint8_t *gobj;
    uint8_t *adjacent = gLevData + 0x6C;

    if (CURRENT_SECTOR == -1)
        return;
    do {
        sector = (adjacent + CURRENT_SECTOR * 16 + k)[0x24];
        if (sector == 0xFF || n == 14)
            sector = CURRENT_SECTOR;
        if (sector != 0xFE) {
            list = &objActivationList[sector];
            DeactivateSector(sector);
            for (i = 0; i < list->count_00; i++) {
                gobj = *(uint8_t **)(list->objects_04[i] + 0x34);
                if (gobj && gobj != *(uint8_t **)gPlayerInfo && gobj != *(uint8_t **)(gPlayerInfo + 0x594) &&
                    **(int32_t **)(gobj + 8))
                    SHReq(*(int16_t *)(gobj + 2), 0);
            }
        }
        k++;
        n++;
    } while (sector != CURRENT_SECTOR);
}
/* SF3 unit: activate_sector | ActivateSector */
#include "sf3/recovered.h"

/* ActivateSector: name from the SF2 prototype SYPHON.MAP (same position and 640-byte size as SF2 0x8009E2E4; callees AllocateFromTerrainCache, CdPosToInt, StreamRequest, TerrainPartCallback, TerrainStreamCallback and globals gTerrSector, gSectorMap, gSectorsPerBlock from the same MAP refs). Allocates terrain cache blocks for a sector, merges contiguous blocks and queues stream requests; gStreamFromMemory (0x80121B9C) is a guessed name. The block-count array is filled through a struct copy of a 4-halfword initialiser (retail lwl/lwr copy). */

typedef struct SfAsTerr {
    uint8_t *sector;
    SfAddress parts[14];
    uint8_t pad_3c[0x0];
    uint8_t mode_3c;
    uint8_t pad_3d[3];
} SfAsTerr;
typedef struct SfAsCounts { int16_t c[4]; } SfAsCounts;
typedef struct SfAsMap { int32_t w0; uint8_t loc[4]; uint8_t pad_08[8]; } SfAsMap;

extern SfAsTerr *gTerrSector;
extern SfAsMap *gSectorMap;
extern int32_t gSectorsPerBlock;
extern uint8_t gStreamFromMemory;
extern int32_t AllocateFromTerrainCache(uint8_t *sector, SfAsMap *map, SfAddress **blocks);
extern void SectorActivated(int32_t index);
extern void TerrainPartCallback(SfStreamRequestView *request);
extern void TerrainStreamCallback(SfStreamRequestView *request);

void ActivateSector(int32_t index, uint8_t kind, uint8_t mode)
{
    SfAsTerr *terr = &gTerrSector[index];
    uint8_t *sector = terr->sector;
    SfAddress *blocks[4];
    SfAsCounts counts;
    SfAsMap *map;
    int32_t n;
    int32_t last;
    int32_t pos;
    int32_t i;

    terr->mode_3c = mode;
    if (*(int8_t *)(*(uint8_t **)(sector + 16) + 35) == -128) {
        goto activated;
    }
    map = &gSectorMap[index];
    n = AllocateFromTerrainCache(sector, map, blocks);
    if (n == 0) {
        return;
    }
    if (n < 0) {
        *(uint32_t *)(*(uint8_t **)(sector + 16) + 32) |= 0x80000000;
        SectorActivated(index);
        return;
    }
    last = n - 1;
    {
        SfAsCounts init;
        init.c[0] = gSectorsPerBlock;
        init.c[1] = gSectorsPerBlock;
        init.c[2] = gSectorsPerBlock;
        init.c[3] = gSectorsPerBlock;
        counts = init;
    }
    pos = CdPosToInt(map->loc);
    for (i = 0; i < n; i++) {
        terr->parts[i] = *blocks[i];
    }
    for (i = last; i > 0; i--) {
        if (*blocks[i - 1] + (gSectorsPerBlock << 11) == *blocks[i]) {
            counts.c[i - 1] += counts.c[i];
            counts.c[i] = 0;
            if (i == last) {
                last = i - 1;
                n--;
            }
        }
    }
    for (i = 0; i < n;) {
        if (counts.c[i] != 0) {
            StreamRequest(*blocks[i], pos, counts.c[i], kind, i < last ? TerrainPartCallback : TerrainStreamCallback, index);
        }
        i++;
        if (gStreamFromMemory) {
            pos += gSectorsPerBlock << 11;
        } else {
            pos += gSectorsPerBlock;
        }
    }
    return;
activated:
    SectorActivated(index);
}

/* SF3 unit: deactivate_sector | DeactivateSector */
#include "sf3/recovered.h"

/* DeactivateSector: name from the SF2 prototype SYPHON.MAP (neighbour after GSDeactivateGameObject, same 256-byte size as SF2 0x8009E564; globals from the same MAP refs); marks a sector's terrain cache blocks inactive/free, flushes stream requests and deletes the sector animation. */

typedef struct SfTerrainCacheBlock {
    int32_t opaque_00;
    uint8_t *owner_04;
    int32_t opaque_08;
    int32_t index_0c;
    int32_t time_10;
} SfTerrainCacheBlock;

typedef struct SfTerrSector64 { uint8_t *data_00; uint8_t opaque_04[60]; } SfTerrSector64;
extern SfTerrSector64 *gTerrSector;
extern int32_t gNumTerrainDataBlocks;
extern int32_t gTUTime;
extern SfTerrainCacheBlock *gTerrainCache;
extern int32_t gTerrainCacheInactiveBlocks;
extern int32_t gTerrainCacheFreeBlocks;
extern void GSDeleteAnim(uint8_t *anim);

void DeactivateSector(int32_t index)
{
    uint8_t *sector = gTerrSector[index].data_00;
    int32_t i;
    uint8_t *data;

    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].owner_04 == sector) {
            if (gTerrainCache[i].time_10 == 0) {
                gTerrainCache[i].time_10 = gTUTime;
                gTerrainCacheInactiveBlocks++;
            } else if (gTerrainCache[i].time_10 < 0) {
                gTerrainCache[i].owner_04 = 0;
                gTerrainCache[i].index_0c = -1;
                gTerrainCache[i].time_10 = 1;
                gTerrainCacheInactiveBlocks++;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    FlushStreamRequests(index);
    data = *(uint8_t **)(sector + 0x10);
    if (*(int32_t *)(data + 0x20) >> 24 == -128)
        *(int32_t *)(data + 0x20) &= 0x7FFFFFFF;
    GSDeleteAnim(sector);
}
/* SF3 unit: gsadd_anim | GSAddAnim */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/game_object_activate.c, SF2 retail 0x800A3790); names from the SF2 SYPHON.MAP. */

void GSAddAnim(SfAddress anim)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayAddAnim(void *camera, SfAddress anim);
    EGSDisplayAddAnim(gCameraArray, anim);
}

/* SF3 unit: gsdelete_anim | GSDeleteAnim */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/game_object_activate.c, SF2 retail 0x800A37BC); names from the SF2 SYPHON.MAP. */

void GSDeleteAnim(SfAddress anim)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayDeleteAnim(void *camera, SfAddress anim);
    EGSDisplayDeleteAnim(gCameraArray, anim);
}

/* SF3 unit: terrain_zoom_internal | iTerrainZoom */
#include "sf3/recovered.h"

/* iTerrainZoom: SYPHON.MAP name by position (between GSDeleteAnim and TerrainZoom; TerrainZoom calls it). SF3 drops SF2's EGSDebugAssert and calls FindBadCacheEntries (0x800A466C, SYPHON.MAP position) when no terrain sector is current. Callee names GabeSector/TerrainUpdateActivation by SYPHON.MAP order and SF2 references; gPlayerInfo+0xF8 is the camera gobj slot (SF2 gPlayerInfo+0xE0). */

extern uint8_t **gPlayerCameraGobj[] __asm__("gPlayerInfo+0xF8");
extern void SniperSetMode(void *gobj, int32_t mode);
extern void DeactivateCurrentTerrain(void);
extern void FindBadCacheEntries(void);
extern void GabeSector(int32_t sector);
extern void TerrainUpdateActivation(int32_t flag);
extern void StreamSynchronous(void);

void iTerrainZoom(void *gobj, int32_t sector)
{
    int32_t current;

    SniperSetMode(gobj, 0);
    current = *(int16_t *)(*gPlayerCameraGobj[0] + 416);
    if (current != sector) {
        if (current != -1) {
            DeactivateCurrentTerrain();
        } else {
            FindBadCacheEntries();
        }
        GabeSector(sector);
        TerrainUpdateActivation(1);
    }
    StreamSynchronous();
}
/* SF3 unit: terrain_zoom | TerrainZoom */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/terrain_teleport.c, SF2 retail 0x800A3860); names from the SF2 SYPHON.MAP. */

void TerrainZoom(SfAddress gobj, uint32_t rotation, int32_t zoom, uint8_t force)
{
    extern uint8_t gPlayerInfo[];
    extern void SysStopXA(void);
    extern void MovementGobjTeleport(void);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByRotation(void (*function)(void), SfAddress gobj, uint32_t rotation, uint32_t c);
    extern void iTerrainZoom(SfAddress gobj, int32_t zoom);
    int32_t changed = *(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xF8) + 0x1A0) != zoom;
    if (changed) {
        SysStopXA();
    }
    if (changed || force) {
        movementExecuteResetFunction_ByRotation(MovementGobjTeleport, gobj, rotation, 0);
    } else {
        movementExecuteResetFunction_ByRotation(MovementGobjRequestTeleport, gobj, rotation, 0);
    }
    if (changed) {
        iTerrainZoom(gobj, zoom);
    }
}

/* SF3 unit: terrain_zoom_and_orient | TerrainZoomAndOrient */
#include "sf3/recovered.h"

/* TerrainZoomAndOrient: SYPHON.MAP name by position (between TerrainZoom and TerrainFuckWithMyHead) with the same SF2 references (MovementGobjTeleport/MovementGobjRequestTeleport, movementExecuteResetFunction_ByDirection, iTerrainZoom - called twice in SF3). */

/* Names from the SF2 SYPHON.MAP (TerrainZoomAndOrient sits between TerrainZoom and TerrainFuckWithMyHead). */

void TerrainZoomAndOrient(SfAddress gobj, uint32_t x, uint32_t z, int32_t zoom, uint8_t force)
{
    extern uint8_t gPlayerInfo[];
    extern void MovementGobjTeleport(void);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByDirection(void (*function)(void), SfAddress gobj, uint32_t x, uint32_t z, uint32_t e);
    extern void iTerrainZoom(SfAddress gobj, int32_t zoom);

    if (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xF8) + 0x1A0) != zoom || force) {
        movementExecuteResetFunction_ByDirection(MovementGobjTeleport, gobj, x, z, 0);
    } else {
        movementExecuteResetFunction_ByDirection(MovementGobjRequestTeleport, gobj, x, z, 0);
    }
    if (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xF8) + 0x1A0) != zoom) {
        iTerrainZoom(gobj, zoom);
        iTerrainZoom(gobj, zoom);
    }
}
/* SF3 unit: terrain_head | TerrainFuckWithMyHead */
#include "sf3/recovered.h"

void MovementGobjTeleport(void);
void movementExecuteResetFunction_ByDirection(void (*reset)(void), uint32_t a, uint32_t b, uint32_t c, uint32_t d);

void TerrainFuckWithMyHead(uint32_t a, uint32_t b, uint32_t c)
{
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, a, b, c, 0);
}

/* SF3 unit: fixup_emdgame_object | FixupEMDGameObject */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/terrain_zoom.c, SF2 retail 0x800A3A00); names from the SF2 SYPHON.MAP. */

void FixupEMDGameObject(uint8_t *data, uint8_t *sector)
{
    typedef struct { int16_t a; int16_t id; uint32_t ptrs[33]; uint32_t pad; uint8_t *pages[4]; } SfEMD;
    extern void EGSDisplayGetSectorBox(uint8_t *, int32_t);
    SfEMD *emd = (SfEMD *)data;
    uint32_t v;
    uint32_t page;
    int32_t i;
    if (emd->id != -1) {
        emd->id = -1;
        for (i = 3; i >= 0; i--)
            emd->pages[i] = (uint8_t *)emd + i * 0x4000;
        for (i = 0; i < 33; i++) {
            v = emd->ptrs[i];
            page = v >> 14;
            if (v != (uint32_t)-1 && v != 0 && (int32_t)v > 0)
                emd->ptrs[i] = (uint32_t)emd->pages[page] + (v & 0x3FFF);
        }
    }
    EGSDisplayGetSectorBox((uint8_t *)emd, *(int32_t *)(sector + 0x10));
}

/* SF3 unit: terrain_replace_vram | TerrainReplaceVram */
#include "sf3/recovered.h"

/* gTexturePageMap is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint8_t gTexturePageMap[2][32];

void StreamVramPage(int32_t x, int32_t y);
void StreamSynchronous(void);

void TerrainReplaceVram(uint8_t (*pages)[32])
{
    int32_t streamed = 0;
    int32_t y;
    int32_t x;

    for (y = 0; y < 2; y++) {
        for (x = 0; x < 32; x++) {
            if ((x & 15) < 12 && pages[y][x] != 0 && gTexturePageMap[y][x] == 0) {
                StreamVramPage(x, y);
                streamed++;
            }
        }
    }
    if (streamed != 0) {
        StreamSynchronous();
    }
}

