/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_lens_flare_init_camera.c,
 * blob 0252184ccb66abee01039d0ccf30d80dcc70d2d0.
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

struct SfFt4;
extern void EGSDisplayBuildPoly4FT(struct SfFt4 *, uint32_t, uint32_t, uint32_t,
                                   uint32_t, uint32_t, uint8_t *, int32_t);

/* US retail INIT +0xEA60. Each of the three packet groups holds four flares.
 * The piece count selects a single quad, a mirrored pair, or four quadrants. */
void EGSLensFlareInitCamera(uint8_t *camera, int32_t count, void *textures)
{
    typedef struct { int16_t x, y, z, pad; } Vertex;
    typedef struct { int32_t pieces; Vertex vertices[16]; } Params;
    typedef struct { uint8_t pad[20]; uint16_t width, height; uint8_t rest[20]; } Texture;
    typedef struct { int32_t tag; uint8_t pad[11], flags, rest[32]; } Packet;
    typedef struct { Packet *first[4]; Packet packets[16]; } Group;
    typedef struct { int32_t active; Group groups[3]; int32_t lights[30][3]; } State;
    extern int32_t mTextureListIndexes[], mSizeFractions[];
    extern int32_t lensFlareLimitX[], lensFlareLimitY[];
    extern Params mEGSLensFlareParams[];
    State *state = (State *)(uintptr_t)EGSMemMalloc(0xaa0);
    int i, j, k;
    Group *group;
    int (*lights)[3];

    *(State **)(camera + 0x1d4) = state;
    state->active = 0;
    lights = state->lights;
    for (i = 29; i >= 0; --i)
        lights[i][0] = 0;
    for (i = 0, group = state->groups; i < 3; ++i, ++group) {
        Packet **first;
        int offset;
        Packet *packet;

        for (j = 0, first = group->first, offset = 0, packet = group->packets;
             j < 4; ++first, ++j, offset += sizeof(Params)) {
            int tex = mTextureListIndexes[j];
            int n = ((Params *)((uint8_t *)mEGSLensFlareParams + offset))->pieces;
            Vertex *base = ((Params *)((uint8_t *)mEGSLensFlareParams + offset))->vertices;
            Packet *head;
            int w, h, x, y;
            Texture *texture;

            *first = packet;
            if (tex >= count)
                tex %= count;
            texture = &((Texture *)textures)[tex];
            w = texture->width * mSizeFractions[j] / 8192;
            h = texture->height * mSizeFractions[j] * 320 / (8192 * 384);
            x = w >> 1;
            y = h >> 1;
            lensFlareLimitX[j] = w / 8192 + (*(int16_t **)(camera + 12))[2] / 2;
            lensFlareLimitY[j] = h / 8192 + (*(int16_t **)(camera + 12))[3] / 2;

            head = packet;
            for (k = 0; k < n; ++k) {
                Packet *cur = &head[k];
                Vertex *v = base + k * 4;

                switch (n) {
                case 1:
                    v[0].x = -x; v[0].y = y;
                    v[1].x = x; v[1].y = y;
                    v[2].x = -x; v[2].y = -y;
                    v[3].x = x; v[3].y = -y;
                    break;
                case 2:
                    v[0].x = 0; v[0].y = h;
                    if (k) v[1].x = -w; else v[1].x = w;
                    v[1].y = h;
                    v[2].x = 0; v[2].y = -h;
                    if (k) v[3].x = -w; else v[3].x = w;
                    v[3].y = -h;
                    break;
                case 4:
                    v[0].x = 0; v[0].y = 0;
                    if (k != 0 && k != 2) v[1].x = -w; else v[1].x = w;
                    v[1].y = 0;
                    v[2].x = 0;
                    if (k == 0 || k == 1) v[2].y = -h; else v[2].y = h;
                    if (k != 0 && k != 2) v[3].x = -w; else v[3].x = w;
                    if (k == 0 || k == 1) v[3].y = -h; else v[3].y = h;
                    break;
                }
                EGSDisplayBuildPoly4FT((struct SfFt4 *)cur, 0, 0, 0, 0, 0,
                                       (uint8_t *)&((Texture *)textures)[tex], 1);
                cur->tag = 0;
                cur->flags |= 2;
                ++packet;
            }
        }
    }
}
