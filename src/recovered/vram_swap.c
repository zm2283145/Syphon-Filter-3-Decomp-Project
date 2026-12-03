#include "sf3/recovered.h"

/* VramSwap: name from the SF2 prototype SYPHON.MAP (neighbour after iAnimateFrameSaveOffLocalMatrix, same 276-byte size and references as SF2 0x8009CA30; gTexturePageMap/gTextureCache from the same MAP, mVramSwapRect guessed); updates the texture page map and reloads a swapped VRAM page with LoadImage. */

/* gTexturePageMap / gTextureCache are SF2 prototype SYPHON.MAP names; mVramSwapRect (the 8-byte
   rectangle right after vramLoaded in SF2) is a GUESSED name. */
extern SfRectangleView mVramSwapRect;
extern uint8_t gTexturePageMap[2][32];
extern SfAddress gTextureCache;
extern int32_t LoadImage(SfRectangleView *rect, SfAddress data);

void VramSwap(uint8_t *texture)
{
    SfRectangleView rect = mVramSwapRect;
    int32_t page = *(int32_t *)(texture + 0x18);
    int32_t x = page & 0x1F;
    int32_t y = page >> 5;
    int32_t other;

    if ((x & 0xF) < 6)
        other = x + 6;
    else
        other = x - 6;
    if ((x & 0xF) < 12) {
        gTexturePageMap[y][x] = 1;
        gTexturePageMap[y == 0][x] = 0;
        gTexturePageMap[0][other] = 0;
        gTexturePageMap[1][other] = 0;
    }
    if ((x & 0xF) < 6)
        x += 6;
    if (x >= 28)
        rect.height -= 32;
    rect.x = (x & 0xF) << 6;
    if (x >= 16)
        rect.y = 256;
    else
        rect.y = 0;
    LoadImage(&rect, gTextureCache);
}