/* SF3 retail BIN/TITLE.OVL +0x3480: iLoadTitleSprites (656 bytes); its .text is exactly the retail allocation. The six-entry TIM name table it copies to the stack is checked at its retail .rdata address 0x80150E20. */
#include "sf2/recovered.h"

/* iLoadTitleSprites: loads NEW/LOAD/SEARCH/ONEPLAY/TWOPLAY/MINIGAME.TIM from the title HOG, creates and loads each texture, creates its sprite in the title menu entry at the screen position offset by POSITION, sets the entry colour to black and marks it semi-transparent. Written for SF3 from the retail disassembly (SF2 TITLE +0x4198 has the same shape, 0.933). The positions are GNU constructor expressions (one stack temporary each, as in retail). The TIM names and the 4-byte black initialiser are referenced by their retail .rdata labels (D_80150DD4..D_80150E10): with -G8 this cc1 would place such <= 8-byte literals in .sdata. */
typedef struct SfTitleTexture { uint32_t word[11]; } SfTitleTexture;
typedef struct SfTitleColor { uint8_t r, g, b, cd; } SfTitleColor;
typedef struct SfTitleXY { uint8_t x, y; } SfTitleXY;
typedef struct SfTitleEntry { uint8_t sprite[20]; SfTitleColor color; uint8_t unknown18[20]; } SfTitleEntry;
typedef struct SfTitleHog { SfAddress header; uint32_t unknown4; } SfTitleHog;
typedef struct SfTitleData {
    uint8_t unknown0000[0x9BD8];
    SfTitleEntry entries[6];
    uint8_t hogBuffer[0xE000];
} SfTitleData;

extern int16_t POSITION[];

#define iTitleXY(px, py) ((SfTitleXY){ POSITION[0] + (px), POSITION[1] + (py) })

void iLoadTitleSprites(void)
{
    extern SfTitleData *mData;
    extern const SfTitleColor D_80150DD4;
    extern char D_80150DD8[], D_80150DE0[], D_80150DEC[], D_80150DF8[], D_80150E04[], D_80150E10[];
    extern uint32_t EGSHogGetBlockByName(SfTitleHog *hog, const char *name, uint32_t *output);
    extern uint32_t EGSTextureCreate(SfTitleTexture *texture);
    extern void EGSTextureLoad(SfTitleTexture *texture);
    extern void EGSTextureCreateSprite(SfTitleTexture *texture, SfTitleEntry *sprite, int32_t x, int32_t y, int32_t a, int32_t b);
    extern void EGSTextureSetSpriteTransparency(SfTitleEntry *sprite, int32_t on);
    SfTitleTexture texture;
    SfTitleColor color = D_80150DD4;
    char *names[6] = { D_80150DD8, D_80150DE0, D_80150DEC, D_80150DF8, D_80150E04, D_80150E10 };
    SfTitleXY pos[6] = { iTitleXY(106, 50), iTitleXY(41, 50), iTitleXY(43, 59), iTitleXY(106, 50), iTitleXY(-46, 50), iTitleXY(50, 50) };
    int32_t i;
    uint8_t r, g, b;

    {
        SfTitleHog hog;
        SfTitleEntry *entry;

        hog.header = (SfAddress)mData->hogBuffer;
        for (i = 0; i < 6; i++) {
            EGSHogGetBlockByName(&hog, names[i], (uint32_t *)&texture);
            EGSTextureCreate(&texture);
            EGSTextureLoad(&texture);
            entry = &mData->entries[i];
            EGSTextureCreateSprite(&texture, entry, pos[i].x, pos[i].y, 0, 0);
            r = color.r;
            g = color.g;
            b = color.b;
            entry->color.r = r;
            entry->color.g = g;
            entry->color.b = b;
            EGSTextureSetSpriteTransparency(entry, 1);
        }
    }
}
