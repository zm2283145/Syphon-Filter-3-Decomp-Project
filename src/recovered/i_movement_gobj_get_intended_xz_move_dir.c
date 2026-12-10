/* SF3 MAIN 0x8006821C: ported from SF2 src/recovered/sf2_sweep_round33.c (iMovementGobjGetIntendedXZMoveDir) by normalized-shape twin search; SF3 call and data addresses relinked. */
#include "sf2/recovered.h"

/* Bulk sweep round 33: MAIN routines authored from the retail control flow. Each is compiled with
 * gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest records any
 * assembler flags. */

/* ParticleDisplayPolyFlat4: Projects a flat four-point particle group to the screen, derives a
 * screen-space scale from the group's height above its origin, then sizes, fogs and depth-sorts
 * each particle sprite (fading it over its life by the group's mode) and adds or removes the polys
 * when the group comes into or leaves view.
 * Register hints: retail keeps the scale in $s3 and the first projected top in $v0; the two local
 * register-variable hints (scale -> $19, top -> $2) reproduce that allocation and emit no
 * instructions. */
void ParticleDisplayPolyFlat4(uint8_t *group);


/* EGSDisplayCalculateHMDTerrainLighting: Averages the colour of every terrain light box that
 * contains the object's frame position (X/Z inside the box bounds, light flag 0x1000000 set) and
 * writes the average, scaled by 16, to the output triple; writes zero when no light contributes. */
int32_t EGSDisplayCalculateHMDTerrainLighting(uint8_t *node, uint8_t *obj, int16_t *out);


/* iMovementGobjGetIntendedXZMoveDir: Copies the gobj's intended move direction from its movement
 * controller (+0x158 -> +0x28); when that is zero, falls back to the frame's facing column with Y
 * negated. A direction with a vertical component is flattened to the XZ plane and renormalised. */
void iMovementGobjGetIntendedXZMoveDir(uint8_t *obj, uint8_t *ctl, int32_t *v)
{
    typedef struct { int32_t w[4]; } SfV4;
    int16_t *frame;
    /* Retail sets the call argument before clearing v[1] and copies the second argument from it;
     * the $4 local register hint reproduces that and emits no instructions. */
    register int32_t *pv __asm__("$4");

    *(SfV4 *)v = *(SfV4 *)(*(uint8_t **)(*(uint8_t **)(obj + 0xC) + 0x158) + 0x28);
    if (v[0] == 0 && v[1] == 0 && v[2] == 0) {
        frame = *(int16_t **)(*(uint8_t **)(obj + 8) + 0xC);
        v[0] = frame[2];
        v[1] = frame[5];
        v[2] = frame[8];
        v[1] = -v[1];
    }
    pv = v;
    if (v[1]) {
        v[1] = 0;
        GTEMath_VectorNormal((uint32_t *)v, (uint32_t *)pv);
    }
}
