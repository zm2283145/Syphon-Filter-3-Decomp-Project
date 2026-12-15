/* SF3 unit: init_function_04198 | InitFunction_04198 */
#include "sf3/init_names.h"
/* PAL adaptation of src/recovered/init_function_04198.c. Address notes refer to the US source. */
#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x4198 (1,212 bytes): InitFunction_04198. Placeholder offset name; no SF3 or SF2
 * name is attested. Mission briefing screen setup: its opening (briefing window, title lines and up to two
 * objective strings drawn into the init heap's text sprites) follows SF1's authored LevelShowBriefing
 * (SF1 INIT 0x8014D5A0), and SF3 adds the plasma backdrop, its POLY_FT4, the title border/grid packets and
 * five shaded border lines. Fresh C from the SF3 disassembly; assembled with --expand-div for the
 * divide-trap checks of the line shading. */
typedef struct {
    uint32_t type : 8;
    uint32_t flag : 1;
    uint32_t mode : 7;
    uint32_t width : 8;
    uint32_t height : 8;
    uint8_t b4;
    uint8_t b5;
    uint8_t b6;
    uint8_t b7;
    int32_t speed;
} SfInitPlasma;

typedef struct {
    char *lines[3];
    int32_t count;
    char *objectives[2];
} SfInitBriefing;

void InitMissionBriefing(void)
{
    extern int32_t InitGlobal_80117478[];
    extern SfInitBriefing *menuValues_80122318;
    extern uint8_t *gInitHeap;
    extern uint8_t *menuDisplay;
    extern char D_8015EBA8[];
    extern uint8_t D_8015EA5C[];
    extern uint8_t D_8016EB64[];
    extern uint8_t D_8016EE08[21][48];
    extern uint8_t D_8016F1F8[42][24];
    extern uint8_t D_8016F5E8[44][24];
    extern uint8_t D_8016FA08[48];
    extern uint8_t D_8016FA38[5][24];
    extern SfInitPlasma D_8016FEE0;
    extern void MenuCallee_80062D10(int32_t a, int32_t b);
    extern int32_t TextAddWindow(int32_t x, int32_t y, int32_t w, int32_t h);
    extern void TextSetWindowColor(int32_t window, int32_t r, int32_t g, int32_t b);
    extern int sprintf(char *out, const char *format, ...);
    extern int32_t TextAddString(int32_t window, char *text, int32_t a, void *sprites);
    extern int strlen(const char *s);
    extern void TextSpriteInitialize(void *sprites, int32_t length);
    extern int32_t TextStringLength(int32_t string, int32_t a);
    extern void PlasmaInitPalette(int32_t count, void *keys);
    extern void PlasmaInit(SfInitPlasma *plasma, int32_t width, int32_t height, int32_t type);
    extern void MenuPlasmaCallee_800C5168(SfInitPlasma *plasma, uint8_t *sprite, int32_t a, int32_t b);
    extern int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
    extern void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0, uint32_t xy1);
    extern void TitleCallee_80064664(int32_t kind, void *style, void *frame, void *line, void *packets);
    extern void TitleCallee_80064858(void *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    char text[184]; /* Inferred from the 104-byte larger frame. */
    int32_t i;
    int32_t count;
    int32_t len;
    uint8_t *sprites;
    int32_t k;
    int32_t r;
    int32_t g;
    int32_t b;
    int32_t d;
    uint8_t *line;

    MenuCallee_80062D10(0, 9);
    InitGlobal_80117478[0] = TextAddWindow(-155, -90, 310, 170);
    TextSetWindowColor(InitGlobal_80117478[0], 110, 130, 200);
    sprintf(text, D_8015EBA8, menuValues_80122318->lines[0], menuValues_80122318->lines[1],
            menuValues_80122318->lines[2]);
    TextAddString(InitGlobal_80117478[0], text, -1, 0);
    if (gInitHeap != 0) {
        count = menuValues_80122318->count;
        len = 0;
        if (count >= 3)
            count = 2;
        for (i = 0; i < count; i++)
            len += strlen(menuValues_80122318->objectives[i]);
        sprites = gInitHeap;
        TextSpriteInitialize(sprites, len);
        for (i = 0; i < count; i++)
            sprites += TextStringLength(TextAddString(InitGlobal_80117478[0], menuValues_80122318->objectives[i], -1, sprites), 0) * 16;
        gInitHeap = sprites;
    }
    PlasmaInitPalette(4, D_8016EB64);
    PlasmaInit(&D_8016FEE0, 10, 32, 26);
    D_8016FEE0.b4 = 8;
    D_8016FEE0.b6 = 4;
    D_8016FEE0.b5 = 16;
    D_8016FEE0.b7 = 16;
    D_8016FEE0.mode |= 2;
    D_8016FEE0.mode |= 1;
    D_8016FEE0.speed = 0xF33;
    MenuPlasmaCallee_800C5168(&D_8016FEE0, D_8016FA08, 1, 2);
    *(uint32_t *)(D_8016FA08 + 16) = 0x004DFF7F;
    *(uint32_t *)(D_8016FA08 + 24) = 0x0056FF7F;
    *(uint32_t *)(D_8016FA08 + 32) = 0x004DFFEA;
    *(uint32_t *)(D_8016FA08 + 40) = 0x0056FFEA;
    *(uint32_t *)(D_8016FA08 + 12) = 0x2C404040;
    D_8016FA08[15] |= 2;
    EGSDisplayAddPoly(menuDisplay, D_8016FA08);
    TitleCallee_80064664(21, D_8015EA5C, D_8016EE08, D_8016F1F8, &D_8016FEE0);
    TitleCallee_80064858(D_8016F5E8, 27, 17, -167, 167, -93, 75, 11, 3);
    for (i = 0; i < sizeof(D_8016EE08) / sizeof(D_8016EE08[0]); i++)
        EGSDisplayAddPoly(menuDisplay, D_8016EE08[i]);
    for (i = 0; i < sizeof(D_8016F1F8) / sizeof(D_8016F1F8[0]); i++)
        EGSDisplayAddPoly(menuDisplay, D_8016F1F8[i]);
    for (i = 0; i < 44; i++)
        EGSDisplayAddPoly(menuDisplay, D_8016F5E8[i]);
    line = D_8016FA38[0];
    b = 100 << 16;
    for (k = 0; k < 10; line += 24, k += 2) {
        if (k == 0) {
            r = 20;
            g = 60;
        } else {
            d = 8 - k;
            r = d * 30 / (9 - k) + 20;
            g = d * 60 / (9 - k) + 60;
        }
        EGSDisplayBuildLineF(line, b + (g << 8) + r, 0x04000400, 0x04000400);
        *(uint16_t *)(line + 6) = 1;
        line[15] |= 2;
        EGSDisplayAddPoly(menuDisplay, line);
    }
}

/* SF3 unit: init_interface_create | InterfaceCreate */
/* PAL adaptation of src/recovered/init_interface_create.c. Each extra text sprite moves subsequent fields by 16 bytes. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
/* SF3 retail BIN/INIT.OVL +0xCF7C: InterfaceCreate (2,000 bytes; the 2,000-byte .text is exactly the retail allocation). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round13.c (init_0CD00, SF2 637040a). SF3's interface block keeps 13 entries at +0x24 (SF2 12), so every field from +0x54 up moves +4 (block (0x14CC + PAL_HUD_SHIFT) bytes, SF2 (0x14C8 + PAL_HUD_SHIFT)), and the initial interface mode is 14 (SF2 13). Name from the SF2 SYPHON.MAP order (after iInterfaceCreateMultiplayer). Renamed SF2-address labels: D_8010A490->D_8010D168, D_80114918->D_80117680, D_80158BC8->D_8015EC3C, D_80158C74->D_8015ECDC, D_80168944->D_8016EC20, func_801651E8->func_8016B564. */
/* InterfaceCreate: Creates or reuses one of the two interface slots and builds its camera, display packets, text sprites, weapon sprites and HUD colours. */
uint8_t *InterfaceCreate(int32_t arg)
{
    extern uint8_t *gInterface[2];
    extern int32_t D_8010D168[4];
    extern uint8_t D_80117680[];
    extern uint8_t D_8015EC3C[];
    extern uint8_t D_8015ECDC[];
    extern uint8_t D_8016EC20[];
    extern void func_8016B564(void);
    extern void SpriteCreateMulti(uint8_t *, int32_t, uint8_t *);
    extern int32_t TextAddPersistentString(uint8_t *, uint8_t *, int32_t, int32_t);
    extern int32_t TextReplaceString(int32_t, uint8_t *);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iInterfaceHUDColor(uint8_t *, uint32_t, uint32_t, uint32_t);
    extern void LoadImage(uint8_t *, uint8_t *);
    uint8_t *iface;
    uint8_t *b1;
    uint8_t *b2;
    uint8_t *b3;
    uint8_t *b4;
    uint8_t *p;
    int32_t i;
    int32_t j;
    uint8_t *q;
    uint8_t *r;
    int32_t c;
    int32_t s;

    iface = (uint8_t *)EGSMemMalloc((0x14CC + PAL_HUD_SHIFT));
    for (i = 0; i < 2; i++) {
        if (gInterface[i] == 0) {
            iface = (uint8_t *)EGSMemMalloc((0x14CC + PAL_HUD_SHIFT));
            gInterface[i] = iface;
            break;
        }
        if (*(int32_t *)(gInterface[i] + 0x20) == 0) {
            iface = gInterface[i];
            *(int32_t *)iface = i;
            *(int32_t *)(iface + 0x20) = arg;
            return iface;
        }
    }
    if (i == 1) {
        func_8016B564();
    }
    *(int32_t *)iface = i;
    EGSCameraCreate(0, (const SfOffset4 *)D_8016EC20, 1, 0, 3, 3, 300, (SfAddress *)(iface + 0x1C));
    *(uint16_t *)(*(uint8_t **)(iface + 0x1C) + 6) &= 0xFFFE;
    *(int32_t *)(iface + 0x20) = arg;
    for (i = 0; i < 13; i++) {
        ((int32_t *)(iface + 0x24))[i] = -1;
    }
    *(int32_t *)(iface + 0x58) = -1;
    *(int32_t *)(iface + 0x60) = 0x1000;
    *(int32_t *)(iface + 0x68) = 14;
    *(int32_t *)(iface + 0x64) = 0;
    *(int32_t *)(iface + 0x6C) = 1;
    *(int32_t *)(iface + 0x70) = 0;
    b1 = iface + 0x74;
    for (i = 0; i < 4; i++) {
        c = D_8010D168[i];
        p = b1 + i * 32;
        EGSDisplayBuildPoly4F(p, c, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
        *(int16_t *)(p + 4) = 1;
        *(int32_t *)p = 0;
        p[15] |= 2;
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), p);
        if (i < 3) {
            for (j = 0; j < 2; j++) {
                q = b1 + 0x80 + (i * 2 + j) * 24;
                EGSDisplayBuildLineF(q, 0xE77E6B, 0x04000400, 0x04000400);
                EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), q);
                *(int16_t *)(q + 4) = 0;
                *(int32_t *)q = 0;
                q[15] |= 2;
            }
        }
    }
    *(int32_t *)(b1 + 0x110) = -1;
    *(int32_t *)(b1 + 0x114) = -1;
    *(int32_t *)(b1 + 0x118) = -1;
    TextSpriteInitialize(b1 + 0x11C, PAL_HUD_GLYPHS);
    *(int32_t *)(b1 + (0x24C + PAL_HUD_SHIFT)) = -1;
    *(int32_t *)(b1 + (0x250 + PAL_HUD_SHIFT)) = 0;
    *(int32_t *)(b1 + (0x270 + PAL_HUD_SHIFT)) = 0;
    b2 = iface + (0x2E8 + PAL_HUD_SHIFT);
    *(int32_t *)b2 = 0x04000400;
    for (i = 0; i < 12; i++) {
        p = b2 + 4 + i * 128;
        *(int32_t *)p = 0;
        *(int32_t *)(p + 4) = 0;
        EGSDisplayBuildPoly4F(p + 8, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        *(int16_t *)(p + 12) = 0;
        *(int32_t *)(p + 8) = 0;
        EGSDisplayBuildPoly4G(p + 40, 0, 0, 0, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 44) = 3;
        *(int16_t *)(p + 46) = 1;
        *(int32_t *)(p + 40) = 0;
        p[55] |= 2;
        EGSDisplayBuildPoly4G(p + 84, 0, 0, 0, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 88) = 1;
        *(int32_t *)(p + 84) = 0;
        p[99] |= 2;
    }
    EGSDisplayBuildPoly3G(b2 + 0x604, 0xFEC4C4, 0x04000400, 0x04000400, 0x04000400, 0x75583E, 0x75583E);
    *(int32_t *)(b2 + 0x604) = 0;
    for (i = 0; i < 2; i++) {
        p = b2 + 0x628 + i * 32;
        EGSDisplayBuildPoly4F(p, 0x503028, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 3;
        *(int32_t *)p = 0;
        p[15] |= 2;
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
    }
    EGSDisplayBuildPoly3G(b2 + 0x668, 0, 0x04000400, 0x04000400, 0x04000400, 0x503028, 0x503028);
    *(int16_t *)(b2 + 0x66C) = 4;
    *(int32_t *)(b2 + 0x668) = 0;
    b2[0x677] |= 2;
    for (i = 0; i < 5; i++) {
        p = b2 + 0x68C + i * 24;
        EGSDisplayBuildLineF(p, 0xE77E6B, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 2;
        *(int32_t *)p = 0;
        p[15] |= 2;
        if (i == 0) {
            *(int16_t *)(p + 6) = 0;
        }
    }
    EGSDisplayBuildLineG(b2 + 0x704, 0, 0x04000400, 0x04000400, 0);
    *(int32_t *)(b2 + 0x704) = 0;
    EGSDisplayBuildPoly3G(b2 + 0x720, 0, 0x04000400, 0x04000400, 0x04000400, 0, 0);
    *(int32_t *)(b2 + 0x720) = 0;
    b3 = iface + (0xA2C + PAL_HUD_SHIFT);
    *(int32_t *)b3 = 0;
    SpriteInit(iface + (0xA30 + PAL_HUD_SHIFT), 3);
    for (i = 0; i < 3; i++) {
        r = b3 + 4 + i * 44;
        *(int16_t *)(r + 4) = i << 5;
        *(int16_t *)(r + 6) = 400;
    }
    SpriteCreateMulti(b3 + 0x88, 3, b3 + 4);
    TextSpriteInitialize(b3 + 0x94, 6);
    s = TextReplaceString(TextAddPersistentString(D_8015ECDC, b3 + 0x94, 400, 400), D_8015EC3C);
    TextSetStringIntensity(s, 208, 208, 208);
    *(int32_t *)(b3 + 0xF4) = s;
    *(int32_t *)(b3 + 0xF8) = -5;
    for (i = 0; i < 7; i++) {
        *(int32_t *)(b3 + 0x100 + i * 12) = 0;
    }
    *(int32_t *)(b3 + 0x150) = 6;
    *(int32_t *)(b3 + 0x154) = -1;
    b3[0x158] = 0;
    TextSpriteInitialize(iface + (0xB88 + PAL_HUD_SHIFT), 12);
    *(int32_t *)(iface + (0xC48 + PAL_HUD_SHIFT)) = -1;
    *(int32_t *)(iface + (0xC4C + PAL_HUD_SHIFT)) = -1;
    *(int32_t *)(iface + (0xC50 + PAL_HUD_SHIFT)) = -1;
    *(int32_t *)(iface + (0xC58 + PAL_HUD_SHIFT)) = 0;
    b4 = iface + (0xC60 + PAL_HUD_SHIFT);
    for (i = 0; i < 4; i++) {
        p = b4 + 12 + i * 24;
        EGSDisplayBuildLineF(p, 0xE77E6B, 0x04000400, 0x04000400);
        *(int16_t *)(p + 4) = 2;
        p[15] |= 2;
        EGSDisplayAddPoly(*(uint8_t **)(iface + 0x1C), p);
    }
    for (i = 0; i < 36; i++) {
        p = b4 + 108 + i * 24;
        EGSDisplayBuildLineF(p, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 26; i++) {
        p = b4 + 972 + i * 32;
        EGSDisplayBuildPoly4F(p, 0, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 8; i++) {
        p = b4 + 1804 + i * 28;
        EGSDisplayBuildPoly3F(p, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    for (i = 0; i < 4; i++) {
        p = b4 + 2028 + i * 28;
        EGSDisplayBuildLineG(p, 0, 0, 0, 0);
        *(int16_t *)(p + 6) = 4;
        *(int32_t *)p = 0;
    }
    iInterfaceHUDColor(iface, 0x503028, 0xE77E6B, 0xD0D0D0);
    *(int32_t *)(iface + (0x14BC + PAL_HUD_SHIFT)) = 0;
    *(int32_t *)(iface + (0x14C0 + PAL_HUD_SHIFT)) = 0;
    *(int32_t *)(iface + (0x14C4 + PAL_HUD_SHIFT)) = 0;
    *(int32_t *)(iface + (0x14C8 + PAL_HUD_SHIFT)) = 0;
    LoadImage(D_80117680, D_80117680 - 0x200);
    return iface;
}

