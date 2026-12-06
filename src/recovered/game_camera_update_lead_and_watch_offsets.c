#include "sf3/recovered.h"

/* SF3 MAIN 0x80033700 (988 bytes). GameCameraUpdateLeadAndWatchOffsets: SF2 prototype SYPHON.MAP name (0x80032894,
 * unique best opcode-shape twin, ratio 0.945). Port of SF2 GameCameraUpdateLeadAndWatchOffsets (zm2283145/Syphon-
 * Filter-2-Decomp-Project branch claude/sf2-match-main fc8ad8e, src/recovered/sf2_claude_main_r11.c, SF2 0x80032C38,
 * 900 bytes) plus one SF3 statement: after the ledge/rider adjustments the offset y is lowered by 64 when the object's
 * tagged bit 36 is set (if (BIT_TEST(st->+16, 36)) off.y -= 64;). for the camera's tracked objects (switch over slot 0
 * = +220, slot 1 = +224; the loop runs one slot) whose frame is the lead or watch gobj: fetches the mode's default
 * lead or watch offset and, outside modes 8-10, without the object's tagged bit 36 and when not riding a type-1
 * vehicle, raises it near ledges (105 - (y - ledge) when the gap is under 234, using FriendlyGobjGetReferenceY for
 * vehicle riders) and lowers it by 32 in mode 7 for pad type 2 / tagged bit 20 (mode 15 for slot 0 riders); stores the
 * result into the target's lead (+116) or watch (+256) offset */
void GameCameraUpdateLeadAndWatchOffsets(uint8_t *cam)
{
    #define BIT_TEST(ptr, idx) ({ \
            uint32_t *bits_ = (uint32_t *)(ptr); \
            int32_t index_ = (idx); \
            int32_t word_; \
            uint32_t mask_; \
            uint32_t tag_ = (uint32_t)bits_ & 3; \
            if (tag_) { \
                index_ += tag_ << 3; \
                bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
            } \
            word_ = index_ >> 5; \
            mask_ = 1 << (index_ & 0x1f); \
            (bits_[word_] & mask_) != 0; \
        })
    struct v4 { int32_t x, y, z, w; };
    struct v4 pos;
    struct v4 off;
    int32_t i;
    int32_t d;
    int32_t mode;
    uint8_t *st = 0;
    uint8_t *lead = *(uint8_t **)(*(uint8_t **)(cam + 156) + 0);
    uint8_t *watch = *(uint8_t **)(*(uint8_t **)(cam + 156) + 140);
    uint8_t *frame;
    uint8_t *g;
    uint8_t *p;

    for (i = 0; i < 1; i++) {
        switch (i) {
        case 0:
            st = *(uint8_t **)(cam + 220);
            break;
        case 1:
            st = *(uint8_t **)(cam + 224);
            break;
        }
        if (st == 0)
            continue;
        frame = *(uint8_t **)(*(uint8_t **)(st + 8) + 12);
        if (frame != lead && frame != watch)
            continue;
        if (*(int32_t *)(st + 12) == 0)
            continue;
        if ((uint32_t)(st[38] - 1) >= 2)
            continue;
        if (frame == lead)
            GameCameraModeGetDefaultLeadOffset(cam, *(int32_t *)(cam + 308), &off);
        else
            GameCameraModeGetDefaultWatchOffset(cam, *(int32_t *)(cam + 308), &off);
        mode = *(int32_t *)(cam + 308);
        if (!((uint32_t)(mode - 8) < 2 || mode == 10) && !BIT_TEST(*(uint32_t **)(st + 16), 36) &&
            !(st != 0 && *(uint8_t **)(st + 12) != 0 && (p = *(uint8_t **)(*(uint8_t **)(st + 12) + 352)) != 0 && *p == 1)) {
            g = *(uint8_t **)(st + 12);
            if (*(int32_t *)(g + 260) & 0x400) {
                if (st == 0 || g == 0 || *(uint8_t **)(g + 352) == 0) {
                    int32_t h = *(int16_t *)(*(uint8_t **)(st + 12) + 262);
                    pos.x = *(int32_t *)(frame + 20);
                    pos.y = *(int32_t *)(frame + 24);
                    pos.z = *(int32_t *)(frame + 28);
                    pos.y = -pos.y;
                    d = pos.y - h;
                    if (d < 234)
                        off.y += 105 - d;
                    if (*(int32_t *)(cam + 308) == 7) {
                        uint8_t *pad = *(uint8_t **)(st + 16);
                        if (pad[12] == 2 || BIT_TEST(pad, 20))
                            off.y -= 32;
                    }
                } else {
                    pos.x = *(int32_t *)(frame + 20);
                    pos.y = *(int32_t *)(frame + 24);
                    pos.z = *(int32_t *)(frame + 28);
                    pos.y = -pos.y;
                    d = pos.y - FriendlyGobjGetReferenceY(st, 1);
                    if (i == 0 && *(int32_t *)(cam + 308) == 15)
                        off.y -= 32;
                    else if (d < 234)
                        off.y += 105 - d;
                }
            }
        }
        if (BIT_TEST(*(uint32_t **)(st + 16), 36))
            off.y -= 64;
        if (frame == lead)
            *(struct v4 *)(*(uint8_t **)(cam + 156) + 116) = off;
        else
            *(struct v4 *)(*(uint8_t **)(cam + 156) + 256) = off;
    }
}
