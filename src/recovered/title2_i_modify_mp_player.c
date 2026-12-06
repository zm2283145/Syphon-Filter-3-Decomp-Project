/* SF3 retail BIN/TITLE2.OVL +0xAD40..+0xAF0C: iModifyMpPlayer (460 bytes); the assembler pads its .text to 464 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iModifyMpPlayer (SF2 twin): steps the selected field of a multiplayer player (model with wrap and loaded check, handicap in steps of 5 within 1..200, two on/off flags), then rebuilds the player and redraws the item. Renamed labels: D_8015655C->D_8015C6BC, D_801565E0->D_8015C79C, D_80156BE4->mCurItem. */
/* iModifyMpPlayer: Multiplayer player setup change: steps the selected field of a player left or right - the character model (wrapping 0..27 and skipping models not loaded, then copying the model name), the handicap (in steps of 5 within 1..200) or the two on/off flags - then rebuilds the player and redraws the changed item. */
void iModifyMpPlayer(int32_t player, int32_t dir)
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
    struct MpPlayer { char name[8]; uint32_t model : 8; uint32_t b8 : 1; uint32_t b9 : 1; uint32_t b10 : 1; uint32_t b11 : 5; uint32_t handicap : 8; uint32_t b24 : 8; uint8_t pad0c[0x38]; };
    extern struct MpPlayer gMpGameInfo[];
    extern int32_t mCurItem[];
    extern uint32_t D_8015C79C[];
    extern char *D_8015C6BC[];
    extern void iInitializeMpPlayer(int32_t player);
    extern void iChangeMpPlayer(int32_t player, int32_t item);
    struct MpPlayer *p;
    int32_t step, v;

    p = &gMpGameInfo[player];
    step = -1;
    if (dir == 1)
        step = 1;
    switch (mCurItem[player]) {
    case 0:
        do {
            if ((int32_t)(p->model + step) < 0) {
                p->model = step + 27;
            } else {
                p->model += step;
                if (p->model >= 27)
                    p->model = 0;
            }
        } while (!BitArrayTest(D_8015C79C, p->model));
        strcpy(p->name, D_8015C6BC[p->model]);
        break;
    case 1:
        step *= 5;
        v = p->handicap + step;
        if (v >= 1 && v <= 200)
            p->handicap += step;
        break;
    case 2:
        if (dir == 1)
            p->b9 = 1;
        else
            p->b9 = 0;
        break;
    case 3:
        if (dir == 1)
            p->b10 = 1;
        else
            p->b10 = 0;
        break;
    }
    iInitializeMpPlayer(player);
    iChangeMpPlayer(player, mCurItem[player]);
}
