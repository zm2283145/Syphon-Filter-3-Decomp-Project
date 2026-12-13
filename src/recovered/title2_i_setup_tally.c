/* Adapted from SF2 src/recovered/sf2_i_setup_tally.c (b1fae538).
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf2/recovered.h"

#ifdef SF_PS1_MATCHING
#define TALLY_REGISTER(name) __asm__(name)
#else
#define TALLY_REGISTER(name)
#endif

/* TITLE2 +0x6F40. Build the two-player results screen, fold this
 * round into each player's totals and update their best times. */
void iSetupTally(void)
{
    typedef struct {
        uint8_t pad_00[12];
        int32_t round_ticks;
        int32_t pad_10;
        int32_t round_wins, round_deaths, round_kills;
        int32_t pad_20[2];
        int32_t matches, best_ticks, wins, deaths, kills;
        int32_t pad_3c[2];
    } SfTallyPlayer;
    typedef struct {
        uint32_t flags;
        char *text;
        uint32_t pad_08;
    } SfTallyLabel;
    extern uint8_t *mData;
    extern uint8_t tallyArena;
    extern char **tallyArenaNames;
    extern const char titleMpHogName[], tallyTimeFormat[], tallyRoundFormat[], tallyTotalFormat[];
    extern uint32_t tallyElapsedTicks;
    extern char tallyArenaText[], tallyElapsedText[], tallyShortLabels[][4];
    extern char *tallyHeaderText[2];
    extern char *tallyStatsHeading[];
    extern SfTallyLabel tallyLabels[];
    extern SfTallyPlayer tallyPlayers[2];
    extern void iTallySpriteLoader(uint32_t);
    extern int32_t TextAddString(int32_t, char *, int32_t, int32_t);
    extern uint32_t strlen(const char *);
    extern const char tallyBreak[], tallyNoBreak[];
    int32_t len;
    char buffer[40];
    int32_t window, index, elapsed, seconds;
    register char *heading TALLY_REGISTER("$6");
    register SfTallyPlayer *base TALLY_REGISTER("$22");
    SfTallyLabel *label = tallyLabels;
    SfTallyPlayer *player, *opponent;
    char (*shortLabel)[4];

    InterfaceSetMode(0, 10);
    EGSFileOpen(titleMpHogName, (SfAddress *)(mData + 0x18cec));
    EGSFileReadHogDirectory(*(SfFileSlot **)(mData + 0x18cec),
                            (SfHogSectorHeaderView *)(mData + 0x184ec));
    OpenHogForStreaming(titleMpHogName, (SfHogSectorHeaderView *)(mData + 0x184ec));
    iTallySpriteLoader((uint32_t)-1);

    /* Keep the elapsed time and statistics aligned for two-line arena names. */
    strcpy(tallyArenaText, tallyArenaNames[tallyArena]);
    len = strlen(tallyArenaText);
    for (index = 0; index < len; index++)
        if ((uint8_t)tallyArenaText[index] == '\n')
            break;
    elapsed = tallyElapsedTicks / 20;
    label->flags = 0;
    (label++)->text = (char *)tallyHeaderText;
    sprintf(tallyElapsedText, tallyTimeFormat, elapsed / 60, elapsed % 60,
            index >= len ? tallyBreak : tallyNoBreak);
    label->flags = 0;
    (label++)->text = (char *)(tallyHeaderText + 1);
    index = 144;
    shortLabel = tallyShortLabels;
    do {
        label->text = *shortLabel++;
        index++;
        label->flags = 0;
        label++;
    } while (index < 149);

    window = TextAddWindow(-73, -31, 146, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    window = TextAddWindow(-168, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8008) = window;
    window = TextAddWindow(-114, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    *(int32_t *)(mData + 0x800c) = window;
    window = TextAddWindow(72, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8010) = window;
    window = TextAddWindow(126, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    base = tallyPlayers;
    *(int32_t *)(mData + 0x8014) = window;

    for (index = 0, player = base; index < 2; index++, player++) {
        int32_t offset;
        /* Keep the current record as the induction pointer. */
#ifdef SF_PS1_MATCHING
        __asm__("" : "=r"(player) : "0"(player));
#endif
        player->wins += player->round_wins;
        player->kills += player->round_kills;
        player->deaths += player->round_deaths;

        opponent = (SfTallyPlayer *)((1 - index) * sizeof(*base) + (uintptr_t)base);
        if (opponent->round_ticks > 0 &&
            (opponent->round_ticks < opponent->best_ticks || opponent->best_ticks == 0))
            opponent->best_ticks = opponent->round_ticks;

        seconds = opponent->round_ticks / 20;
        heading = tallyStatsHeading[0];
        sprintf(buffer, tallyRoundFormat, heading, player->round_wins,
                player->round_kills, player->round_deaths, seconds / 60, seconds % 60);
        offset = index * 8;
        TextAddString(*(int32_t *)(mData + offset + 0x8008), buffer, -1, 0);

        seconds = opponent->best_ticks / 20;
        heading = tallyStatsHeading[1];
        sprintf(buffer, tallyTotalFormat, heading, player->wins,
                player->kills, player->deaths, seconds / 60, seconds % 60, player->matches);
        TextAddString(*(int32_t *)(mData + offset + 0x800c), buffer, -1, 0);
    }
}
