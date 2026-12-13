#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xCBEC (912 bytes): InitFunction_0CBEC. Placeholder offset name; no SF1/SF2
 * name is attested. Builds the multiplayer split-screen interface block (sf_mp_interface_801177dc, read by
 * iInterfaceAnimateMP): frame triangles, boxes, divider and tick lines, the text sprites and the score strings,
 * positioned by gSplitVertical; with the third string disabled the unused frame/box/tick primitives are
 * deleted again. Fresh C from the SF3 disassembly. */
extern uint8_t *sf_mp_interface_801177dc;
extern uint8_t *menuDisplay;
extern uint8_t gSplitVertical;
extern char D_8015ECCC[];
extern char D_8015ECD0[];
extern char D_8015EC3C[];

typedef struct SfMpInterface {
    uint8_t prims[0x2D8];
    uint8_t *strings[3];
    uint8_t sprites[14][16];
} SfMpInterface;

void InitFunction_0CBEC(void)
{
    extern uint8_t *TextAddPersistentString();
    extern void TextSetStringJustification();
    extern uint8_t *TextReplaceString();
    uint8_t *iface;
    uint8_t *s;
    int32_t i;
    int32_t flag = 0;

    iface = (uint8_t *)EGSMemMalloc(0x3C4);
    sf_mp_interface_801177dc = iface;
    for (i = 0; i < 6; i++) {
        uint8_t *p = iface + 0x150 + i * 0x24;
        EGSDisplayBuildPoly3G(p, 0, 0x04000400, 0x04000400, 0x04000400, 0x503028, 0x503028);
        EGSDisplayAddPoly(menuDisplay, p);
        *(int16_t *)(p + 4) = 1;
    }
    for (i = 0; i < 4; i++) {
        uint8_t *p = iface + 0x228 + i * 0x2C;
        EGSDisplayBuildPoly4G(p, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400, 0, 0x503028, 0x503028);
        EGSDisplayAddPoly(menuDisplay, p);
        *(int16_t *)(p + 4) = 1;
    }
    for (i = 0; i < 2; i++) {
        uint8_t *p = iface + i * 0x18;
        EGSDisplayBuildLineF(p, 0x503028, 0x04000400, 0x04000400);
        EGSDisplayAddPoly(menuDisplay, p);
        *(int16_t *)(p + 4) = 2;
    }
    for (i = 0; i < 12; i++) {
        uint8_t *p = iface + 0x30 + i * 0x18;
        EGSDisplayBuildLineF(p, 0x78463C, 0x04000400, 0x04000400);
        EGSDisplayAddPoly(menuDisplay, p);
        *(int16_t *)(p + 4) = 2;
    }
    TextSpriteInitialize(iface + 0x2E4, 14);
    if (gSplitVertical)
        s = TextAddPersistentString(D_8015ECCC, iface + 0x2E4, -9, -0x69);
    else
        s = TextAddPersistentString(D_8015ECCC, iface + 0x2E4, -0x93, -8);
    TextSetStringJustification(s, 1);
    ((SfMpInterface *)iface)->strings[0] = TextReplaceString(s, D_8015EC3C);
    if (gSplitVertical)
        s = TextAddPersistentString(D_8015ECCC, iface + 0x314, 8, 0x61);
    else
        s = TextAddPersistentString(D_8015ECCC, iface + 0x314, 0x93, 0);
    ((SfMpInterface *)iface)->strings[1] = TextReplaceString(s, D_8015EC3C);
    if (flag) {
        ((SfMpInterface *)iface)->strings[2] = TextReplaceString(TextAddPersistentString(D_8015ECD0, iface + 0x344, 0, -4), D_8015EC3C);
        TextSetStringJustification(((SfMpInterface *)iface)->strings[2], 0);
    } else {
        for (i = 2; i < 6; i++)
            EGSDisplayDeletePoly((SfAddress)menuDisplay, iface + 0x150 + i * 0x24);
        for (i = 2; i < 4; i++)
            EGSDisplayDeletePoly((SfAddress)menuDisplay, iface + 0x228 + i * 0x2C);
        for (i = 6; i < 12; i++)
            EGSDisplayDeletePoly((SfAddress)menuDisplay, iface + 0x30 + i * 0x18);
        ((SfMpInterface *)iface)->strings[2] = (uint8_t *)-1;
    }
}




