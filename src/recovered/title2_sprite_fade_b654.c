/* SF3 retail BIN/TITLE2.OVL +0xB654..0xB6E4: tally sprite clear and an
 * empty stub, linked as one 144-byte .text. */
#include "sf2/recovered.h"

typedef struct SfTallySprite {
    uint8_t unknown_00[20];
    uint8_t r, g, b;
    uint8_t unknown_17[17];
    int32_t handle;
} SfTallySprite;

extern uint8_t *mData;

void Title2Function_0B654(int32_t unused, int32_t count)
{
    SfTallySprite *sprite = (SfTallySprite *)(mData + 0x1C4F0);
    int32_t i;

    for (i = 0; i < count; i++) {
        sprite[i].r = sprite[i].g = sprite[i].b = 0;
        if (sprite[i].handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[i]);
    }
}

void Title2Function_0B6DC(void)
{
}
