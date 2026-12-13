/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/face_list_transform_emd.c,
 * blob 43b54f7f2ee9e4e1f0a3e537b73b16d7748602fc.
 *
 * MIT License
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
typedef int32_t FacePointerInt;
#define SF_FACE_REG(reg) __asm__(reg)
#define SF_FACE_STORE_ORDER() __asm__ volatile("" : : : "memory")
#else
typedef intptr_t FacePointerInt;
#define SF_FACE_REG(reg)
#define SF_FACE_STORE_ORDER() ((void)0)
#endif

/* Transform the two face lists in model groups. A vertex marked 0x8000
 * already has an output entry for this group. Indices in the temporary
 * table are measured in four-byte words from the first input vertex. */
void iFacelistTransformEmdGameObjectFaces(uint8_t *obj)
{
    typedef struct {
        int16_t x, y, z, flags;
    } Vertex;
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        int16_t m[9], pad;
        int32_t t[3];
    } Matrix;
    typedef struct {
        uint8_t pad[11];
        uint8_t flags;
        Matrix *matrix;
        int32_t unknown;
        int16_t id;
    } Model;
    typedef struct Face {
        int32_t prev;
        struct Face *next;
        Model *model;
        int32_t texture;
        Vertex *normal;
        int16_t local[4];
        int32_t count;
        Vertex *vertices[0]; /* Variable-length tail. */
    } Face;
    enum { TAG_FROM_MODEL = offsetof(Face, local) + 3 * sizeof(int16_t) - offsetof(Face, model) };
    extern void PushMatrix(void), PopMatrix(void);
    extern void SetRotMatrix(Matrix *), SetTransMatrix(Matrix *);
    extern void RotTransSV(Vertex *, Vertex *, int32_t *);
    extern Vec *ApplyRotMatrix(Vertex *, Vec *);
    struct {
        Matrix m;
        int16_t indices[256];
    } work;
    int32_t flag[2];
    Vec rotated;
    uint8_t *base = *(uint8_t **)(obj + 8);
    Vertex *output = (Vertex *)(*(uint8_t **)(*(uint8_t **)(obj + 32) + 288) + 0x28fc);
    int32_t total;
    uint32_t pass;
    total = 0;
    PushMatrix();
    for (pass = 0; pass < 2; pass++) {
        uint8_t *list = pass ? **(uint8_t ***)(*(uint8_t **)(obj + 32) + 248) + 424 : base;
        Face **head = (Face **)(list + 40);
        Face *f = *head;
        Face *prev = 0;
        while (f) {
            Model *model = f->model;
            if (model) {
                Matrix *src = model->matrix;
                Vertex *start = f->vertices[0];
                int32_t first, used;
                int32_t k;
                Matrix *mat = &work.m;
                /* The two passes through the sign conversion are both
                 * present in retail, including the overwritten stores. */
                work.m.m[0] = src->m[0];
                work.m.m[1] = -src->m[1];
                work.m.m[2] = src->m[2];
                work.m.m[3] = -src->m[3];
                work.m.m[4] = src->m[4];
                work.m.m[5] = -src->m[5];
                work.m.m[6] = src->m[6];
                work.m.m[7] = -src->m[7];
                work.m.m[8] = src->m[8];
                work.m.t[0] = src->t[0];
                work.m.t[1] = -src->t[1];
                work.m.t[2] = src->t[2];
                work.m.m[1] = -work.m.m[1];
                work.m.m[3] = -work.m.m[3];
                work.m.m[5] = -work.m.m[5];
                work.m.m[7] = -work.m.m[7];
                work.m.t[1] = -work.m.t[1];
                SetRotMatrix(mat);
                SetTransMatrix(mat);
                first = total;
                used = 0;
                while (f->model == model) {
                    Model **slot = &f->model;
                    register int32_t count SF_FACE_REG("$23") = f->count;
                    Vertex *normal = f->normal;
                    Face *next = f->next;
                    Vertex **p;
                    Vertex **vertices = f->vertices;
                    if (count > 0) {
                        p = vertices;
                        do {
                            if (total >= 255)
                                goto done;
                            if (!((*p)->flags & 0x8000)) {
                                register Vertex *dest = output + total;
                                RotTransSV(*p, dest, flag);
                                work.indices[used] = (int32_t *)*p - (int32_t *)start;
                                used++;
                                output[total].flags = (*p)->flags;
                                (*p)->flags |= 0x8000;
                                *p = output + total++;
                            } else {
                                int32_t k;
                                for (k = 0; k < used; k++)
                                    if ((Vertex *)((int32_t *)start + work.indices[k]) == *p)
                                        break;
                                *p = output + (first + k);
                            }
                        } while ((FacePointerInt)++p < count * (FacePointerInt)sizeof(*p) + (FacePointerInt)vertices);
                    }
                    ApplyRotMatrix(normal, &rotated);
                    normal->x = rotated.x;
                    normal->y = rotated.y;
                    SF_FACE_STORE_ORDER();
                    normal->z = *(uint16_t *)&rotated.z;
                    normal->flags = 0;
                    (*(int16_t *)((uint8_t *)slot + TAG_FROM_MODEL)) =
                        ((*(int16_t *)((uint8_t *)slot + TAG_FROM_MODEL)) & 0xc00f) |
                        ((((model->id & 1023) + 1) & 1023) << 4);
                    {
                        register int16_t *tag = (int16_t *)((uint8_t *)slot + TAG_FROM_MODEL);
                        if (model->flags & 4) {
                            uint32_t *flagWords = (uint32_t *)tag;
                            int32_t bitIndex = 14;
                            int32_t wordIndex;
                            uint32_t bitMask;
                            uint32_t byteOffset = (uintptr_t)flagWords & 3;
                            if (byteOffset) {
                                bitIndex += byteOffset << 3;
                                flagWords = (uint32_t *)((uintptr_t)flagWords & ~(uintptr_t)3u);
                            }
                            wordIndex = bitIndex >> 5;
                            bitMask = 1u << (bitIndex & 0x1f);
                            flagWords[wordIndex] |= bitMask;
                        }
                    }
                    if (prev) {
                        prev->next = next;
                        f->next = *head;
                        *head = f;
                    } else
                        prev = f;
                    f = next;
                }
                /* Clear the temporary markers on the original vertices. */
                for (k = 0; k < used; k++) {
                    register int32_t offset = work.indices[k] * 4;
                    ((Vertex *)((uintptr_t)start + offset))->flags &= 0x7fff;
                }
            } else {
                prev = f;
                f = f->next;
            }
        }
    }
done:
    PopMatrix();
}
