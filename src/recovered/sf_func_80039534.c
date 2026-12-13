/* SF3 MAIN 0x80039534: ported from SF2 src/recovered/sf2_sweep_round34.c (sf_func_800386EC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 places the scripted-camera keyframe block at object +0x1580 (SF2: +0x1534); inner layout unchanged. */
#include "sf2/recovered.h"

/* Bulk sweep round 34: MAIN routines authored from the retail control flow. Each is compiled with
 * gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest records any
 * assembler flags. */

/* sf_func_80039534: Scripted-camera keyframe step. Stops (returns 1) once the step counter passes
 * the path length; otherwise advances the cached previous/next key pair to bracket the counter in
 * the active key track, then for the camera object (and the paired target object when it is a type
 * 0x4D record) interpolates x/y/z between the bracketing keys and sets the frame position, before
 * bumping the counter.
 * Register hint: retail keeps the camera block pointer in $s0; the local register-variable hint
 * (cam -> $16) reproduces that allocation and emits no instructions. */
int32_t sf_func_80039534(uint8_t *obj)
{
    typedef struct { int16_t x; int16_t y; int16_t z; int16_t t; } SfKfKey;
    typedef struct {
        uint8_t *gobj0;
        uint8_t *gobj1;
        SfKfKey keysA[123];
        SfKfKey keysB[123];
        uint8_t useB;
        int16_t total;
        int16_t count;
        int16_t counter;
        int16_t prev;
        int16_t next;
    } SfKfCam;
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfKfVec;
    typedef struct { uint8_t pad00[0x2A]; uint8_t type; uint8_t pad2b[0x21]; } SfKfRecord;
    extern SfKfRecord *sfKfObjects __asm__("gameObjectsInfo");
    register SfKfCam *cam __asm__("$16");
    int32_t num;
    int32_t den;
    int32_t prev;
    int32_t next;
    SfKfKey *keysA;
    SfKfKey *keysB;
    SfKfKey *keys;
    uint8_t *g0;
    uint8_t *g1;
    uint8_t *gobj;
    uint8_t *frame;
    uint8_t both;
    int32_t i;
    SfKfVec d;
    SfKfVec pos;

    num = 0;
    den = 0;
    prev = 0;
    next = 0;
    cam = (SfKfCam *)(obj + 0x1580);
    keysA = cam->keysA;
    g1 = cam->gobj1;
    keysB = cam->keysB;
    both = sfKfObjects[*(int16_t *)(g1 + 2)].type == 0x4D;
    g0 = cam->gobj0;
    if (cam->total < cam->counter)
        return 1;
    if (cam->counter != 0 && cam->counter != cam->total) {
        keys = cam->useB ? cam->keysB : cam->keysA;
        next = cam->next;
        prev = cam->prev;
        for (; cam->counter > keys[next].t; next++) {
            if (keys[next].t > keys[prev].t)
                prev = next;
        }
        cam->prev = prev;
        cam->next = next;
        num = cam->counter - keys[prev].t;
        den = keys[next].t - keys[prev].t;
    }
    for (i = 0; i < 2; i++) {
        keys = i == 0 ? keysA : keysB;
        gobj = i == 0 ? g0 : g1;
        if (!both && i == 1)
            continue;
        if (cam->counter == 0) {
            pos.x = keys[0].x;
            pos.y = keys[0].y;
            pos.z = keys[0].z;
        } else if (cam->counter == cam->total) {
            pos.x = keys[cam->count - 1].x;
            pos.y = keys[cam->count - 1].y;
            pos.z = keys[cam->count - 1].z;
        } else {
            d.x = keys[next].x - keys[prev].x;
            d.y = keys[next].y - keys[prev].y;
            d.z = keys[next].z - keys[prev].z;
            d.x = d.x * num;
            d.y = d.y * num;
            d.z = d.z * num;
            d.x = d.x / den;
            d.y = d.y / den;
            d.z = d.z / den;
            pos.x = keys[prev].x + d.x;
            pos.y = keys[prev].y + d.y;
            pos.z = keys[prev].z + d.z;
        }
        frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
        if (*(int32_t *)(frame + 0x20) == 0) {
            *(int32_t *)(frame + 0x14) = pos.x;
            *(int32_t *)(frame + 0x18) = -pos.y;
            *(int32_t *)(frame + 0x1C) = pos.z;
        } else {
            EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
        }
    }
    cam->counter++;
    return 0;
}

/* sf_func_80078D5C: Resets an NPC to the start of its level path. Clears the NPC state words and
 * markers, looks up the object's path entry (clamping the start index), applies the record's
 * special flags (type 0x12 remapping to path mode 2), places the object and its frame at the
 * first path point, initialises its CAS mode from the flag table and picks its movement mode.
 * Register hints: retail holds the clamped start index in $a0, the remapped record flags in $v0
 * and the loaded record flags in $v1; the three local register-variable hints (st -> $4,
 * nf -> $2, fl -> $3) reproduce that allocation and emit no instructions. */
void sf_func_80078D5C(uint8_t *gobj);

