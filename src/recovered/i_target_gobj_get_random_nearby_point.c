#include "sf3/recovered.h"

/* iTargetGobjGetRandomNearbyPoint: SYPHON.MAP name (SF2 claude/sf2-match-main d406acf twin, opcode shape identical;
 * ported unchanged, claude match-main round 9). counts the gobj's face-node list (+0x08 -> +0x28, next at +4), starts
 * at a random node and, when a reference position is given, walks the ring (wrapping to the head) until it finds an
 * active face (tagged pointer +0x0C: untagged, flag byte at -1 for quads (count 4) or -12 otherwise without bit 0x40,
 * and a nonzero word at -4) whose first vertex is not in front of the position along the face normal; otherwise the
 * start node is used. On success writes a random point inside the face (vertex 0 plus each further vertex offset
 * scaled by rand() & 0xFFF, y negated) and the face normal (y negated); returns the found flag. Fresh C */
int32_t iTargetGobjGetRandomNearbyPoint(uint8_t *gobj, int32_t *pos, int32_t *out, int32_t *normal)
{
    typedef struct { int32_t x, y, z, pad; } SfRnVec;
    typedef struct { uint8_t pad_0[4]; uint8_t *tag; int16_t *normal; uint8_t pad_c[8]; int32_t count; int16_t *verts[1]; } SfRnFace;
    typedef struct SfRnNode { uint8_t pad_0[4]; struct SfRnNode *next; SfRnFace face; } SfRnNode;
    SfRnVec r;
    SfRnVec d;
    SfRnNode *p;
    SfRnNode *best;
    SfRnFace *f;
    int32_t i;
    int32_t k;
    int32_t s;
    uint8_t found;

    i = 0;
    for (p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40); p != 0; p = p->next)
        i++;
    if (i == 0)
        return 0;
    k = rand() % i;
    p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40);
    for (i = 0; i < k; p = p->next)
        i++;
    best = p;
    if (pos != 0) {
        found = 0;
        do {
            uint8_t *t = p->face.tag;
            int32_t active;

            SfRnFace *ff = &p->face;
            if (((uint32_t)t & 3) != 0 || (*(ff->count == 4 ? t - 1 : t - 12) & 0x40))
                active = 0;
            else
                active = *(uint32_t *)(t - 4) & 0x7fffffff;
            if (active) {
                int16_t *v = ff->verts[0];
                int16_t *nm = ff->normal;

                d.x = v[0] - pos[0];
                d.y = -v[1] - pos[1];
                d.z = v[2] - pos[2];
                if (nm[0] * d.x - nm[1] * d.y + nm[2] * d.z <= 0) {
                    found = 1;
                    best = p;
                }
            }
            p = p->next;
            if (p == 0)
                p = *(SfRnNode **)(*(uint8_t **)(gobj + 8) + 40);
        } while (!found && p != 0 && p != best);
    } else {
        found = 1;
    }
    if (found == 1) {
        out[0] = best->face.verts[0][0];
        out[1] = best->face.verts[0][1];
        out[2] = best->face.verts[0][2];
        f = &best->face;
        for (i = 1; i < f->count; i++) {
            r.x = f->verts[i][0] - out[0];
            r.y = f->verts[i][1] - out[1];
            r.z = f->verts[i][2] - out[2];
            s = rand() & 0xfff;
            r.x = EGSMathFIXMul(r.x, s);
            r.y = EGSMathFIXMul(r.y, s);
            r.z = EGSMathFIXMul(r.z, s);
            out[0] += r.x;
            out[1] += r.y;
            out[2] += r.z;
        }
        out[1] = -out[1];
        normal[0] = f->normal[0];
        normal[1] = -f->normal[1];
        normal[2] = f->normal[2];
    }
    return found;
}
