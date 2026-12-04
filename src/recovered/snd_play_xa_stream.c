#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_xa.c, SF2 retail 0x800F9458); names from the SF2 SYPHON.MAP. */

int32_t snd_PlayXAStream(uint8_t *stream, int32_t sector, int32_t vol, int32_t pan, int32_t a4, int32_t a5, int32_t a6, int32_t a7)
{
    extern SfAddress gXAStreamPlayCallback;
    void snd_PrepareXA(void);
    int32_t snd_PlayXA(uint8_t *stream, uint32_t start, int16_t offset, int32_t vol, int32_t pan, int32_t a4, int32_t a5, int32_t a6, int32_t a7);
    int16_t chunk;
    typedef struct SfXAStream { uint8_t opaque_00[0x84]; uint32_t base_84; uint32_t pad_88; int32_t per_8c; uint32_t table_90[1]; } SfXAStream;
    int32_t offset;
    uint32_t start;
    chunk = sector / *(int32_t *)(stream + 0x8c);
    offset = sector - chunk * *(int32_t *)(stream + 0x8c);
    if (chunk)
        start = ((SfXAStream *)stream)->base_84 + ((SfXAStream *)stream)->table_90[chunk - 1];
    else
        start = *(uint32_t *)(stream + 0x84);
    if (gXAStreamPlayCallback && !((int32_t (*)(uint8_t *, int32_t, int32_t))(uintptr_t)gXAStreamPlayCallback)(stream, sector, a7))
        return -9;
    snd_PrepareXA();
    return snd_PlayXA(stream, start, offset, vol, pan, a4, a5, a6, a7);
}
