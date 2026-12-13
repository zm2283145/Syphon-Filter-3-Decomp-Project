#include <stdint.h>

/* SF3 MAIN 0x800C1A58 (1020 bytes). iEGSLensFlareCalculatePositionsAndRegisterInDisplay: SF3 linker
 * symbol of EGSLensFlareUpdateCamera. For each of the four flare rings, positions every lens-flare quad
 * of the three display sets from the screen projection of its candidate light, colours it by the light's
 * power, and adds or removes the quad from the display. Fresh C from the SF3 disassembly; no SF1/SF2 source.
 * The quad slot is addressed as a byte offset (set + (i << 2)): retail adds the shifted ring index after
 * the set pointer, which an i * 4 / prim[i] index does not reproduce.
 * Whole function rebuilds byte-exact against SF3 retail; copilot sweep round 17. */

typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
typedef struct { int16_t vx, vy, vz, pad; } SVECTOR;

typedef struct {
    int32_t used;
    int32_t w4;
    int32_t w8;
    int32_t rgbc;
    int32_t xy0;
    int32_t uv0;
    int32_t xy1;
    int32_t uv1;
    int32_t xy2;
    int32_t uv2;
    int32_t xy3;
    int32_t uv3;
} FlarePrim;

typedef struct {
    FlarePrim *prim[4];
    uint8_t pad[0x310 - 0x10];
} FlareSet;

typedef struct {
    int32_t hdr;
    FlareSet set[3];
} FlareSets;

typedef struct {
    int32_t n;
    SVECTOR q[4][4];
} FlareRing;

typedef struct {
    uint8_t pad0[0x14];
    int32_t x, y, z;
} FlareModel;

typedef struct {
    FlareModel *model;
    uint16_t pad4;
    uint16_t power;
} FlareSrc;

typedef struct FlareNode {
    FlareSrc *src;
    int32_t w4;
    struct FlareNode *next;
} FlareNode;

typedef struct {
    int32_t w0;
    uint16_t len;
    uint8_t pad6[0x1D4 - 6];
    FlareSets *sets;
} FlareObj;

extern int32_t D_80119884[4];
extern int32_t D_801198B4[4];
extern FlareRing D_801198C4[4];
extern int32_t D_801411C0[4];
extern int32_t D_801411D0[4];

void func_800F3B10();
void EGSDisplaySetupTransformWorldToScreen(FlareObj *);
void func_80102FD4(int32_t);
void EGSDisplayTransformWorldToScreen(VECTOR *, VECTOR *);
void EGSDisplayAddPoly(FlareObj *, FlarePrim *);
void EGSDisplayDeletePoly(FlareObj *, FlarePrim *);
void func_800F3BB4(void);
int abs(int);

void iEGSLensFlareCalculatePositionsAndRegisterInDisplay(FlareObj *obj, FlareNode *list)
{
    FlareSet *sets;
    int32_t len;
    int32_t i;
    int32_t d;
    int32_t cnt;
    SVECTOR *q;
    int32_t color;
    VECTOR in;
    VECTOR out;
    int32_t j, k;
    FlareNode *node;
    FlarePrim *first;
    FlarePrim *prim;
    SVECTOR *v;
    FlareModel *m;
    FlareSrc *s;
    int32_t a;
    uint8_t vis;
    int32_t t;

    sets = obj->sets->set;
    len = obj->len;
    func_800F3B10();
    EGSDisplaySetupTransformWorldToScreen(obj);
    for (i = 0; i < 4; i++) {
        t = D_80119884[i] * len / 4096;
        cnt = D_801198C4[i].n;
        q = D_801198C4[i].q[0];
        d = len + t;
        if (list != 0)
            func_80102FD4(abs(d));
        node = list;
        for (j = 0; j < 3; j++) {
            first = *(FlarePrim **)((uint8_t *)(sets + j) + (i << 2));
            if (node != 0) {
                s = node->src;
                m = s->model;
                in.vx = m->x;
                in.vy = m->y;
                in.vz = m->z;
                in.vy = -in.vy;
                EGSDisplayTransformWorldToScreen(&in, &out);
                if (d < 0) {
                    out.vx = -out.vx;
                    out.vy = -out.vy;
                    out.vz = -out.vz;
                }
                a = s->power * D_801198B4[i] / 4096;
                a = a * 255 / 4096;
                color = (a << 16) + (a << 8) + a;
                vis = 0;
                if ((out.vx < 0 ? -out.vx : out.vx) < D_801411C0[i] &&
                    (out.vy < 0 ? -out.vy : out.vy) < D_801411D0[i])
                    vis = a != 0;
                v = q;
                for (k = 0; k < cnt; k++) {
                    if (vis) {
                        first[k].xy0 = ((-out.vy + q[k * 4 + 0].vy) << 16) + (out.vx + q[k * 4 + 0].vx);
                        first[k].xy1 = ((-out.vy + q[k * 4 + 1].vy) << 16) + (out.vx + q[k * 4 + 1].vx);
                        first[k].xy2 = ((-out.vy + q[k * 4 + 2].vy) << 16) + (out.vx + q[k * 4 + 2].vx);
                        first[k].xy3 = ((-out.vy + q[k * 4 + 3].vy) << 16) + (out.vx + q[k * 4 + 3].vx);
                        first[k].rgbc = (first[k].rgbc & 0xFF000000) | color;
                        if (first[k].used == 0)
                            EGSDisplayAddPoly(obj, &first[k]);
                    } else if (first[k].used != 0) {
                        EGSDisplayDeletePoly(obj, &first[k]);
                    }
                }
                node = node->next;
            } else {
                for (k = 0; k < 4; k++) {
                    if (first[k].used != 0)
                        EGSDisplayDeletePoly(obj, &first[k]);
                }
            }
        }
    }
    func_800F3BB4();
}
