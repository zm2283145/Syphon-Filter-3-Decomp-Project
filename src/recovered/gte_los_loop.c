#include "sf3/scratchpad.h"

/* GTELOSLoop (SF3 0x8009B7A4, 1608 bytes): terrain line-of-sight pass. Clears the per-window hit slots, normalises
 * the ray, records the LOS source object and its weapon (player records: info word +228; others: object-info
 * weapon bits), nudges the origin back along the ray (projection 500 / 100), points the LOS frame along the ray,
 * records the end point and far clip, then visits the query sector and its linked sectors, testing each active
 * terrain model's bounds against both ray ends or its rotated box and drawing the hit sector's LOS polygons,
 * before the object LOS passes and GTELOSFinish on the scratchpad stack.
 * Name and structure from the SF2 twin GTELOSLoop (SF2 0x80099018, SYPHON.MAP name; SF2 claude-main
 * src/recovered/sf2_sweep_round37.c); SF3 additions written as C (three zeroed words at 0x800210A4, the source
 * object/weapon block, contactScratch, the model flag-8 skip; SF2's level-5 nearest-Z skip is gone, its 'skip'
 * flag remains).
 *
 * FORCED: 3 constructs (owner rules 2026-12-13, last resort; row "forced_match"):
 *   1 scratch_call_asm: GTELOSFinish is called inside SF_GL_FINISH (scratchpad stack switch + 3 argument moves +
 *     jal + restore, retail 0x8009BD88-0x8009BDB4): C cannot load the arguments before the stack switch.
 *   2 SF_LOAD_DELAY_NOP(): the load-delay nop after the restore (retail 0x8009BDB4, also the branch target of the
 *     losEndPointZ == 0 path).
 *   3 unused 24-byte local array 'unused' (retail frame is 136 bytes; spill slots 56..88). Without it the frame
 *     is 112 bytes and every stack offset differs (best natural: 1596 B, local/r14 gl1.c).
 */#include <stdint.h>

#ifdef SF_PS1_MATCHING
#define SF_GL_FINISH(q, w, f)                                                \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\t"        \
                      "jal GTELOSFinish\n\t" SF_SCRATCHPAD_STACK_LEAVE_ASM   \
                      : : "r" (q), "r" (w), "r" (f)                          \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define SF_GL_FINISH(q, w, f) GTELOSFinish((q), (w), (f))
#endif

typedef struct GlVec { int32_t x, y, z, pad; } GlVec;
typedef struct GlRay { int32_t w[8]; } GlRay;
typedef struct GlQuery {
    int16_t sector;
    uint8_t pad002[158];
    uint8_t *ignore;
    int32_t flag;
    uint8_t pad0a8[4];
    GlVec origin;
    GlVec dir;
    uint8_t pad0cc[20];
    int32_t endZ;
} GlQuery;
typedef struct GlBounds {
    int32_t min_x, pad04, min_z, pad0c, max_x, pad14, max_z, pad1c;
    int32_t sector;
    uint8_t pad24[12];
    uint8_t box[1];
} GlBounds;
typedef struct GlModel {
    int32_t active;
    uint8_t pad04[4];
    uint8_t flags;
    uint8_t pad09[7];
    GlBounds *bounds;
} GlModel;
typedef struct GlTerrSector { GlModel *model; uint8_t pad04[60]; } GlTerrSector;
typedef struct GlHit { uint8_t pad00[72]; GlModel *owner; uint8_t pad4c[4]; } GlHit;
typedef struct GlSectorHit { int32_t a, b, pad[2]; } GlSectorHit;
typedef struct GlLevData { uint8_t pad00[144]; uint8_t links[1][16]; } GlLevData;
typedef struct GlSectorInfo {
    int32_t info;
    uint8_t b4, b5, b6, b7, b8;
    uint8_t pad9[3];
    int32_t wc, w10;
} GlSectorInfo;
typedef struct GlObjectInfo { uint8_t pad00[36]; uint16_t weapon; uint8_t pad26[38]; } GlObjectInfo;

extern int32_t losSectorScratch[3];
extern int32_t losWindowCount;
extern int32_t D_80121EF8;
extern GlSectorHit D_80139A18[];
extern uint8_t *losSourceGobj;
extern int32_t losSourceWeapon;
extern uint8_t *gPlayerInfo;
extern uint8_t *sf_gPlayer2Info;
extern GlObjectInfo *gameObjectsInfo;
extern uint8_t contactFrame[];
extern int16_t losEndPointZ;
extern int32_t D_80139C60[3];
extern void *contactScratch;
extern uint8_t sf_ws_matrix_80123600[];
extern int32_t targetDistanceLimit;
extern int16_t D_801226B8;
extern int32_t losHitCount;
extern int16_t D_801226A4;
extern int32_t losLine[8];
extern void *losBlocker;
extern uint8_t *gLevData;
extern int32_t gTerrSectorCount;
extern uint8_t *gTerrSector;
extern GlSectorInfo D_80139BAC;
extern int32_t contactMode;
extern GlHit losHitArray[];

extern int32_t LOSVectorNormal(GlVec *v, GlVec *out);
extern void GsSetProjection(int32_t h);
extern void EGSFrameSetPosition(void *frame, void *rel, GlVec *pos);
extern void EGSFrameSetOrientation(void *frame, void *rel, GlVec *dir, int32_t roll);
extern void EGSDisplaySetAlternateViewpoint(void *frame);
extern int32_t LOSRotBoxV(void *box, int32_t dist, GlHit *out, GlVec *ray);
extern void EGSDisplayLOSSectorPolys(int32_t sector, uint8_t steep, uint8_t arg2, int16_t dist);
extern void GTELOSFinish(void *query, uint8_t windows, uint8_t flags);
extern void GobjLOSLoop(void *query, int32_t kind, int32_t flag);

#define Q ((GlQuery *)query)

void GTELOSLoop(void *query, uint8_t windows, uint8_t arg2)
{
    GlVec normal;
    int32_t unused[6]; /* FORCED: frame padding (see header) */
    uint8_t *ignore;
    int32_t flag;
    int32_t endZ;
    int32_t far;
    GlVec *origin;
    uint8_t *link;
    int32_t i;
    int32_t sector;
    int32_t skip;
    GlModel *model;
    GlBounds *b;
    GlHit *hit;
    int32_t ox, oz, ex, ez;
    uint8_t steep = 0;

    origin = &Q->origin;
    ignore = Q->ignore;
    flag = Q->flag;
    endZ = Q->endZ;
    losSectorScratch[2] = 0;
    losSectorScratch[0] = 0;
    losSectorScratch[1] = 0;
    losWindowCount = 0;
    D_80121EF8 = 0;
    for (i = 0; i < 20; i++) {
        D_80139A18[i].a = 0;
        D_80139A18[i].b = 0;
    }
    LOSVectorNormal(&origin[1], &normal);
    losSourceGobj = ignore;
    if (ignore != 0) {
        if (ignore == gPlayerInfo || ignore == sf_gPlayer2Info)
            losSourceWeapon = *(int32_t *)(*(uint8_t **)(ignore + 32) + 228);
        else
            losSourceWeapon = gameObjectsInfo[*(int16_t *)(ignore + 2)].weapon & 63;
    }
    if (ignore != 0 && ignore != (uint8_t *)666 && windows == 0) {
        origin->x -= (normal.x >> 6) + (normal.x >> 8);
        origin->y -= (normal.y >> 6) + (normal.y >> 8);
        D_80121EF8 = 80;
        origin->z -= (normal.z >> 6) + (normal.z >> 8);
        GsSetProjection(500);
    }
    if (ignore != 0 && flag == -1) {
        origin->x -= (normal.x >> 6) + (normal.x >> 7);
        origin->y -= (normal.y >> 6) + (normal.y >> 7);
        D_80121EF8 = 96;
        origin->z -= (normal.z >> 6) + (normal.z >> 7);
        GsSetProjection(100);
    } else {
        GsSetProjection(100);
    }
    EGSFrameSetPosition(contactFrame, 0, origin);
    EGSFrameSetOrientation(contactFrame, 0, &origin[1], 0);
    EGSDisplaySetAlternateViewpoint(contactFrame);
    losEndPointZ = endZ;
    D_80139C60[0] = origin->x + origin[1].x;
    contactScratch = sf_ws_matrix_80123600;
    D_80139C60[1] = origin->y + origin[1].y;
    D_80139C60[2] = origin->z + origin[1].z;
    far = endZ;
    if (targetDistanceLimit < far)
        far = targetDistanceLimit;
    if ((normal.y >= 0 ? normal.y : -normal.y) < 1001)
        D_801226B8 = far + 320;
    else
        D_801226B8 = far + 2000;
    losHitCount = 0;
    D_801226A4 = 0;
    *(GlRay *)losLine = *(GlRay *)origin;
    losBlocker = 0;
    if ((normal.y >= 0 ? normal.y : -normal.y) >= 2601 || (flag == 0 && losEndPointZ < 192))
        steep = 1;
    ex = D_80139C60[0];
    ez = D_80139C60[2];
    ox = origin->x;
    oz = origin->z;
    if (losEndPointZ != 0) {
        if (Q->sector >= 0) {
            link = ((GlLevData *)gLevData)->links[Q->sector] - 1;
            D_80139BAC.b4 = 1;
            D_80139BAC.b5 = 1;
            contactMode = 3;
            D_80139BAC.info = 0;
            D_80139BAC.b6 = 0;
            D_80139BAC.b7 = 0;
            D_80139BAC.wc = 0;
            D_80139BAC.b8 = 0;
            D_80139BAC.w10 = 0;
            for (i = -1;; link++, i++) {
                skip = 0;
                if (i < 0)
                    sector = Q->sector;
                else
                    sector = *link;
                if (sector > gTerrSectorCount)
                    break;
                model = ((GlTerrSector *)gTerrSector)[sector].model;
                if (model->active != 0) {
                    b = model->bounds;
                    if ((b->min_x < ox && ox < b->max_x && b->min_z < oz && oz < b->max_z)
                        || (b->min_x < ex && ex < b->max_x && b->min_z < ez && ez < b->max_z)
                        || (hit = &losHitArray[losHitCount], hit->owner = model,
                            LOSRotBoxV(model->bounds->box, losEndPointZ, hit, origin))) {
                        if (!skip && !(model->flags & 8)) {
                            D_80139A18[losWindowCount].a = 0;
                            EGSDisplayLOSSectorPolys(model->bounds->sector, steep, arg2, D_801226B8);
                        }
                    }
                }
            }
        }
        GobjLOSLoop(query, 1, 0);
        if (windows)
            GobjLOSLoop(query, 2, 0);
        /* FORCED scratch_call_asm: scratchpad stack switch + call (retail 0x8009BD88-0x8009BDB4) */
        SF_GL_FINISH(query, windows, 0);
    }
    SF_LOAD_DELAY_NOP(); /* FORCED: load-delay nop after the restore (retail 0x8009BDB4) */
}