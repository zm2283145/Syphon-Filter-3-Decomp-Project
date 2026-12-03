#include "sf3/recovered.h"

/* SF3-only routine after iCollisionGobjGetLowCeilingBox (no SF2 prototype counterpart). Names are GUESSES (this routine and its callee 0x80095820 iGobjCollisionCheck): copies the zero vector D_8010D760 and the gobj position, then calls the checker with flags 0. Compiled with gcc-2.7.2-psx. */

typedef struct { int32_t vx, vy, vz, pad; } SfVector;

void GobjCollisionCheckAtPosition(uint8_t *gobj)
{
    extern const SfVector D_8010D760;
    extern int32_t iGobjCollisionCheck(uint8_t *gobj, SfVector *position, SfVector *at, SfVector *offset, int32_t flags);
    SfVector *position;
    SfVector at;
    SfVector offset;
    offset = D_8010D760;
    position = *(SfVector **)(gobj + 0x0c);
    at = *position;
    iGobjCollisionCheck(gobj, position, &at, &offset, 0);
}