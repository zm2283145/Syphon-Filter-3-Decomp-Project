/* SF3 MAIN 0x800AB3CC (312 bytes). Steps each entry's RGB toward the fade target: one eighth of the
 * remaining difference per call, or one unit once the difference is below 8. */
#include <stdint.h>

typedef struct {
    uint8_t pad[4];
    uint8_t r, g, b;
    uint8_t pad2[9];
} FadeEntry;

typedef struct {
    FadeEntry *ents;
    uint8_t p[8];
    uint16_t n;
    uint8_t p2[2];
    uint8_t r, g, b;
} FadeState;

void sf_func_800AB3CC(FadeState *f)
{
    int32_t i;
    FadeEntry *e;
    int32_t dr, dg, db;

    for (i = 0, e = f->ents; i < f->n; i++, e++) {
        dr = f->r; dr -= e->r; dr /= 8;
        dg = f->g; dg -= e->g; dg /= 8;
        db = f->b; db -= e->b; db /= 8;
        if (dr != 0) e->r += dr;
        else if (e->r < f->r) e->r++;
        else if (e->r > f->r) e->r--;
        if (dg != 0) e->g += dg;
        else if (e->g < f->g) e->g++;
        else if (e->g > f->g) e->g--;
        if (db != 0) e->b += db;
        else if (e->b < f->b) e->b++;
        else if (e->b > f->b) e->b--;
    }
}
