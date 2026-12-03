#include "sf3/recovered.h"

/* CobjHandleHotBoxXZ: SYPHON.MAP name (SF2 counterpart after CobjInit, same code apart from the player record stride: SF3 0x594). Reports whether the player's current sector flag byte (+317) for the hotbox's sector is set; always returns 1. */

typedef struct SfPlayerHotboxView {
    uint8_t pad_000[0xF8];
    uint8_t **sector_f8;
    uint8_t pad_0fc[0x594 - 0xFC];
} SfPlayerHotboxView;

extern SfPlayerHotboxView gPlayerHotboxInfo[] __asm__("gPlayerInfo");

int32_t CobjHandleHotBoxXZ(uint8_t **cobj, uint8_t *player, uint8_t *inside)
{
    uint8_t *box = *(uint8_t **)(*(uint8_t **)(*cobj + 16) + 32);

    if (box == (uint8_t *)-1) {
        *inside = 0;
    } else {
        *inside = (*gPlayerHotboxInfo[*(int32_t *)(player + 32)].sector_f8 + *(int16_t *)(box + 2))[317] != 0;
    }
    return 1;
}