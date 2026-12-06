/* SF3 INIT +0x1CA4: ported from SF2 src/recovered/overlay_sweep_round11.c (init_01D44) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8012B094->D_8012E32C. */
#include "sf2/recovered.h"

/* iLevFileFootSounds: Reads a count of level-data entries, skipping 254 padding bytes, and stores each short value into a byte-indexed table. */
void iLevFileFootSounds(uint8_t *s)
{
    typedef struct { uint16_t a; uint8_t b; } Ent;
    extern void iLevelDatGetShort(uint8_t *, Ent *);
    extern uint8_t D_8012E32C[];
    int32_t i;
    int32_t n = *(int16_t *)s;
    Ent e;

    for (i = 0; i < n; i++) {
        while (**(uint8_t **)(s + 4) == 254)
            (*(uint8_t **)(s + 4))++;
        iLevelDatGetShort(s, &e);
        { uint8_t c = **(uint8_t * volatile *)(s + 4); (*(uint8_t **)(s + 4))++; e.b = c; }
        D_8012E32C[e.b] = e.a;
    }
}
