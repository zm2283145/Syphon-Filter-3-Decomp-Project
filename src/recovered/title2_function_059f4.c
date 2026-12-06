/* SF3 retail BIN/TITLE2.OVL +0x59F4..+0x5C84: Title2Function_059F4 (164 bytes) and Title2Function_05A98 (492 bytes); the group's .text (656) is exactly the retail allocation. */
#include "sf3/recovered.h"

/* Title2Function_059F4: multiplayer setup - select a player's entry and redraw its line. */
void Title2Function_059F4(int32_t player, int32_t item)
{
    extern uint8_t D_8012D73C[][5];
    extern int32_t D_8015C76C;
    extern int32_t D_8015C78C;
    extern char **D_8015C780;
    extern int32_t D_8015D1FC;
    extern void Title2Function_05A98(char *name);
    int32_t sel;
    int32_t saved;

    sel = D_8012D73C[player][item];
    saved = D_8015D1FC;
    if (D_8015C78C == -1)
        sel = 5;
    if (D_8015C76C != sel) {
        D_8015C76C = sel;
        D_8015D1FC = 1;
        Title2Function_05A98(D_8015C780[sel]);
        D_8015D1FC = saved;
    }
}

/* Bit-array test idiom of the game code (same helper as src/recovered/i_cas_get_anim_seq_state.c). */
static inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
{
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)bits & 3;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

/* Title2Function_05A98: multiplayer setup - format and redraw one window line. */
void Title2Function_05A98(char *name)
{
    extern struct Settings {
        uint8_t sel;
        uint8_t pad2[59];
        struct Ctl {
            uint8_t cur;
            uint8_t pad[7];
            uint8_t joy[10][5];
        } ctl;
    } gSettings_8012D6F8;
    extern uint32_t gCheatInfo;
    extern uint32_t D_8015C794;
    extern int32_t D_8015C76C;
    extern int32_t D_8015D1FC;
    extern uint8_t *mData;
    extern char *D_8015E800;
    extern char *D_8015E804;
    extern char *D_8015E734;
    extern char D_80151190[];
    extern char D_80151198[];
    extern SfAddress TextReplaceString(SfAddress text, char *s);
    char buf[40];
    struct Settings *set;
    struct Ctl *ctl;
    int32_t sel;
    int32_t cur;
    int32_t k;

    set = &gSettings_8012D6F8;
    ctl = &set->ctl;
    sel = set->sel;
    cur = ctl->cur;
    if (D_8015D1FC == 0) {
        if (sel != 1 || iBitArrayTestBits(&gCheatInfo, 15))
            sprintf(buf, D_80151190, D_8015E800, name);
        else
            sprintf(buf, D_8015E734);
    } else if (D_8015D1FC == 1) {
        k = ctl->joy[cur][sel];
        if (D_8015C794 == -1)
            k = 5;
        if (k >= D_8015C76C)
            sprintf(buf, D_80151190, D_8015E804, name);
        else
            sprintf(buf, D_8015E734);
    } else if (D_8015D1FC == 2) {
        if (iBitArrayTestBits(&D_8015C794, cur))
            sprintf(buf, D_80151190, D_80151198, name);
        else
            sprintf(buf, D_8015E734);
    } else {
        strcpy(buf, name);
    }
    ((SfAddress *)(mData + 0x8020))[D_8015D1FC] = TextReplaceString(((SfAddress *)(mData + 0x8020))[D_8015D1FC], buf);
}
