/* SF3 retail BIN/TITLE2.OVL +0xB78C..+0xBD68: iProgramMpController (1,500 bytes); the assembler pads its .text to 1,504 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iProgramMpController (SF2 twin name): multiplayer controller programming screen. Renamed labels: D_8011412C->D_80116E84, D_8014C0E8->D_80151214, D_80156BE4->D_8015CCD4, D_80157100->D_8015D210, D_80157108->D_8015D218. */
/* iProgramMpController: Multiplayer controller programming: on the button rows assigns each pressed button to the current action (clearing its old label and any other button with that action) and relabels it; on the accept row either restores the default map, checks that all eight buttons are assigned and copies them to gJoyMap (or jumps to the first unassigned one), and advances the player's menu; left/right cycle the default/custom/reset state with row highlighting; finally redraws the option. */
void iProgramMpController(int32_t player, uint32_t pressed)
{
    struct MpEntry { int32_t type; char **text; int32_t *strings; };
    struct MpMode { int32_t count; struct MpEntry *entries; int32_t unk8; void (*change)(); void (*enter)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern int32_t mTitleMpMode[];
    extern int32_t TitleCurItem[] __asm__("D_8015CCD4");
    extern struct MpMode mMpModes[];
    extern uint32_t D_8015D210[];
    extern uint8_t D_8015D218[];
    extern uint8_t controllerAssignments[][8];
    extern int32_t gJoyMap[][9];
    extern uint32_t mNewMenu;
    extern char D_80151214[];
    extern char *D_80116E84[];
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iInitializeMpControl(int32_t player);
    extern void iChangeMpControl(int32_t player, int32_t option);
    extern void iChangeMpGeneric(int32_t player, int32_t count, int32_t value);
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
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
    int32_t item = TitleCurItem[player];
    struct MpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    int32_t i;
    int32_t done;

    if (item < 8) {
        D_8015D210[player] = 0;
        for (i = 0; i < 8; i++) {
            if (BitArrayTest((uint32_t *)&pressed, i)) {
                int32_t j;
                uint8_t old = controllerAssignments[player][i];
                if (old != item && old != 0xFF)
                    entries[old].strings[1] = TextReplaceString(entries[old].strings[1], D_80151214);
                for (j = 0; j < 8; j++)
                    if (controllerAssignments[player][j] == item)
                        controllerAssignments[player][j] = 0xFF;
                controllerAssignments[player][i] = item;
                entries[item].strings[1] = TextReplaceString(entries[item].strings[1], D_80116E84[i]);
                SysPlaySong(5, 2, 0, 0);
            }
        }
        return;
    }
    entries += 8;
    if (BitArrayTest((uint32_t *)&pressed, 6)) {
        done = 0;
        switch (D_8015D210[player]) {
        case 2:
            for (i = 0; i < 9; i++)
                gJoyMap[player][i] = D_8015D218[i];
            iInitializeMpControl(player);
            break;
        case 1: {
            uint32_t bits = 0;
            for (i = 0; i < 8; i++)
                if (controllerAssignments[player][i] != 0xFF)
                    BitArraySet(&bits, controllerAssignments[player][i]);
            for (i = 0; i < 8; i++)
                if (!BitArrayTest(&bits, i))
                    break;
            if (i == 8) {
                for (i = 0; i < 8; i++)
                    gJoyMap[player][i] = controllerAssignments[player][i];
                done = 1;
            } else {
                iChangeMpControl(player, i);
            }
            break;
        }
        case 0:
            iInitializeMpControl(player);
            done = 1;
            break;
        }
        if (done) {
            mTitleMpMode[player + 1] = player + 2;
            TitleCurItem[player] = 4;
            mNewMenu |= 1 << (player + 1);
        }
        return;
    }
    if (BitArrayTest((uint32_t *)&pressed, 13)) {
        switch (D_8015D210[player]) {
        case 0:
            D_8015D210[player] = 1;
            TextSetStringIntensity(entries->strings[1], 0x8C, 0xF0, 0x8C);
            SysPlaySong(5, 2, 0, 0);
            break;
        case 1:
            D_8015D210[player] = 2;
            TextSetStringIntensity(entries->strings[1], 0x6E, 0x82, 0xC8);
            TextSetStringIntensity(entries->strings[2], 0xF0, 0x8C, 0x8C);
            SysPlaySong(5, 2, 0, 0);
            break;
        }
    } else if (BitArrayTest((uint32_t *)&pressed, 15)) {
        switch (D_8015D210[player]) {
        case 1:
            D_8015D210[player] = 0;
            TextSetStringIntensity(entries->strings[1], 0x6E, 0x82, 0xC8);
            SysPlaySong(5, 2, 0, 0);
            break;
        case 2:
            D_8015D210[player] = 1;
            TextSetStringIntensity(entries->strings[1], 0x8C, 0xF0, 0x8C);
            TextSetStringIntensity(entries->strings[2], 0x6E, 0x82, 0xC8);
            SysPlaySong(5, 2, 0, 0);
            break;
        }
    }
    iChangeMpGeneric(player, 8, D_8015D210[player]);
}
