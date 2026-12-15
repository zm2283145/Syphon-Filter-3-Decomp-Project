/* Localized PAL version of src/recovered/interface_update_markers.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* Adapted from SF2 src/recovered/sf2_interface_update_markers.c.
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
#else
#define MARKER_REGISTER(reg)
#define MARKER_KEEP(value) ((void)0)
#endif

/* Update marker visibility and blend the current player's flashing HUD colors. */
void iInterfaceUpdateMarkers(uint8_t *hud)
{
    typedef union {
        int32_t packed;
        uint8_t component[4];
    } Color;
    typedef struct {
        int32_t text, playerId;
        uint32_t firstPoly[6], secondPoly[6];
    } Marker;
    typedef struct Link {
        Marker *marker;
        struct Link *previous, *next;
    } Link;
    typedef struct {
        int32_t id;
        uint8_t pad004[244];
        void **camera;
        uint8_t pad0fc[692];
        uint8_t hidden;
    } Player;
    typedef struct {
        uint8_t pad000[28];
        void *display;
        Player *player;
        uint8_t pad024[4];
        int32_t active;
        uint8_t pad02c[(696 + PAL_HUD_SHIFT)];
        Link *markers;
        uint8_t pad2e8[2424];
        Color palette[3];
    } Interface;
    struct {
        Color flash, normal, spare[2], blend, unused1;
        Color savedSecondary, unused2, savedMain, unused3, savedAccent, unused4;
    } colors;
    extern void EGSDisplaySetupTransformWorldToScreen(char *);
    extern uint32_t TextIsStringShowing(uint32_t);
    extern void TextSetStringIntensity(uint32_t, uint8_t, uint8_t, uint8_t);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    Interface *interface = (Interface *)hud;
    Link *link;
    Link *next;
    Marker *marker;
    int32_t visible;
    register int32_t currentPlayer MARKER_REGISTER("$22");
    int32_t first;
    int32_t second;
    register uint8_t *colorOut MARKER_REGISTER("$21");
    register Color *palette MARKER_REGISTER("$20");
    int32_t weight;

#define BLEND_COLOR(last) do {                                         \
        register int32_t full MARKER_REGISTER("$10") = 256;            \
        register int32_t otherWeight MARKER_REGISTER("$9");            \
        uint8_t *out;                                                  \
        uint8_t *base;                                                 \
        uint8_t *from;                                                 \
        uint8_t *end;                                                  \
        otherWeight = full - weight;                                   \
        out = colorOut;                                                \
        from = colors.normal.component;                                \
        base = colors.flash.component;                                 \
        end = (last ? out : colorOut) + 3;                             \
        colors.blend.component[3] = 0;                                 \
        do {                                                           \
            register int32_t component MARKER_REGISTER("$2") = *base;  \
            register int32_t bright MARKER_REGISTER("$6");             \
            register int32_t ordinary MARKER_REGISTER("$11");          \
            bright = weight * component;                               \
            component = *from;                                         \
            ordinary = otherWeight * component;                        \
            ++base;                                                    \
            component = (bright + ordinary) >> 8;                      \
            MARKER_KEEP(component);                                    \
            *out++ = component;                                        \
            if ((int32_t)(uintptr_t)out >= (int32_t)(uintptr_t)end)    \
                break;                                                 \
            ++from;                                                    \
        } while (1);                                                   \
    } while (0)

    link = interface->markers;
    if (interface->player)
        EGSDisplaySetupTransformWorldToScreen(*interface->player->camera);
    if (!link)
        return;
    colorOut = colors.blend.component;
    while (link) {
        register int32_t markerOwner MARKER_REGISTER("$4");
        int32_t showing;
        marker = link->marker;
        showing = TextIsStringShowing(marker->text);
        markerOwner = marker->playerId;
        currentPlayer = markerOwner == interface->player->id;
        visible = showing;
        if (currentPlayer) {
            register int32_t color MARKER_REGISTER("$10");
            int32_t phase;
            if (!visible)
                goto fade;
            palette = interface->palette;
            MARKER_KEEP(palette);
            color = 255;
            colors.flash.packed = color;
            color = interface->palette[1].packed;
            MARKER_KEEP(color);
            phase = gSystemTick[0];
            colors.savedSecondary.packed = color;
            colors.normal.packed = color;
            color = interface->palette[0].packed;
            colors.savedMain.packed = color;
            color = interface->palette[2].packed;
            colors.savedAccent.packed = color;
            weight = (rcos((uint32_t)phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = gSystemTick[0];
            color = 255;
            colors.flash.packed = color;
            color = colors.savedMain.packed;
            colors.normal.packed = color;
            first = colors.blend.packed;
            weight = (rcos((uint32_t)phase << 8) + 4096) >> 5;
            BLEND_COLOR(0);
            phase = gSystemTick[0];
            color = 255;
            colors.flash.packed = color;
            color = colors.savedAccent.packed;
            colors.normal.packed = color;
            second = colors.blend.packed;
            weight = (rcos((uint32_t)phase << 8) + 4096) >> 5;
            BLEND_COLOR(1);
            iInterfaceHUDColor((uint8_t *)interface, first, second, colors.blend.packed);
            color = colors.savedSecondary.packed;
            palette[1].packed = color;
            color = colors.savedMain.packed;
            palette[0].packed = color;
            color = colors.savedAccent.packed;
            palette[2].packed = color;
        }
        if (visible && interface->active >= 0) {
            if (!currentPlayer || interface->player->hidden)
                goto show;
        }
fade:
        TextSetStringIntensity(marker->text, 0, 0, 0);
        if (marker->firstPoly[0]) {
            register uint32_t *poly MARKER_REGISTER("$16") = marker->firstPoly;
            MARKER_KEEP(poly);
            EGSDisplayDeletePoly((SfAddress)(uintptr_t)interface->display, (uint8_t *)poly);
            EGSDisplayDeletePoly((SfAddress)(uintptr_t)interface->display, (uint8_t *)marker->secondPoly);
        }
        next = link->next;
        if (!visible) {
            if (currentPlayer) {
                iInterfaceHUDColor((uint8_t *)interface, interface->palette[1].packed,
                            interface->palette[0].packed, interface->palette[2].packed);
            }
            marker->playerId = 0;
            marker->text = -1;
            EGSListRemove((SfAddress *)&interface->markers, (SfListNode *)link);
        }
        link = next;
        continue;
show:
        TextSetStringIntensity(marker->text, 128, 128, 128);
        iInterfaceMoveMarker(interface, marker);
        link = link->next;
    }
#undef BLEND_COLOR
}

#undef MARKER_KEEP
#undef MARKER_REGISTER
