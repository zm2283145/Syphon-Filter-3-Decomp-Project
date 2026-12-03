#include "sf3/recovered.h"

/* gTexturePageMap is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint8_t gTexturePageMap[2][32];

void StreamVramPage(int32_t x, int32_t y);
void StreamSynchronous(void);

void TerrainReplaceVram(uint8_t (*pages)[32])
{
    int32_t streamed = 0;
    int32_t y;
    int32_t x;

    for (y = 0; y < 2; y++) {
        for (x = 0; x < 32; x++) {
            if ((x & 15) < 12 && pages[y][x] != 0 && gTexturePageMap[y][x] == 0) {
                StreamVramPage(x, y);
                streamed++;
            }
        }
    }
    if (streamed != 0) {
        StreamSynchronous();
    }
}
