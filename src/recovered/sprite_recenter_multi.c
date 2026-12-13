/* SF3 MAIN 0x80057F84: ported from SF2 src/recovered/sf2_sweep_round28.c (SpriteRecenterMulti) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* Bulk sweep round 28: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* SysPlaySong: Plays a sound of the given type: type 3 plays directly; otherwise throttles repeats per type/song range, computes volume and pan, and registers looping sounds with their source and position for later updates. */
int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t *position);


/* SpriteRecenterMulti: Recenters a multi-sprite: averages the member sprite positions and shifts every member so the group is centred on the multi-sprite origin. */
void SpriteRecenterMulti(void *arg)
{
    typedef struct { uint8_t pad[4]; int16_t x; int16_t y; uint8_t pad8[36]; } SfMultiRecord44;
    typedef struct { int16_t x; int16_t y; int32_t count; SfMultiRecord44 *sprites; } SfSpriteMulti;
    typedef struct { int32_t x; int32_t y; } SfMultiXY;
    auto inline void getXY(SfMultiRecord44 *s, int32_t *px, int32_t *py) { *px = s->x; *py = s->y; }
    SfSpriteMulti *multi = arg;
    SfMultiXY position;
    int32_t sx, sy;
    int32_t i;

    if (multi->count > 0) {
        sx = 0;
        sy = 0;
        for (i = 0; i < multi->count; i++) {
            getXY(&multi->sprites[i], &position.x, &position.y);
            sx += position.x;
            sy += position.y;
        }
        multi->x = sx / multi->count;
        multi->y = sy / multi->count;
    }
}

/* iJoystickModifyVirtualStickDestination: Adjusts the virtual-stick destination from the linked trigger and link records, testing and setting their bit-array flags. */
void iJoystickModifyVirtualStickDestination(uint8_t *obj);


/* iCobjForceExitFromHotboxesInActiveSectors: Walks the active collision sectors and forces the object out of every hotbox it occupies (all hotboxes, or only flagged ones), firing each box's exit callback. */
void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, uint8_t all);


/* iMovementGobjUpdateCASBeforeDisplay: CAS pre-display update: for the player, aims the CAS vector at the grab edge; turns the object, runs its sub-update, maintains CAS flag bits 0x8/0x20 and requests a shadow draw. */
extern uint8_t *D_8012A574; extern uint8_t *D_8012AAD0; extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj); extern void iMovementGobjTurn(uint8_t *gobj); extern void D_8006B414(uint8_t *gobj); extern void ShadowRequestDraw(uint8_t *gobj); void iMovementGobjUpdateCASBeforeDisplay(uint8_t *gobj, uint8_t *other);


/* CobjLoop: Collision-object loop: for each active sector near the object, tests its hotbox lists, updates the per-sector active bit and fires enter/exit callbacks, then forces exits from boxes no longer touched. */
int32_t CobjLoop(void *qv);

