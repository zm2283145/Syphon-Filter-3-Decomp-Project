/* SF3 unit: sprite_create_multi | SpriteCreateMulti */
#include "sf3/recovered.h"

typedef struct SfMultiXY {
    int16_t x, y;
} SfMultiXY;

extern SfMultiXY sf3_texture_origin;
extern uint32_t EGSTextureGetSpriteXY(SfMultiRecord44 *sprite, SfMultiXY *output);

void SpriteCreateMulti(SfSpriteMulti *multi, int32_t count, SfMultiRecord44 *sprites)
{
    SfMultiXY position;
    int32_t j = count;
    multi->y = 0;
    multi->x = 0;
    multi->sprites = (uint32_t)(uintptr_t)sprites;
    multi->count = count;
    if (count > 0) {
        for (--j; j != -1; --j) {
            EGSTextureGetSpriteXY(sprites++, &position);
            multi->x += position.x - sf3_texture_origin.x;
            multi->y += position.y - sf3_texture_origin.y;
        }
        multi->x = (int16_t)(multi->x / count);
        multi->y = (int16_t)(multi->y / count);
    }
}
/* SF3 unit: sprite_destroy_multi | SpriteDestroyMulti */
#include "sf3/recovered.h"

void SpriteDestroyMulti(SfSpriteMulti *multi)
{
    multi->count = 0;
}

/* SF3 unit: multi_sprite | SpriteHideMulti SpriteSetMultiXY SpriteShowMulti */
#include "sf3/recovered.h"

void SpriteSetMultiXY(SfSpriteMulti *multi,int32_t x,int32_t y)
{
    SfMultiDelta delta_x=(SfMultiDelta)x-(SfMultiDelta)SF_MULTI_ACCESS(multi)->x;
    SfMultiDelta delta_y=(SfMultiDelta)y-(SfMultiDelta)SF_MULTI_ACCESS(multi)->y;
    int32_t i;
    for (i=0;i<SF_MULTI_ACCESS(multi)->count;++i) {
        SfMultiRecord44 *sprite=(SfMultiRecord44 *)(uintptr_t)SF_MULTI_ACCESS(multi)->sprites+i;
        SF_MULTI_SPRITE(sprite)->field.x=(int16_t)(SF_MULTI_SPRITE(sprite)->field.x+delta_x);
        SF_MULTI_SPRITE(sprite)->field.y=(int16_t)(SF_MULTI_SPRITE(sprite)->field.y+delta_y);
    }
    SF_MULTI_ACCESS(multi)->x=(int16_t)x;
    SF_MULTI_ACCESS(multi)->y=(int16_t)y;
}

void SpriteShowMulti(uint32_t window,SfSpriteMulti *multi)
{
    int32_t i;
    for (i=0;i<SF_MULTI_ACCESS(multi)->count;++i) {
        SfMultiRecord44 *sprite=(SfMultiRecord44 *)(uintptr_t)SF_MULTI_ACCESS(multi)->sprites+i;
        SF_MULTI_SPRITE(sprite)->field.link=
            EGSListAdd((SfAddress *)(uintptr_t)(window+144u),(uint32_t)(uintptr_t)sprite);
    }
}

void SpriteHideMulti(uint32_t window,SfSpriteMulti *multi)
{
    int32_t i;
    for (i=0;i<multi->count;++i)
        EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)window,
                               (uint8_t *)((SfMultiRecord44 *)(uintptr_t)multi->sprites+i));
}

/* SF3 unit: sprite_recenter_multi | SpriteRecenterMulti */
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


/* SF3 unit: sprite_init | SpriteInit */
#include "sf3/recovered.h"

/* Initializes the observed 44-byte retail sprite records. */
void SpriteInit(uint8_t *sprite, int32_t count)
{
    while (count-- > 0) {
        *(uint32_t *)(sprite + 0) = 0;
        *(uint16_t *)(sprite + 6) = 400;
        *(uint16_t *)(sprite + 4) = 400;
        *(uint16_t *)(sprite + 10) = 0;
        *(uint16_t *)(sprite + 8) = 0;
        *(uint16_t *)(sprite + 12) = 0;
        sprite[15] = 0;
        sprite[14] = 0;
        *(uint16_t *)(sprite + 18) = 0;
        *(uint16_t *)(sprite + 16) = 0;
        sprite[22] = 255;
        sprite[21] = 255;
        sprite[20] = 255;
        *(uint16_t *)(sprite + 26) = 0;
        *(uint16_t *)(sprite + 24) = 0;
        *(uint16_t *)(sprite + 30) = 4096;
        *(uint16_t *)(sprite + 28) = 4096;
        *(uint32_t *)(sprite + 32) = 0;
        *(uint32_t *)(sprite + 36) = 0;
        *(uint32_t *)(sprite + 40) = 0;
        sprite += 44;
    }
}

/* SF3 unit: sprite_get | SpriteGet */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_sprite_get.c with SF3 field offsets/constants (67->83); names from the SF2 SYPHON.MAP. */

char *SpriteGet(unsigned int id, char *sprite)
{
    struct map { int image; unsigned short a; unsigned char b, c; unsigned short w, h, d, e; };
    extern struct map gMapList[];
    struct map *entry;
    if (sprite && id < 83) {
        entry = &gMapList[id];
        *(int *)sprite = entry->image;
        *(unsigned short *)(sprite + 12) = entry->a;
        sprite[14] = entry->b;
        sprite[15] = entry->c;
        *(unsigned short *)(sprite + 8) = entry->w;
        *(unsigned short *)(sprite + 10) = entry->h;
        *(unsigned short *)(sprite + 16) = entry->d;
        *(unsigned short *)(sprite + 18) = entry->e;
        *(unsigned short *)(sprite + 24) = entry->w >> 1;
        *(unsigned short *)(sprite + 26) = entry->h >> 1;
        return sprite;
    }
    return 0;
}

/* SF3 unit: sprite_get_multi | SpriteGetMulti */
#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Sprites are 44-byte records;
 * lays out count consecutive sprites left to right from the first one's
 * position. */
extern void SpriteGet(int id, uint8_t *sprite);

void SpriteGetMulti(int first, int count, uint8_t *sprites)
{
    int x = *(short *)(sprites + 4);
    int y = *(short *)(sprites + 6);
    int i;
    for (i = 0; i < count;) {
        SpriteGet(first + i, sprites);
        i++;
        *(short *)(sprites + 4) = x;
        *(short *)(sprites + 6) = y;
        x += *(unsigned short *)(sprites + 8);
        sprites += 44;
    }
}
/* SF3 unit: bullet_texture_get | BulletTextureGet */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_bullet_texture_get.c with SF3 field offsets/constants (26->30); names from the SF2 SYPHON.MAP. */

void *BulletTextureGet(unsigned int type)
{
    extern int gBulletTypeLookup[];
    extern struct { int w[11]; } gBulletTextureList[];
    int index;
    if (type < 30)
        index = gBulletTypeLookup[type];
    else
        index = 2;
    if (index)
        return &gBulletTextureList[index];
    return 0;
}

/* SF3 unit: sprite_foot_fx_texture_get | SpriteFootFxTextureGet */
#include "sf3/recovered.h"

/* Only the 44-byte stride is established for this table. */
extern uint8_t sf3_foot_fx_texture_table[];

uint8_t *SpriteFootFxTextureGet(int index)
{
    return sf3_foot_fx_texture_table + index * 44;
}

/* SF3 unit: sprite_temporary_init | SpriteInitTemporary */
#include "sf3/recovered.h"

/* Temporary sprite pool: the global names are descriptive guesses
 * (no map symbol); 42 records of 44 bytes plus one length word each. */
typedef struct SfTempSprite44 {
    uint32_t word[11];
} SfTempSprite44;

extern SfTempSprite44 sf3_sprite_temporary[];
extern int32_t sf3_sprite_temporary_lengths[42];

void SpriteInitTemporary(void)
{
    int32_t i = 0;
    int32_t available = -1;
    int32_t *length = sf3_sprite_temporary_lengths;
    do {
        sf3_sprite_temporary[i].word[10] = 0;
        *length++ = available;
    } while (++i < 42);
}

/* SF3 unit: sprite_temporary_get | SpriteGetTemporary */
#include "sf3/recovered.h"

/* Temporary sprite pool: the global names are descriptive guesses
 * (no map symbol); 42 records of 44 bytes plus one length word each. */
typedef struct SfTempSprite44 {
    uint32_t word[11];
} SfTempSprite44;

extern SfTempSprite44 sf3_sprite_temporary[];
extern int32_t sf3_sprite_temporary_lengths[42];

SfTempSprite44 *SpriteGetTemporary(int32_t count)
{
    int32_t i, j;
    SfTempSprite44 *sprite;
    for (i = 0; i + count < 42; i += sf3_sprite_temporary_lengths[i]) {
        if (sf3_sprite_temporary_lengths[i] <= 0) {
            for (j = i; sf3_sprite_temporary_lengths[j] < 0 && j < i + count; ++j)
                ;
            if (j == i + count)
                break;
            i = j;
        }
    }
    if (i + count > 42)
        return NULL;
    sf3_sprite_temporary_lengths[i] = count;
    for (j = i + 1; j < i + count; ++j)
        sf3_sprite_temporary_lengths[j] = 0;
    sprite = &sf3_sprite_temporary[i];
    SpriteInit((uint8_t *)sprite, count);
    return sprite;
}


/* SF3 unit: sprite_temporary_dispose | SpriteDisposeTemporary */
#include "sf3/recovered.h"

/* Temporary sprite pool: the global names are descriptive guesses
 * (no map symbol); 42 records of 44 bytes plus one length word each. */
typedef struct SfTempSprite44 {
    uint32_t word[11];
} SfTempSprite44;

extern SfTempSprite44 sf3_sprite_temporary[];
extern int32_t sf3_sprite_temporary_lengths[42];

int32_t SpriteDisposeTemporary(SfTempSprite44 *sprite)
{
    int32_t index;
    int32_t count;
    int32_t result = 0;
    index = (int32_t)(sprite - sf3_sprite_temporary);
    if ((uint32_t)index >= 42u)
        return 2;
    if (sf3_sprite_temporary_lengths[index] <= 0)
        return 3;
    count = 1;
    if (count < sf3_sprite_temporary_lengths[index]) {
        do {
            if (sf3_sprite_temporary_lengths[count + index] != 0) {
                goto invalid;
            }
            sf3_sprite_temporary_lengths[count + index] = -1;
            ++count;
        } while (count < sf3_sprite_temporary_lengths[index]);
    }
    if (sf3_sprite_temporary_lengths[count + index] == 0)
        goto released;
invalid:
    result = 3;
released:
    sf3_sprite_temporary_lengths[index] = -1;
    return result;
}
