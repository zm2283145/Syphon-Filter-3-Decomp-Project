#include "sf3/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x7BFC (344 bytes): Title2Function_07BFC. Placeholder offset name; no SF1/SF2
 * name is attested. Refreshes the options-screen selector rows (game option flags, controller config with
 * its availability bit, settings selection) through Title2Function_07894. Fresh C from the SF3 disassembly;
 * the bit-array test that retail inlines is a GNU nested auto inline helper. */
void Title2Function_07BFC(void)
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
    extern struct Settings {
        uint8_t sel;
        uint8_t pad2[59];
        struct Ctl {
            uint8_t cur;
            uint8_t pad[7];
            uint8_t joy[10][5];
        } ctl;
    } gSettings_8012D6F8;
    extern uint8_t gGameOptionFlagsB __asm__("gGameOptionFlags");
    extern uint32_t D_8015C794[];
    extern int32_t D_8015C76C;
    extern char **D_8015C780;
    extern uint8_t *mData;
    extern void Title2Function_07894(uint8_t *s, int32_t n, int32_t sel, int32_t big);
    extern void Title2CallWithContext_5C84(int32_t context, char *value);
    struct Ctl *ctl;
    int32_t cur;
    int32_t sel;

    Title2Function_07894(mData + 0x1C6A8, 12, gGameOptionFlagsB, 1);
    ctl = &gSettings_8012D6F8.ctl;
    cur = ctl->cur;
    Title2Function_07894(mData + 0x1C4F0, 10, cur, BitArrayTest(D_8015C794, cur));
    sel = gSettings_8012D6F8.sel;
    Title2Function_07894(mData + 0x1CB78, 5, sel, 1);
    Title2Function_07894(mData + 0x1D048, 6, D_8015C76C, ctl->joy[cur][sel] >= D_8015C76C);
    Title2CallWithContext_5C84(1, D_8015C780[D_8015C76C]);
}
