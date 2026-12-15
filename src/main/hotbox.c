/* SF3 unit: hotbox_init | HotboxInit */
#include "sf3/recovered.h"

/* HotboxInit: SYPHON.MAP name by position (SF2 0x800A2E64, same 224-byte size, between FlushStreamRequests and HotboxCallback). Walks the sector's rotated boxes: type-1 boxes with the high bit set start an NPC hotbox generator (NPCInitHotBoxGenerator), type-2 boxes have their relative data offset (+0x44) relocated to an absolute address. */

typedef struct SfHotboxRotBox {
    uint8_t type_00;
    uint8_t pad_01[67];
    int32_t data_44;
} SfHotboxRotBox;

extern void EGSDisplayGetSectorRotBoxList(int32_t sector, uint32_t *count, SfHotboxRotBox **list);
extern void NPCInitHotBoxGenerator(int32_t id);

void HotboxInit(int32_t sector)
{
    uint32_t count;
    SfHotboxRotBox *list;
    uint32_t i;

    EGSDisplayGetSectorRotBoxList(sector, &count, &list);
    for (i = 0; i < count; i++) {
        SfHotboxRotBox *box = &list[i];
        int32_t type = box->type_00;

        if (type == 1 && (box->data_44 & 0x80000000))
            NPCInitHotBoxGenerator(box->data_44 & 0x7FFFFFFF);
        if (type == 2 && !(box->data_44 & 0x80000000))
            box->data_44 = (int32_t)((uint8_t *)box + (box->data_44 + 68));
    }
}

/* SF3 unit: hotbox_callback | HotboxCallback */
#include "sf3/recovered.h"

/* HotboxCallback: SF2 SYPHON.MAP name (SF2 main c7c3889 src/recovered/sf2_hotbox_callback.c, blob 0fc32d62; opcode
 * shape identical in SF3). SF3 shifts (claude match-main round 11): the hot-box flag array pointer at player info +1400
 * (SF2 +1344) and the joystick record at +244 (SF2 +220); D_801223DC is the SF3 global SF2 calls D_8011F68C. Jump
 * table at 0x8010D8D0. No register variables, asm statements or volatile.
 */
int HotboxCallback(uint8_t **info, int kind, uint8_t *obj)
{
    extern uint8_t ready[] __asm__("gLevelReady");
    extern uint8_t gMissionFailed[], D_801223DC[];
    extern uint32_t *gbfHotboxOn;
    extern void CASRequestAction(int, int);
    extern void NPCEnableGenerator(int);
    extern void CollisionGobjSetLowCeilingBox(uint8_t *, void *);
    extern void JoystickSetCamtrollerModeFixedPosition(int, uint8_t, int, int, uint8_t);
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define H(p,n) (*(int16_t *)((p)+(n)))
#define FLAGS (*(uint32_t **)(PTR(obj,32)+1400))
    /* Fold the byte offset of an unaligned bit array into its bit index. */
#define BIT_SETUP(bits) \
    int index = id; \
    uint32_t *words = (bits); \
    uint32_t tag = (uintptr_t)words & 3; \
    int word; \
    uint32_t mask; \
    if (tag) { \
        index += tag << 3; \
        words = (uint32_t *)((uintptr_t)words & ~3u); \
    } \
    word = index >> 5; \
    mask = 1u << (index & 31)
#define TEST(bits) ({ BIT_SETUP(bits); (words[word] & mask) != 0; })
#define EVENT(n) SysPostMessage(1, 2, 65535, 65535, ((n) << 16) | (id & 65535), 0, 0, 0)
#define ACTION(n) CASRequestAction(H(obj,2), n)
    uint8_t *box;
    int id, type;
    uint8_t enter;

    if (!ready[0] || gMissionFailed[0] || H(PTR(obj,24),8) <= 0)
        return 0;
    box = *info;
    id = W(box,0) >> 20;
    type = W(box,0) & 255;
    enter = !TEST(FLAGS);
    if (TEST(gbfHotboxOn)) {
        if (type == 3) {
            if (!D_801223DC[0])
                SysPostMessage(12, 4, 666, H(obj,2), 0, 0, 0, 0);
        } else if ((type == 4 || type == 5) || (type == 6 || type == 7) ||
                   type == 9 || (type == 10 || type == 11)) {
            uint8_t *state = PTR(PTR(obj,12),344);
            uint8_t *data = PTR(PTR(obj,32),244);
            if (!enter) {
                EVENT(4);
                switch (type) {
                case 6:
                case 11:
                    if (!--state[408])
                        ACTION(122);
                    if (type == 11) {
                        H(data,608) = 0;
                        H(data,610) = 0;
                        H(data,612) = 0;
                    }
                    break;
                case 7:
                    if (!--state[409])
                        ACTION(113);
                    break;
                case 4:
                    if (!--state[410])
                        ACTION(55);
                    break;
                case 5:
                    if (!--state[411])
                        ACTION(56);
                    break;
                case 9:
                    if (!--state[412])
                        W(PTR(obj,12),340) &= ~0x08000000;
                    break;
                case 10:
                    W(PTR(obj,12),340) &= ~0x10000000;
                    break;
                }
            } else {
                EVENT(3);
                switch (type) {
                case 6:
                case 11:
                    if (!state[408])
                        ACTION(108);
                    state[408]++;
                    if (type == 11) {
                        int32_t xyz[4];
                        xyz[0] = H(box,32);
                        xyz[1] = H(box,34);
                        xyz[2] = H(box,36);
                        H(data,608) = xyz[0];
                        H(data,610) = xyz[1];
                        H(data,612) = xyz[2];
                    }
                    break;
                case 7:
                    if (!state[409])
                        ACTION(112);
                    state[409]++;
                    break;
                case 4:
                    if (!state[410])
                        ACTION(53);
                    state[410]++;
                    break;
                case 5:
                    if (!state[411])
                        ACTION(54);
                    state[411]++;
                    break;
                case 9:
                    if (!state[412])
                        W(PTR(obj,12),340) |= 0x08000000;
                    state[412]++;
                    break;
                case 10:
                    W(PTR(obj,12),340) |= 0x10000000;
                    CollisionGobjSetLowCeilingBox(obj, box);
                    break;
                }
            }
        } else if (type == 2) {
            if (!enter) {
                EVENT(4);
                JoystickSetCamtrollerModeFixedPosition((int)(uintptr_t)obj, 0, W(box,68), 0, 1);
            } else {
                EVENT(3);
                JoystickSetCamtrollerModeFixedPosition((int)(uintptr_t)obj, 1, W(box,68), 0, 1);
            }
        } else if (type == 1) {
            if (!enter) {
                EVENT(4);
                if (W(box,68) >= 0)
                    SysPostMessage(17, 4, 65534, W(box,68), H(obj,2), (uintptr_t)box, 0, 0);
            } else {
                EVENT(3);
                if (W(box,68) < 0)
                    NPCEnableGenerator(W(box,68) & 0x7fffffff);
                else
                    SysPostMessage(16, 4, 65534, W(box,68), H(obj,2), (uintptr_t)box, 0, 0);
            }
        } else if (type == 8) {
            if (!enter)
                EVENT(4);
            else
                EVENT(3);
        }
    }
    if (enter) {
        if (TEST(gbfHotboxOn)) {
            BIT_SETUP(FLAGS);
            words[word] |= mask;
        }
    } else {
        BIT_SETUP(FLAGS);
        words[word] &= ~mask;
    }
    return 1;
#undef PTR
#undef W
#undef H
#undef FLAGS
#undef BIT_SETUP
#undef TEST
#undef EVENT
#undef ACTION
}

/* SF3 unit: hotbox_id_match_to_object_id | HotboxIDMatchToObjectID */
#include "sf3/recovered.h"

/* SF2 SYPHON.MAP identifies HotboxIDMatchToObjectID by its position after
 * HotboxCallback. SF3 searches the camera sector and its neighbours in
 * single player and scans cached sectors in multiplayer. */
typedef struct SfHotboxRotBox {
    uint32_t flags_00;
    uint8_t pad_04[0x40];
    int32_t object_44;
} SfHotboxRotBox;
typedef struct SfHotboxTerrSector {
    uint8_t *data_00;
    uint8_t pad_04[0x3C];
} SfHotboxTerrSector;

extern uint8_t *gLevData;
extern uint8_t gMultiPlayerFlag;
extern uint8_t **gPlayerCameraF8;
extern SfHotboxTerrSector *gTerrSector;
extern int32_t gTerrSectorCount;
extern void EGSDisplayGetSectorRotBoxList(uint8_t *sector, uint32_t *count, SfHotboxRotBox **list);
extern int32_t TerrainSectorIsCached(int32_t sector);

static inline uint8_t *hotboxSectorData(int32_t sector)
{
#ifdef SF_PS1_MATCHING
    uintptr_t offset = (uint32_t)sector << 6;
    register uintptr_t base __asm__("$3") = (uintptr_t)gTerrSector;
    base += offset;
    /* Retail keeps the completed sector address in v1 for the pointer load. */
    __asm__("" : "=r"(base) : "0"(base));
    return *(uint8_t **)base;
#else
    return gTerrSector[sector].data_00;
#endif
}

void HotboxIDMatchToObjectID(int32_t object, int32_t *out)
{
    uint8_t *neighbours;
    uint8_t *entry;
    int32_t sector;
    int32_t current;
    int32_t i;
    uint32_t j;
    uint32_t count;
    SfHotboxRotBox *box;
    uint32_t flags;

    i = 0;
    neighbours = gLevData + 108;
    *out = -1;
    if (!gMultiPlayerFlag) {
        current = *(int16_t *)(*gPlayerCameraF8 + 416);
    } else {
        current = -1;
    }
    if (current != -1) {
        entry = (uint8_t *)(current * 16 + (uintptr_t)neighbours) + 36;
        do {
            sector = entry[i];
            if (sector != -1) {
                if (sector == 255 || i == 14) {
                    sector = *(int16_t *)(*gPlayerCameraF8 + 416);
                }
                if (sector != 254) {
                    EGSDisplayGetSectorRotBoxList(hotboxSectorData(sector), &count, &box);
                    for (j = 0; j < count; j++) {
                        flags = box[j].flags_00;
                        if ((flags & 0xFF) == 1 && box[j].object_44 == object) {
                            *out = (int32_t)flags >> 20;
                            return;
                        }
                    }
                }
            }
            i++;
        } while (sector != *(int16_t *)(*gPlayerCameraF8 + 416));
        return;
    }
    for (i = 0; i < gTerrSectorCount; i++) {
        if (TerrainSectorIsCached(i)) {
            EGSDisplayGetSectorRotBoxList(hotboxSectorData(i), &count, &box);
            for (j = 0; j < count; j++) {
                flags = box[j].flags_00;
                if ((flags & 0xFF) == 1 && box[j].object_44 == object) {
                    *out = (int32_t)flags >> 20;
                    return;
                }
            }
        }
    }
}


/* SF3 unit: hotbox_add_to_queue | iHotboxAddToQueue */
#include "sf3/recovered.h"

/* iHotboxAddToQueue: name is a GUESS (SF3-only routine between HotboxIDMatchToObjectID and iHotboxFlushQueue; the SF2 prototype has no hotbox queue). Adds a hotbox event (hotbox, gobj id, gobj word 17, param) to gHotboxQueue unless the gobj id is already queued; the count saturates at 30 (the last slot is overwritten). */

typedef struct SfHotboxQueueEntry {
    int32_t hotbox_00;
    int32_t id_04;
    int32_t data_08;
    int32_t param_0c;
} SfHotboxQueueEntry;

extern int32_t gHotboxQueueCount;
extern SfHotboxQueueEntry gHotboxQueue[];

void iHotboxAddToQueue(int32_t hotbox, int32_t *gobj, int32_t param)
{
    SfHotboxQueueEntry *entry = &gHotboxQueue[gHotboxQueueCount];
    SfHotboxQueueEntry *p = gHotboxQueue;
    int32_t i;

    for (i = 0; i < gHotboxQueueCount; i++) {
        if (p[i].id_04 == gobj[0])
            return;
    }
    if (gHotboxQueueCount < 30)
        gHotboxQueueCount++;
    entry->hotbox_00 = hotbox;
    entry->id_04 = gobj[0];
    entry->data_08 = gobj[17];
    entry->param_0c = param;
}

/* SF3 unit: hotbox_queue | iHotboxFlushQueue */
#include "sf3/recovered.h"

/* iHotboxFlushQueue: GUESSED name (SF3-only, no SYPHON.MAP counterpart; calls HotboxCallback 0x800A76AC). Bit test written as the shared statement-expression BIT_ARRAY_TEST macro. */

/* GUESSED names: two SF3-only hotbox helpers between FlushStreamRequests' module and iMaybeTextUpdate (no SYPHON.MAP
 * counterparts). iHotboxQueueEvent (0x800A80B8, not yet matched) appends (tag, object id, object +0x44, gobj) to a 30-entry queue
 * unless the object id is already queued; iHotboxFlushQueue replays each queued entry through HotboxCallback (message 4) unless
 * the tag is set and the gobj's bit array (+0x578 of its +0x20 block) has the id's bit (id >> 20) set. */
typedef struct SfHotboxQueueEntry {
    int32_t *tag_00;
    int32_t id_04;
    int32_t data_08;
    uint8_t *gobj_0c;
} SfHotboxQueueEntry;

extern int32_t gHotboxQueueCount;
extern SfHotboxQueueEntry gHotboxQueue[];

typedef struct SfHotboxEventData {
    int32_t id_00;
    uint8_t pad_04[64];
    int32_t data_44;
} SfHotboxEventData;
typedef struct SfHotboxMessage {
    SfHotboxEventData *data_00;
    int32_t pad_04;
    uint8_t flag_08;
    uint8_t pad_09[15];
} SfHotboxMessage;

extern void HotboxCallback(SfHotboxMessage *message, int32_t type, uint8_t *gobj);

#define BIT_ARRAY_TEST(ptr, idx) ({ \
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

void iHotboxFlushQueue(void)
{
    SfHotboxMessage message;
    SfHotboxEventData data;
    int32_t i;

    for (i = 0; i < gHotboxQueueCount; i++) {
        SfHotboxQueueEntry *entry = &gHotboxQueue[i];
        uint32_t *bits = *(uint32_t **)(*(uint8_t **)(entry->gobj_0c + 32) + 1400);
        int32_t tagged = *entry->tag_00;
        int32_t id = entry->id_04;
        int32_t bit;

        data.id_00 = id;
        bit = id >> 20;
        data.data_44 = entry->data_08;
        if (tagged == 0 || !BIT_ARRAY_TEST(bits, bit)) {
            message.data_00 = &data;
            message.flag_08 = 1;
            HotboxCallback(&message, 4, entry->gobj_0c);
        }
    }
    gHotboxQueueCount = 0;
}
/* SF3 unit: text_maybe_update | iMaybeTextUpdate */
#include "sf3/recovered.h"

void iMaybeTextUpdate(void)
{
    uint32_t paused = (uint8_t)SysIsPaused();
    if ((gSystemTick[0] + 1u < mNextUpdate && paused == 0) ||
        mNextUpdate < gSystemTick[0]) {
        if (mNextUpdate != 0xffffffffu)
            EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)sf3_text_update_entry,
                                     0, 0);
        SysPostMessage(29, 4, 0xfffe, 0xfffe, 0, 0, 0, 0);
        mNextUpdate = gSystemTick[0] + 1u;
    }
}

/* SF3 unit: text_get_string | iGetString */
#include "sf3/recovered.h"

SfTextStringView *iGetString(uint32_t id)
{
    int32_t index = id & 0xff;
    SfTextStringView *string = &mStringCache[index];

    if ((id >> 8) != string->unknown_15[0]) {
        return NULL;
    }
    return index < 64 ? string : NULL;
}


/* SF3 unit: text_place_string | iPlaceString */
#include "sf3/recovered.h"

void iPlaceString(SfTextStringView *string)
{
    SfTextGlyphView *first = (SfTextGlyphView *)(uintptr_t)string->glyphs;
    SfTextGlyphView *last = first;
    while ((SfAddress)(uintptr_t)first <
           string->glyphs + ((uint32_t)string->count << 4)) {
        int32_t delta;
        while ((last + 1)->x > last->x &&
               last < (SfTextGlyphView *)(uintptr_t)string->glyphs +
                      (string->count - 1))
            ++last;
        if (string->flags & 0x40)
            delta = string->anchor_x - (last->x + last->width);
        else if (string->flags & 8)
            delta = string->anchor_x -
                ((last->x + last->width - first->x) / 2 + first->x);
        else
            delta = string->anchor_x - first->x;
        if (delta != 0) {
            while ((SfAddress)(uintptr_t)first <= (SfAddress)(uintptr_t)last) {
                first->x += delta;
                ++first;
            }
        } else
            first = last + 1;
        ++last;
    }
}

/* SF3 unit: translate_string | iTranslateString */
#include "sf3/recovered.h"

void iTranslateString(uint8_t *node, int32_t dx, int32_t dy)
{
    /* Retail reserves eight stack bytes; the original local is unknown. */
    volatile uint8_t frame[8];
    /* Register bindings reproduce observed allocation, not source names. */
    register uint8_t *cursor __asm__("$8") = node;
    while (cursor) {
        int32_t count = *(const uint16_t *)(cursor + 0x0c);
        int32_t i = 0;
        if (count > 0) {
            do {
                register uint32_t offset __asm__("$4") = (uint32_t)i << 4;
                {
                    register uint8_t *sprite __asm__("$3") = (uint8_t *)(uintptr_t)
                                              (offset + *(const SfAddress *)cursor);
                    *(uint16_t *)(sprite + 8) += dx;
                }
                {
                    register uint8_t *sprite __asm__("$4") = (uint8_t *)(uintptr_t)
                                              (offset + *(const SfAddress *)cursor);
                    *(uint16_t *)(sprite + 10) += dy;
                }
                ++i;
            } while (i < *(const uint16_t *)(cursor + 0x0c));
        }
        cursor = (uint8_t *)(uintptr_t)
                 *(const SfAddress *)(cursor + 0x18);
    }
}

/* SF3 unit: text_move_string | iMoveString */
#include "sf3/recovered.h"

void iMoveString(SfTextStringView *string, int32_t x, int32_t y)
{
    SfTextGlyphView *first = (SfTextGlyphView *)(uintptr_t)string->glyphs;
    uint32_t delta;
    string->anchor_x = (int16_t)x;
    delta = (uint32_t)y - (uint32_t)(int32_t)first->y;
    iPlaceString(string);
    if (string->count != 0)
        iTranslateString((uint8_t *)string, 0, (int32_t)delta);
    else
        ((SfTextGlyphView *)(uintptr_t)string->glyphs)->y = (int16_t)y;
}

/* SF3 unit: collision_gobj2_hot_boxes | iCollisionGobj2HotBoxes */
#include "sf3/recovered.h"

/* iCollisionGobj2HotBoxes: SYPHON.MAP name (SF2 counterpart after iTextGetButton, 360 B there; same CobjHandleHotBoxXZ / CobjHandleHotBox handler records and CobjLoop call). Builds the two-handler hotbox query (XZ range 9600, box range 2560) at the gobj position raised by FriendlyGobjGetReferenceY + 105 for player 0/1/-1. Callee names FriendlyGobjGetReferenceY (0x800AC2C4) and CobjLoop (0x8009A4AC) follow the SF2 MAP by position. */

typedef struct SfHbVec {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t pad;
} SfHbVec;

typedef struct SfHbHandler {
    void *callback_00;
    int32_t pad_04;
    SfHbVec pos_08;
    uint8_t *gobj_18;
    int32_t range_1c;
    int32_t player_20;
    uint8_t pad_24[140 - 0x24];
} SfHbHandler;

typedef struct SfHbLoop {
    uint16_t sector_00;
    int32_t mode_04;
    uint8_t flag_08;
    SfHbHandler handler[2];
} SfHbLoop;

typedef struct SfPlayerHotboxView {
    uint8_t pad_000[0xF8];
    uint8_t **sector_f8;
    uint8_t pad_0fc[0x594 - 0xFC];
} SfPlayerHotboxView;

extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
extern SfPlayerHotboxView gPlayerHotboxInfo[] __asm__("gPlayerInfo");
extern int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, int32_t mode);
extern int32_t CobjHandleHotBoxXZ();
extern int32_t CobjHandleHotBox();
extern void CobjLoop(SfHbLoop *loop);

int32_t iCollisionGobj2HotBoxes(uint8_t *gobj)
{
    SfHbVec pos;
    SfHbLoop loop;
    int32_t player;
    SfHbLoop *lp = &loop;

    if (gobj != gPlayerInfo) {
        player = -1;
        if (gobj == gPlayer2Gobj[0]) {
            player = 1;
        }
    } else {
        player = 0;
    }
    pos = **(SfHbVec **)(gobj + 12);
    pos.y = FriendlyGobjGetReferenceY(gobj, 1) + 105;
    loop.sector_00 = *(uint16_t *)(*gPlayerHotboxInfo[player].sector_f8 + 416);
    loop.mode_04 = 4;
    loop.flag_08 = 0;
    loop.handler[0].callback_00 = CobjHandleHotBoxXZ;
    loop.handler[0].pos_08 = pos;
    loop.handler[0].gobj_18 = gobj;
    loop.handler[0].range_1c = 9600;
    loop.handler[0].player_20 = player;
    loop.handler[1].callback_00 = CobjHandleHotBox;
    loop.handler[1].pos_08 = pos;
    loop.handler[1].gobj_18 = gobj;
    loop.handler[1].range_1c = 2560;
    CobjLoop(lp);
    return 0;
}
/* SF3 unit: i_collision_gobj_get_face_below | iCollisionGobjGetFaceBelow */
#include "sf3/recovered.h"

/* iCollisionGobjGetFaceBelow (SYPHON.MAP name by position: SF2 prototype 0x800A3D18, same 904-byte size and the
 * EGSGeometryINT_PointProjectOnFacePlaneAlongY call). Finds the walkable face under a gobj: takes the collision
 * position plus the detector offset (raised by the detector height), walks the gobj's face list and, for each
 * face facing up (normal y >= 2048) with a vertex no more than 83 above the point and whose XZ outline contains the
 * point, projects the point on the face plane; keeps the closest face whose plane lies at most 83 above. Returns 1
 * when one was found (face, plane height and distance through the out pointers) and stores the height at
 * coll+0x106. Local and helper names are authored. */

typedef struct { int32_t vx, vy, vz, pad; } SfBelowVector;
typedef struct { int32_t count; SfBelowVector v[5]; } SfBelowPoly;

extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(SfBelowVector *point, SfBelowPoly *poly, int32_t *y);

static inline uint8_t iBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

static inline uint8_t iFaceHasVertexBelow(int16_t **verts, int32_t count, int32_t limit)
{
    uint8_t below = 0;

    if (verts[0][1] <= limit || verts[1][1] <= limit || verts[2][1] <= limit || (count == 4 && verts[3][1] <= limit))
        below = 1;
    return below;
}

static inline uint8_t iPointInPolyXZ(SfBelowVector *p, SfBelowPoly *poly)
{
    uint32_t result;
    SfBelowVector *v = poly->v;
    int32_t i;
    int32_t next;
    int32_t n = poly->count;

    for (i = 0; i < n; i++) {
        int32_t ax, az;

        next = i + 1;
        if (next == n)
            next = 0;
        ax = v[i].vx;
        az = v[i].vz;
        if ((az - v[next].vz) * (p->vx - ax) + (v[next].vx - ax) * (p->vz - az) > 0) {
            result = 0;
            goto done;
        }
    }
    result = 1;
done:
#ifdef SF_PS1_MATCHING
    /* Keep the polygon test result live separately from its byte mask. */
    __asm__("" : "=&r"(result) : "0"(result) : "$2");
#endif
    return result;
}

int32_t iCollisionGobjGetFaceBelow(uint8_t *gobj, uint8_t **faceOut, int32_t *yOut, int32_t *distOut)
{
    SfBelowVector pos;
    SfBelowPoly poly;
    int32_t y;
    uint8_t *coll;
    uint8_t *det;
    uint8_t *node;
    int32_t limit;
    int32_t found;
    int32_t i;
    int32_t d;
    SfBelowVector *pv;

    coll = *(uint8_t **)(gobj + 0xC);
    det = *(uint8_t **)(*(uint8_t **)(coll + 0x160) + 0x128);
    pos = *(SfBelowVector *)coll;
    pos.vx += *(int32_t *)(det + 0x30);
    pos.vy += *(int32_t *)(det + 0x34);
    found = 0;
    pos.vz += *(int32_t *)(det + 0x38);
    pos.vy -= *(int16_t *)(det + 0x14);
    *faceOut = 0;
    *distOut = 0x7FFFFFFF;
    *yOut = -32767;
    node = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x28);
    limit = pos.vy + 83;
    while (node) {
        uint8_t *face = node + 8;
        int32_t count = *(int32_t *)(node + 0x1C);
        int16_t **verts = (int16_t **)(node + 0x20);

        pv = poly.v;
        if (!(iBitArrayTest((uint32_t *)(node + 0x1A), 0) && (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2)) &&
            (*(int16_t **)(node + 0x10))[1] >= 2048 && iFaceHasVertexBelow(verts, count, limit)) {
            poly.count = count;
            for (i = 0; i < poly.count; i++) {
                pv[i].vx = verts[i][0];
                pv[i].vy = verts[i][1];
                pv[i].vz = verts[i][2];
            }
            if (iPointInPolyXZ(&pos, &poly)) {
                uint8_t ok = EGSGeometryINT_PointProjectOnFacePlaneAlongY(&pos, &poly, &y);

                d = pos.vy - y;
                if (ok && d >= -83 && d < *distOut) {
                    *faceOut = face;
                    found = 1;
                    *yOut = y;
                    *distOut = d;
                }
            }
        }
        node = *(uint8_t **)(node + 4);
    }
    *(int16_t *)(*(uint8_t **)(gobj + 0xC) + 0x106) = *yOut;
    return found;
}

/* SF3 unit: collision_gobj_update_in_air | iCollisionGobjUpdateInAir */
#include "sf3/recovered.h"

/* iCollisionGobjUpdateInAir: SYPHON.MAP name by position (SF2 prototype 0x800A40A0, 940 bytes, same callees). */

/* iCollisionGobjUpdateInAir (SYPHON.MAP name by position: SF2 prototype 0x800A40A0, 940 bytes, calls
 * iCollisionGobjGetFaceBelow, ShadowCalculateProjectionMatrix and ShadowCalculateProjectionMatrixTranslation).
 * Updates a gobj's airborne/sliding state: finds the face below, records it (0x800922D0), tags the gobj when the face
 * is of class 3, stores the face's first vertex and normal in the collision work block and recomputes its projection
 * matrix, then sets the sliding flag (0x20000) on steep ground or clears it once the gobj is off the ground.
 * Field names and the callee name CollisionGobjSetFaceDepthInfo (0x800922D0, SF3-only) are authored guesses. */

typedef struct SfAirVec { int32_t x, y, z, pad; } SfAirVec;
typedef struct SfAirShort { int16_t x, y, z; } SfAirShort;
typedef struct SfAirFace {
    uint8_t pad_00[8];
    SfAirShort *normal_08;
    uint8_t pad_0c[2];
    int16_t normal_y_0e;
    uint8_t pad_10[4];
    int32_t class_14;
    SfAirShort *vertex_18;
} SfAirFace;
typedef struct SfAirDetector { uint8_t type_00; } SfAirDetector;
typedef struct SfAirCollision {
    uint8_t pad_000[340];
    uint32_t flags_154;
    uint8_t *work_158;
    uint8_t pad_15c[4];
    SfAirDetector *detector_160;
} SfAirCollision;
typedef struct SfAirGobj {
    uint8_t pad_00[8];
    uint8_t *model_08;
    SfAirCollision *collision_0c;
    uint32_t *bits_10;
} SfAirGobj;

extern uint8_t iCollisionGobjGetFaceBelow(SfAirGobj *gobj, SfAirFace **face, int32_t *y, int32_t *dist);
extern void CollisionGobjSetFaceDepthInfo(SfAirGobj *gobj, SfAirFace *face);
extern int32_t ShadowCalculateProjectionMatrix(SfAirVec *normal, uint8_t *matrix);

void iCollisionGobjUpdateInAir(SfAirGobj *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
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
    SfAirVec unused; /* retail reserves an unused 16-byte slot at sp+16 */
    SfAirFace *face;
    int32_t y;
    int32_t dist;
    uint8_t onGround;
    int32_t valid;
    uint8_t *work;

    if (gobj == 0 || gobj->collision_0c == 0 || gobj->collision_0c->detector_160 == 0)
        return;
    if (gobj->collision_0c->detector_160->type_00 == 1) {
        gobj->collision_0c->flags_154 &= ~0x80;
        gobj->collision_0c->flags_154 &= ~0x20000;
    } else {
        if (gobj->collision_0c->flags_154 & 2)
            gobj->collision_0c->flags_154 &= ~0x80;
        if (gobj->collision_0c->flags_154 & 0x40000)
            gobj->collision_0c->flags_154 &= ~0x20000;
    }
    onGround = iCollisionGobjGetFaceBelow(gobj, &face, &y, &dist);
    CollisionGobjSetFaceDepthInfo(gobj, face);
    if (face && face->class_14 == 3)
        gobj->model_08[11] |= 0x80;
    else
        gobj->model_08[11] &= 0x7F;
    {
    SfAirVec end;
    SfAirVec normal;
    uint8_t *w;

    work = gobj->collision_0c->work_158;
    if (face && !BIT_ARRAY_TEST(gobj->bits_10, 36)) {
        SfAirShort *v = face->vertex_18;
        SfAirShort *n = face->normal_08;

        end.x = v->x;
        end.y = v->y;
        end.z = v->z;
        normal.x = n->x;
        normal.y = n->y;
        normal.z = n->z;
        valid = ShadowCalculateProjectionMatrix(&normal, work + 372);
        ShadowCalculateProjectionMatrixTranslation((uint8_t *)gobj, work + 372);
    } else {
        valid = 0;
        end.x = 0;
        end.y = 0;
        end.z = 0;
        normal.x = 0;
        normal.y = 0;
        normal.z = 0;
    }
    w = gobj->collision_0c->work_158;
    *(SfAirVec *)(w + 120) = end;
    *(SfAirVec *)(w + 136) = normal;
    }
    ((struct { uint32_t low : 1; uint32_t valid : 1; uint32_t high : 30; } *)(work + 64))->valid = valid;
    if (((onGround && dist < 65 && face->normal_y_0e < 2896) || (gobj->collision_0c->flags_154 & 2)) &&
        gobj->collision_0c->detector_160->type_00 != 1 && !(gobj->collision_0c->flags_154 & 0x40000)) {
        gobj->collision_0c->flags_154 &= ~0x80;
        gobj->collision_0c->flags_154 |= 0x20000;
    } else if ((!onGround || dist >= 65) && gobj->collision_0c->detector_160->type_00 != 1 &&
               !(gobj->collision_0c->flags_154 & 2)) {
        gobj->collision_0c->flags_154 |= 0x80;
        gobj->collision_0c->flags_154 &= ~0x20000;
    }
#undef BIT_ARRAY_TEST
}
/* SF3 unit: friendly_gobj_get_reference_y | FriendlyGobjGetReferenceY */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800AC2C4 (900 bytes). FriendlyGobjGetReferenceY: SF2 prototype SYPHON.MAP name (0x800A444C, opcode-shape
 * ratio 0.989, unique best). Own SF3 reconstruction from the retail code. Returns a reference height for a friendly
 * gobj: for type-8 objects in states 1-2 with an active animation (+0x28 flag 0x400000) whose target record (+0x160 of
 * the sub-object, kind 1) has a bone index 8 or 2, the negated bone y minus 209; otherwise the larger of two
 * (identical, as in retail) reads of bone 8's negated y minus 209. For other types it takes the sub-object point
 * (+0x108..+0x10C, y minus 6) and the floor (+0x106): unless no bit-array flag 12/15/23 is set, the type is not 4/10,
 * the sub-object flag 0x80 is clear, the floor is valid and within 64 units and there is no kind-1 target record, it
 * returns the point y (flag set) or the sub-object position y minus 105; else it returns the floor. BIT_TEST is the
 * bit-array macro used by the published GameCameraUpdateLeadAndWatchOffsets. */
typedef struct { int32_t x, y, z, pad; } SfRefVec;
int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t flag)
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
    SfRefVec a;
    SfRefVec b;
    SfRefVec c;
    uint8_t *info;
    uint8_t *st;
    uint8_t *anim;
    uint8_t **bones;
    uint8_t *bone;
    uint8_t *q;
    int32_t idx;
    int32_t type;
    int32_t floor;
    uint8_t *t;
    uint8_t *bone2;
    uint8_t *bone3;

    info = (gobj != 0 && *(uint8_t **)(gobj + 0xC) != 0 && *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) != 0) ? *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) : 0;
    type = (*(uint8_t **)(gobj + 0x10))[0xC];
    if (type == 8) {
        if ((uint8_t)(gobj[0x26] - 1) < 2) {
            anim = *(uint8_t **)(gobj + 8);
            if ((*(uint32_t *)(*(uint8_t **)(anim + 0x10) + 0x28) & 0x400000) && *(uint8_t **)(gobj + 0xC) != 0 &&
                !(anim[8] & 0x10) && (bones = *(uint8_t ***)(anim + 0x18)) != 0 && info != 0 && info[0] == 1 &&
                (q = *(uint8_t **)(info + 0x118)) != 0) {
                idx = (int8_t)q[0x31];
                if (idx == type || idx == 2) {
                    bone = bones[idx];
                    a.x = *(int32_t *)(bone + 0x14);
                    a.y = *(int32_t *)(bone + 0x18);
                    a.z = *(int32_t *)(bone + 0x1C);
                    a.y = -a.y;
                    return a.y - 209;
                }
            }
        }
        bone2 = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[8];
        b.x = *(int32_t *)(bone2 + 0x14);
        b.y = *(int32_t *)(bone2 + 0x18);
        b.z = *(int32_t *)(bone2 + 0x1C);
        b.y = -b.y;
        bone3 = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18))[8];
        c.x = *(int32_t *)(bone3 + 0x14);
        c.y = *(int32_t *)(bone3 + 0x18);
        c.z = *(int32_t *)(bone3 + 0x1C);
        c.y = -c.y;
        return (b.y >= c.y ? b.y : c.y) - 209;
    }
    t = *(uint8_t **)(gobj + 0xC);
    floor = *(int16_t *)(t + 0x106);
    a.x = *(int16_t *)(t + 0x108);
    a.y = *(int16_t *)(t + 0x10A);
    a.z = *(int16_t *)(t + 0x10C);
    a.y -= 6;
    st = *(uint8_t **)(gobj + 0x10);
    if (BIT_TEST(st, 12) || BIT_TEST(st, 15) || st[0xC] == 4 || st[0xC] == 10 || BIT_TEST(st, 23) ||
        (*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 0x80) || floor < -0x7FFE || a.y - floor > 0x40 ||
        (info != 0 && info[0] == 1)) {
        if (flag)
            return a.y;
        b = **(SfRefVec **)(gobj + 0xC);
        return b.y - 105;
    }
    return floor;
    #undef BIT_TEST
}

/* SF3 unit: friendly_gobj_update_after_collision | FriendlyGobjUpdateAfterCollision */
#include "sf3/recovered.h"

/* FriendlyGobjUpdateAfterCollision: name from the SF2 SYPHON.MAP counterpart (calls iCollisionGobj2HotBoxes then CollisionClearFakeFaces on the scratchpad stack; same size 76). Callee iCollisionGobj2HotBoxes named from the same MAP. Uses the shared SF_SCRATCHPAD_CALL macro pair (sf3/scratchpad.h). Compiled with gcc-2.7.2-psx. */
#include "sf3/scratchpad.h"

/* Clears the gobj's fake collision faces on the scratchpad stack (shared macro pair, sf3/scratchpad.h). */
void FriendlyGobjUpdateAfterCollision(uint8_t *gobj)
{
    extern void iCollisionGobj2HotBoxes(uint8_t *gobj);
    iCollisionGobj2HotBoxes(gobj);
    SF_SCRATCHPAD_CALL(CollisionClearFakeFaces(gobj));
    SF_LOAD_DELAY_NOP(); /* assembler-inserted load delay before the RA reload */
}
