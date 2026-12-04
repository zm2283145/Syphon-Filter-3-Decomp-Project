#include "sf3/recovered.h"

/* iPickupObjectTakenMsg: SYPHON.MAP name (SF2 counterpart, same TextIsStringShowing/TextComputeChecksum/strlen/TextChangeStringDuration/TextRemoveString/InterfaceMessage sequence). Picks player 1, player 2 (multiplayer) or the shared record like PickupObjectSet; list of 41 message handles at record+1160 with checksums at +164. Index-first address (slot << 2) + list keeps retail's addu operand order. */

typedef struct SfTakenMsgList {
    int32_t string_00[41];
    uint8_t checksum_a4[41];
} SfTakenMsgList;

extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
extern uint8_t gOtherPlayerInfo[] __asm__("gPlayerCameraArray+0x3538");
extern int32_t TextIsStringShowing(int32_t string);
extern void TextChangeStringDuration(int32_t string, int32_t duration);
extern void TextRemoveString(int32_t string);
extern int32_t InterfaceMessage(int32_t a, const uint8_t *msg, int32_t b);
extern int32_t strlen(const uint8_t *s);

void iPickupObjectTakenMsg(int32_t id, const uint8_t *msg, int32_t slot)
{
    uint8_t *info;
    SfTakenMsgList *list;
    int32_t *entry;
    uint8_t show;

    if (id != *(int16_t *)(gPlayerInfo + 2)) {
        if (gMultiPlayerFlag) {
            info = gOtherPlayerInfo;
            if (id == *(int16_t *)(gPlayer2Gobj[0] + 2))
                info = gOtherPlayerInfo + 2856;
        } else {
            info = gOtherPlayerInfo;
        }
    } else {
        info = (uint8_t *)&gPlayerInfo;
    }
    list = (SfTakenMsgList *)(info + 1160);
    entry = (int32_t *)((uint32_t)(slot << 2) + (uint32_t)list);
    if (TextIsStringShowing(*entry)) {
        if (list->checksum_a4[slot] == (uint8_t)TextComputeChecksum(msg)) {
            TextChangeStringDuration(*entry, strlen(msg) * 2 + 24);
            show = 0;
        } else {
            TextRemoveString(*entry);
            show = 1;
        }
    } else {
        show = 1;
    }
    if (show) {
        list->string_00[slot] = InterfaceMessage(*(int32_t *)(info + 240), msg, 0);
        list->checksum_a4[slot] = TextComputeChecksum(msg);
    }
}