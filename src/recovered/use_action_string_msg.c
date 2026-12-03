#include "sf3/recovered.h"

/* UseActionStringMsg: SYPHON.MAP name (SF2 counterpart by position, size 176 and references: iUseCheckActionStringTable, gPlayerInfo, gMultiPlayerFlag, InterfaceMessage). Shows the use-action string on the HUD of the player whose gobj id matches. The ?: player index is folded by gcc into per-branch byte offsets (index -1 becomes 0x1FFFFA6C, the gcc 2.x bit-size wrap), exactly as in retail. */

void UseActionStringMsg(int32_t id, int32_t a, int32_t b, int32_t c)
{
    typedef struct SfPlayerInfoMsg {
        uint8_t *gobj_000;
        uint8_t pad_004[0xEC];
        char *iface_0f0;
        uint8_t pad_0f4[0x594 - 0xF4];
    } SfPlayerInfoMsg;
    extern SfPlayerInfoMsg gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern char *iUseCheckActionStringTable(int32_t a, int32_t b, int32_t c);
    extern int32_t InterfaceMessage(char *iface, char *text, int32_t width);
    char *text;

    text = iUseCheckActionStringTable(a, b, c);
    if (text)
        InterfaceMessage(gPlayerInfo[id == *(int16_t *)(gPlayerInfo[0].gobj_000 + 2) ? 0
                                     : gMultiPlayerFlag ? (id == *(int16_t *)(gPlayerInfo[1].gobj_000 + 2) ? 1 : -1) : -1].iface_0f0,
                         text, 0);
}
