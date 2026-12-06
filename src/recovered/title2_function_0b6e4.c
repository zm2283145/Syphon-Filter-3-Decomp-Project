/* SF3 retail BIN/TITLE2.OVL +0xB6E4: Title2Function_0B6E4 (168 bytes). Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad); the 8-byte stub Title2Function_0B6DC before it is not creditable, so no whole-allocation group exists. */
#include "sf2/recovered.h"

/* Title2Function_0B6E4 (offset placeholder): clears the colour of the first count tally sprites of a player (28 per player) and deletes the displayed ones. */
typedef struct SfTallySprite {
    uint8_t unknown_00[20];
    uint8_t r, g, b;
    uint8_t unknown_17[17];
    int32_t handle;
} SfTallySprite;

extern uint8_t *mData;

void Title2Function_0B6E4(int32_t player, int32_t count)
{
    SfTallySprite *sprite = (SfTallySprite *)(mData + 0x1C6A8) + player * 28;
    int32_t i;

    for (i = 0; i < count; i++) {
        sprite[i].r = sprite[i].g = sprite[i].b = 0;
        if (sprite[i].handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[i]);
    }
}
