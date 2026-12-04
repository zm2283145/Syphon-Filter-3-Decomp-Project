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