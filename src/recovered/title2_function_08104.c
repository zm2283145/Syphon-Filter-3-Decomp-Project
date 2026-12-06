/* SF3 retail BIN/TITLE2.OVL +0x8104..+0x8E18: Title2Function_08104 (920 bytes), Title2Function_0849C (760) and Title2Function_08794 (1,668), linked as one .text; the assembler pads the 3,348-byte group to 3,360 (12 unowned alignment bytes after the last routine, flagged on its row). Multiplayer-menu routines whose SF2 twins live in SF2 TITLE. */
#include "sf2/recovered.h"

/* Title2Function_08104 (offset placeholder; SF2 twin title_071D8): adds a list of title strings to a text window. Renamed labels: D_8014C070->D_80151254, D_8015873C->D_8015E840, D_80158758->D_8015E85C, D_80158780->D_8015E884, D_801587AC->D_8015E8B0, Title_iCreateMultiString->iCreateMultiString, D_80158670->D_8015E708. */
void Title2Function_08104(int32_t window, int32_t count, struct TitleEntry { int32_t type; char **text; int32_t *strings; } *entry)
{
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern char *D_8015E708[4];
    extern char D_80151254[];
    extern char *D_8015E840;
    extern char *D_8015E85C;
    extern char *D_8015E884;
    extern char *D_8015E8B0[2];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern int32_t TextAddStringMulti(int32_t window, int32_t count, char **texts, int32_t flags, struct SF2Font16 *font, int32_t *tickets);
    extern void TextStringMakeNoise(int32_t ticket, int32_t noise);
    extern int32_t TextStringLength(int32_t ticket, int32_t all);
    char buffer[24];
    char *strs[3];
    int32_t *cursor = (int32_t *)-1;
    struct SF2Font16 *font = (struct SF2Font16 *)-1;
    int32_t i;
    int32_t n;

    if (mTitleMode != 8) {
        cursor = (int32_t *)(mData + 0x8020);
        font = (struct SF2Font16 *)(mData + 0x8098);
    } else if (window == ((int32_t *)(mData + 0x8004))[0]) {
        font = (struct SF2Font16 *)(mData + 0x8098);
    } else if (window == ((int32_t *)(mData + 0x8004))[1]) {
        font = (struct SF2Font16 *)(mData + 0x89F8);
    } else if (window == ((int32_t *)(mData + 0x8004))[2]) {
        font = (struct SF2Font16 *)(mData + 0x9218);
    }
    for (i = 0; i < count; i++, entry++) {
        if (mTitleMode == 8)
            cursor = entry->strings;
        strs[0] = *entry->text;
        n = 0;
        switch (entry->type) {
        case 0:
        case 7:
        default:
            if (entry->text != 0)
                n = 1;
            break;
        case 1:
            if (entry->text != 0) {
                n = 3;
                iCreateMultiString(2, buffer, &strs[1], D_8015E708[1], D_8015E708[0]);
            } else {
                n = 2;
                iCreateMultiString(2, buffer, &strs[0], D_8015E708[1], D_8015E708[0]);
            }
            break;
        case 2:
            if (entry->text != 0) {
                n = 3;
                iCreateMultiString(2, buffer, &strs[1], D_8015E708[3], D_8015E708[2]);
            } else {
                n = 2;
                iCreateMultiString(2, buffer, &strs[0], D_8015E708[3], D_8015E708[2]);
            }
            break;
        case 8:
            sprintf(buffer, D_80151254, D_8015E840);
            n = 2;
            strs[1] = buffer;
            break;
        case 5:
            strs[0] = 0;
            n = 8;
            break;
        case 3:
            sprintf(buffer, D_80151254, D_8015E85C);
            n = 2;
            strs[1] = buffer;
            break;
        case 6:
            n = 2;
            strs[1] = D_8015E884;
            break;
        case 4:
            n = 3;
            strs[1] = D_8015E8B0[0];
            strs[2] = D_8015E8B0[1];
            break;
        }
        if (n != 0) {
            if (mTitleMode != 8) {
                entry->strings = cursor;
                cursor += n;
            }
            if (n == 1)
                *entry->strings = TextAddString(window, strs[0], -1, font);
            else if (n >= 4)
                TextAddStringMulti(window, n, entry->text, -1, font, entry->strings);
            else
                TextAddStringMulti(window, n, strs, -1, font, entry->strings);
            if (*entry->strings == -1)
                return;
            TextStringMakeNoise(*entry->strings, 1);
            font += TextStringLength(*entry->strings, 1);
        } else if (mTitleMode != 8) {
            entry->strings = 0;
        }
    }
}

/* Title2Function_0849C (offset placeholder; SF2 twin title_07570). Renamed labels: D_80156BE4->D_8015CCD4, D_80157000->D_8015D110, func_80151228->Title2Function_056D0, func_80152B28->func_80158A54. */
/* Title2Function_0849C: Title menu (re)build for a selection: picks the first set bit of the selection mask (clearing it from mNewMenu) and its window; in multiplayer mode 8 runs the per-player mode's leave/after/change callbacks around re-filling the window strings, otherwise resets both selections and the 30 string slots, runs the title mode's enter/leave/change callbacks, refills the strings and rebuilds the query windows. */
void Title2Function_0849C(int32_t mode)
{
    struct TitleMode { int32_t unk0; int32_t unk4; int32_t unk8; void (*change)(); void (*enter)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern uint32_t mNewMenu;
    extern int32_t D_8015D110[];
    extern struct TitleMode mMpModes[];
    extern struct TitleMode mModes[];
    extern int32_t D_8015CCD4[];
    extern int32_t mMpPositions[];
    extern void title_01718(void);
    extern void Title2Function_056D0(void);
    extern void func_80158A54(int32_t window, int32_t a, int32_t b);
    extern void iSetSelection(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    struct TitleMode *m;
    struct TitleMode *md;
    int32_t window;
    int32_t text;
    int32_t i;
    int32_t player;

    window = ((int32_t *)(mData + 0x8004))[0];
    if (mTitleMode == 8 && mode == 7) {
        title_01718();
        Title2Function_056D0();
    }
    for (i = 0; i < 7; i++) {
        if ((mode >> i) & 1) {
            mode = i;
            window = ((int32_t *)(mData + 0x8004))[mode];
            mNewMenu &= ~(1 << mode);
            break;
        }
    }
    if (mTitleMode == 8) {
        m = &mMpModes[D_8015D110[mode]];
        text = m->unk4;
        TextRemoveWindowNow(window);
        player = mode - 1;
        if (m->leave)
            m->leave(player);
        func_80158A54(window, m->unk0, text);
        if (m->after)
            m->after(player);
        if (mode == 0) {
            for (i = 0; i < 2; i++)
                if (mMpPositions[i] == 0)
                    m->change(i, D_8015CCD4[i]);
        } else
            m->change(player, D_8015CCD4[player]);
        return;
    }
    md = &mModes[mTitleMode];
    iSetSelection(0, 0, 0, 0, 0);
    iSetSelection(1, 0, 0, 0, 0);
    for (i = 0; i < 30; i++)
        ((int32_t *)(mData + 0x8020))[i] = -1;
    if (md->enter)
        md->enter();
    window = ((int32_t *)(mData + 0x8004))[mode];
    if (window != -1 && md->unk4)
        func_80158A54(window, md->unk0, md->unk4);
    if (md->leave)
        md->leave();
    if (md->change)
        md->change(D_8015CCD4[0]);
    title_01718();
}

/* Title2Function_08794 (offset placeholder; SF2 twin title_078FC): multiplayer option-screen controller. Renamed labels: D_80156BE4->D_8015CCD4. */
/* Title2Function_08794: Multiplayer title controller handler for one player: picks the player's mode (shared mode 0 until the player moves to his own column), moves the cursor up/down with wrap-around and column hand-over (mode 0 to the player's own mode when the arena list allows it, modes 2-3 back to the shared column when the other player is there), sends left/right to the mode's adjust handler, passes modes 4-5 to iProgramMpController, and handles the back button (leave or pop the title mode) and the select / last-item buttons. */
void Title2Function_08794(int32_t player, uint32_t pressed)
{
    struct MpMode { int32_t count; void *entries; void (*execute)(); void (*change)(); void (*adjust)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern int32_t mTitleMpMode[];
    extern int32_t TitleCurItem[] __asm__("D_8015CCD4");
    extern int32_t mMpPositions[];
    extern struct MpMode mMpModes[];
    extern uint32_t mMpArenasUnlocked[];
    extern uint8_t sf_elevator_door_info_npc;
    extern uint32_t mNewMenu;
    extern uint8_t *mData;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iProgramMpController(int32_t player, uint32_t pressed);
    extern void iChangeMpGeneric(int32_t player, int32_t count, int32_t value);
    extern void iLeaveMpOptions(int32_t player);
    extern void EGSDeviceGraphicsClearScreen(int32_t mode);
    extern void Title2LeaveMp_7DB4(void);
    extern void Title2Shutdown_2760(void);
    extern int32_t mTitleMode;
    extern int32_t title2Word_80121BC0;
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
    int32_t pos = mMpPositions[player];
    uint32_t mode;
    struct MpMode *m;
    int32_t item;

    if (pos == 0)
        mode = mTitleMpMode[0];
    else
        mode = mTitleMpMode[player + 1];
    m = &mMpModes[mode];
    if (pressed & 0xF000) {
        item = 1000;
        if (BitArrayTest(&pressed, 12))
            item = TitleCurItem[player] - 1;
        else if (BitArrayTest(&pressed, 14))
            item = TitleCurItem[player] + 1;
        if (item != 1000) {
        if (item < 0) {
            switch (mode) {
            case 0:
                m->change(player, 1000);
                if (TitleCurItem[player] == 0 && !BitArrayTest(mMpArenasUnlocked, sf_elevator_door_info_npc))
                    return;
                mMpPositions[player] = 1;
                m = &mMpModes[mTitleMpMode[player + 1]];
                break;
            case 2:
            case 3:
                if (mMpPositions[1 - player]) {
                    mMpPositions[player] = 0;
                    m->change(player, 1000);
                    m = &mMpModes[0];
                }
                break;
            }
            item = m->count - 1;
        } else if (item >= m->count) {
            if (mode == 0) {
                mMpPositions[player] = 1;
                m->change(player, 1000);
                m = &mMpModes[mTitleMpMode[player + 1]];
            } else switch (mode) {
            case 2:
            case 3:
                if (mMpPositions[1 - player]) {
                    mMpPositions[player] = 0;
                    m->change(player, 1000);
                    m = &mMpModes[0];
                }
                break;
            }
            item = 0;
        }
        m->change(player, item);
        } else if (m->adjust) {
            if (BitArrayTest(&pressed, 15))
                m->adjust(player, -1);
            else if (BitArrayTest(&pressed, 13))
                m->adjust(player, 1);
        }
        return;
    }
    if (mode - 4 < 2) {
        iProgramMpController(player, pressed);
        return;
    }
    if (BitArrayTest(&pressed, 4)) {
        SysPlaySong(5, 0, 0, 0);
        if (BitArrayTest(mMpArenasUnlocked, sf_elevator_door_info_npc)) {
            if (pos == 0) {
                if (mode == 0) {
                    mMpPositions[player] = 1;
                    iChangeMpGeneric(player, 0, 0);
                } else {
                    iLeaveMpOptions(player);
                    mTitleMpMode[0] = 0;
                    TitleCurItem[player] = 2;
                    mNewMenu |= 1;
                }
            } else if (mode - 2 < 2) {
                EGSDeviceGraphicsClearScreen(0);
                Title2LeaveMp_7DB4();
                Title2Shutdown_2760();
                mTitleMode = 20;
                title2Word_80121BC0 = 0;
            } else {
                mTitleMpMode[player + 1] = player + 2;
                TitleCurItem[player] = 4;
                mNewMenu |= 1 << (player + 1);
            }
        }
        return;
    }
    if (BitArrayTest(&pressed, 6)) {
        m->execute(player);
    } else if (BitArrayTest(&pressed, 11)) {
        if (mode - 2 < 2) {
            m->change(player, m->count - 1);
            m->execute(player);
        }
    }
}
