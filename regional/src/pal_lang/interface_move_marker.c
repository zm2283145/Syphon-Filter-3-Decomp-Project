/* Localized PAL version of src/recovered/interface_move_marker.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* Adapted from SF2 src/recovered/interface_move_marker.c.
 *
 * MIT License
 *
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
#include "sf3/interface_markers.h"

#ifdef SF_PS1_MATCHING
#define MARKER_REGISTER(reg) __asm__(reg)
#define MARKER_KEEP(value) __asm__ ("" : "=r"(value) : "0"(value))
#define MARKER_STACK_WORD(word) __asm__ ("" : "=m"(word))
#else
#define MARKER_REGISTER(reg)
#define MARKER_KEEP(value) ((void)0)
#define MARKER_STACK_WORD(word) ((word) = 0)
#endif

/* Project an object marker, attach the two leader segments and clamp
 * the caption to the HUD. Layouts describe only the fields used here. */
void iInterfaceMoveMarker(void *hud, void *marker)
{
    typedef struct {
        int32_t x, y, z, pad;
    } V;
    typedef struct {
        int16_t rotation[9], pad;
        int32_t x, y, z;
    } Mat;
    typedef struct {
        void *first;
        uint8_t pad[8];
        Mat *frame;
        V *box;
        int32_t pad2;
        Mat **bones;
    } Anim;
    typedef struct {
        int16_t pad, id;
        int32_t ref;
        Anim *anim;
        uint8_t pad2[16];
        int32_t *flags;
        uint8_t pad3[6];
        uint8_t type;
    } Obj;
    typedef struct {
        int32_t id;
        Obj *object;
        uint32_t lines[12];
    } Marker;
    typedef struct {
        int32_t pad, x, y, left, top, right, bottom;
        void *display;
        uint8_t *player;
        uint8_t data[(3140 + PAL_HUD_SHIFT)];
        uint8_t r, g, b;
    } Hud;
    extern Obj *gPlayerInfo, *sf_gPlayer2Info;
    extern uint8_t *gameObjectsModelInfo;
    extern void TextSetStringIntensity(uint32_t, uint8_t, uint8_t, uint8_t);
    extern uint32_t TextStringRect(uint32_t, void *);
    extern uint32_t TextChangeStringDuration(uint32_t, uint32_t);
    extern void EGSDisplaySetupTransformWorldToScreen(char *);
    extern void EGSDisplayTransformWorldToScreen(int32_t *, int32_t *);
    extern void ObjectIDGetPosition(int16_t, int32_t *);
    extern void TextSetStringJustification(uint32_t, uint32_t);
    extern int32_t EGSDisplayAddPoly(uint8_t *, uint8_t *);
    extern void TextMoveString(uint32_t, int32_t, int32_t);
#define h ((Hud *)hud)
#define m ((Marker *)marker)
#define PACK(x, y) (((x) & 65535) | ((uint32_t)(-(y)) << 16))
    V a, b, c, label;
    Obj *obj = m->object;
    int32_t human = 0;
    int16_t *r;
    int32_t w, height;
    int32_t line, offset;
    uint32_t *p, *q;
    TextSetStringIntensity(m->id, h->r, h->g, h->b);
    r = (int16_t *)(uintptr_t)TextStringRect(m->id, NULL);
    w = r[2];
    height = r[3];
    /* Keep the two comparisons at the same source location for GCC 2.7. */
    {
        int isPlayer;
#define CHECK_PLAYERS()                               \
        if (obj == gPlayerInfo) {                     \
            isPlayer = 1;                             \
        } else {                                      \
            if (obj == sf_gPlayer2Info) {             \
                isPlayer = 1;                         \
                MARKER_KEEP(isPlayer);                \
            } else {                                  \
                isPlayer = 0;                         \
            }                                         \
        }
        CHECK_PLAYERS()
#undef CHECK_PLAYERS
        if (isPlayer)
            goto actor;
    }
    if (**(uint8_t **)(gameObjectsModelInfo + 20 * *(int32_t *)(gameObjectsInfo + obj->id * 76) + 4)) {
        if (obj->type == 2) {
            if (!(*obj->flags & 128)) {
                TextChangeStringDuration(m->id, 0);
                return;
            }
        actor:
            {
                Mat *frame = obj->anim->bones[14];
                b.x = frame->x;
                b.y = frame->y;
                b.z = frame->z;
                b.y = -b.y;
                frame = obj->anim->bones[0];
                a.x = frame->x;
                a.y = frame->y;
                a.z = frame->z;
                a.y = -a.y;
                a.x -= frame->rotation[1] / 128;
                a.y += frame->rotation[4] / 128;
                a.z -= frame->rotation[7] / 128;
                human = 1;
            }
        } else {
            Anim *anim = obj->anim;
            void *camera = **(void ***)(h->player + 248);
            V *box;
            Mat *frame;
            if (!anim->first) {
                m->lines[4] = m->lines[5] = 0x04000400;
                m->lines[10] = m->lines[11] = 0x04000400;
                return;
            }
            box = anim->box;
            a.x = b.x = (box[0].x + box[1].x) / 2;
            a.y = -box[0].y;
            b.y = -box[1].y;
            a.z = b.z = (box[0].z + box[1].z) / 2;
            EGSFrameTransformVector((uint32_t *)&a, (const SfFrame *)obj->anim->frame, NULL,
                                    (uint32_t *)&a);
            EGSFrameTransformVector((uint32_t *)&b, (const SfFrame *)obj->anim->frame, NULL,
                                    (uint32_t *)&b);
            EGSDisplaySetupTransformWorldToScreen(camera);
            frame = obj->anim->frame;
            c.x = frame->x;
            c.y = frame->y;
            c.z = frame->z;
            c.y = -c.y;
            a.x = c.x + a.x;
            a.y = c.y + a.y;
            a.z = c.z + a.z;
            b.x = c.x + b.x;
            b.y = c.y + b.y;
            b.z = c.z + b.z;
        }
        EGSDisplayTransformWorldToScreen(&a.x, &a.x);
        EGSDisplayTransformWorldToScreen(&b.x, &b.x);
    } else {
        ObjectIDGetPosition(obj->id, &a.x);
        EGSDisplayTransformWorldToScreen(&a.x, &a.x);
        b.x = a.x;
        b.y = a.y;
        b.z = a.z;
    }
    /* In retail the offscreen path reads this incoming stack word.
     * Host code uses zero for the offscreen horizontal offset. */
    MARKER_STACK_WORD(label.x);
    if (a.z > 0 || b.z > 0) {
        int32_t depth = b.z;
        if (depth < a.z)
            depth = a.z;
        a.z = b.z = depth;
        if (human) {
            c.x = a.x;
            c.y = a.y;
            c.z = a.z;
        } else {
            c.x = a.x + b.x;
            c.y = a.y + b.y;
            c.z = a.z + b.z;
            c.x /= 2;
            c.y /= 2;
            c.z /= 2;
        }
        label.y = c.y + 8;
        label.y = label.y > h->top ? label.y : h->top;
        label.y = label.y < h->bottom - 8 ? label.y : h->bottom - 8;
        {
            int32_t span = w + 8;
            if (h->right < c.x + span) {
                register int32_t space MARKER_REGISTER("$16");
                register int32_t start MARKER_REGISTER("$2") = c.x - 8;
                label.x = h->right;
                space = h->right - start;
                offset = 6 * space / (w + 16);
                if (offset < 0)
                    offset = 0;
                line = w * space / (w + 16);
                if (line < 0)
                    line = 0;
                line = h->right - line;
                TextSetStringJustification(m->id, 1);
            } else {
                TextSetStringJustification(m->id, -1);
                if (c.x + 8 < h->left)
                    label.x = h->left;
                else
                    label.x = c.x + 8;
                line = label.x;
                offset = 6;
            }
        }
        m->lines[3] = m->lines[9] = ((uint32_t)h->b << 16) | (h->g << 8) | h->r | 0x40000000;
        m->lines[4] = PACK(c.x, c.y);
        m->lines[5] = PACK(line, label.y);
        m->lines[10] = PACK(line + offset, label.y);
        {
            int32_t endX = line - 6;
            m->lines[11] = PACK(endX + offset, label.y);
        }
        p = m->lines;
        q = p + 6;
        if (!*p) {
            EGSDisplayAddPoly(h->display, (uint8_t *)p);
            EGSDisplayAddPoly(h->display, (uint8_t *)q);
        }
        label.y += height;
    } else {
        /* Retail leaves the horizontal coordinate in its stack slot
         * when moving the caption below the screen. */
        label.y = 300;
        p = m->lines;
        if (*p) {
            EGSDisplayDeletePoly((SfAddress)(uintptr_t)h->display, (uint8_t *)p);
            EGSDisplayDeletePoly((SfAddress)(uintptr_t)h->display, (uint8_t *)(p + 6));
        }
    }
    TextMoveString(m->id, (uint32_t)label.x + h->x, -label.y + h->y);
#undef PACK
#undef h
#undef m
}

#undef MARKER_STACK_WORD
#undef MARKER_KEEP
#undef MARKER_REGISTER
