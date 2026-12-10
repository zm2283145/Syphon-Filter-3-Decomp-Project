#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x9818 (1448 bytes): iMpSpriteLoader. Multiplayer screen sprite loader: finds the
 * arena/player load table for the index, marks it loaded, streams the image from the HOG and builds the sprites. */
typedef struct SfMpLoad { uint32_t *loaded; char *format; char **names; uint32_t base; int32_t count; } SfMpLoad;
typedef struct SfMpSelect { uint8_t id; uint8_t unknown1[0x43]; } SfMpSelect;
typedef struct SfTallyColor { uint8_t r, g, b, cd; } SfTallyColor;

void iMpSpriteLoader(uint32_t index)
{
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        bitarray[word] |= mask;
    }
    extern SfMpLoad D_80151284[2];
    extern SfTallyColor D_801510EC;
    extern uint8_t *mData;
    extern int16_t POSITION[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t D_8012D734;
    extern SfMpSelect D_8012D6B4[2];
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(uint8_t *sprite, int32_t on);
    char name[32];
    uint8_t *texture[12];
    SfTallyColor color;
    SfMpLoad *load;
    int32_t which;
    int32_t id;
    int32_t count;
    int32_t n;
    int32_t ok;
    int32_t x;
    int32_t y;
    uint8_t *sprite;

    for (which = 0; which != 2; which++) {
        uint32_t base, end;

        load = &D_80151284[which];
        base = load->base;
        end = base + load->count;
        if (index >= base && index < end)
            break;
    }
    if (which != 2) {
        color = D_801510EC;
        id = index - load->base;
        BitArraySet(load->loaded, id);
        switch (which) {
        case 0:
            sprite = mData + 0x1c4f0 + id * 44;
            count = 1;
            x = POSITION[0] - 0x35;
            y = POSITION[1] - 0x56;
            break;
        case 1:
            sprite = mData + 0x1c6a8 + id * 44;
            count = 2;
            x = POSITION[0] - 0xa0;
            y = POSITION[1] - 0x37;
            break;
        }
        texture[0] = mData + 0x18cf0;
        DrawSync(0);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        for (n = 0; n < count; n++) {
            EGSTextureCreateSprite(texture, sprite, x, y, 0, 0);
            sprite[0x14] = color.r;
            sprite[0x15] = color.g;
            sprite[0x16] = color.b;
            EGSTextureSetSpriteTransparency(sprite, 1);
            sprite += 0x4d0;
            x = POSITION[0] + 0x61;
        }
    } else {
        which = 0;
        id = 0;
        load = &D_80151284[0];
    }
    n = gSystemTick[0] & 1;
    if (!BitArrayTest(mMpArenasLoaded, D_8012D734)) {
        which = 0;
        id = D_8012D734;
    } else if (!BitArrayTest(mMpPlayersLoaded, D_8012D6B4[n].id)) {
        which = 1;
        id = D_8012D6B4[n].id;
    } else if (!BitArrayTest(mMpPlayersLoaded, D_8012D6B4[1 - n].id)) {
        which = 1;
        id = D_8012D6B4[1 - n].id;
    } else if (++id >= load->count) {
        id = 0;
        if (++which == 2)
            which = 0;
    }
    load = &D_80151284[which];
    for (;;) {
        while (id + load->base != index) {
            if (!BitArrayTest(load->loaded, id))
                break;
            if (++id >= load->count) {
                id = 0;
                if (++which == 2)
                    which = 0;
                load = &D_80151284[which];
            }
        }
        if (BitArrayTest(load->loaded, id))
            ok = 0;
        else {
            sprintf(name, load->format, load->names[id]);
            ok = StreamHogBlock(name, (SfAddress)(mData + 0x18cf0), 0x3800, id + load->base, (SfAddress)iMpSpriteLoader);
        }
        if (ok == 0)
            return;
        BitArraySet(load->loaded, id);
    }
}
