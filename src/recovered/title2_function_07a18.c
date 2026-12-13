/* SF3 retail BIN/TITLE2.OVL +0x7A18..+0x7BFC: Title2Function_07A18 (484 bytes); the assembler pads its .text to 496 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_07A18 (SF2 twin title_06D34): multiplayer title preview update - services stream requests, shows the selected arena preview (dimmed in mode 8 unless unlocked) and both selected player previews when loaded. Renamed labels: D_8012A504->D_8012D6F8, func_80152500->Title2Function_07894. */
/* Title2Function_07A18: Multiplayer title preview update: services stream requests, then (outside the multiplayer sub-mode) shows the selected arena preview if it is loaded - dimmed in title mode 8 unless the arena is unlocked - and shows both selected player previews when their models are loaded (title_06BB0). */
void Title2Function_07A18(void)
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
    extern uint8_t *mData;
    extern int32_t mTitleMpMode;
    extern int32_t mTitleMode;
    extern uint32_t mMpArenasUnlocked[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t sf_elevator_door_info_npc;
    extern uint8_t gGameOptionFlagsB __asm__("gGameOptionFlags");
    extern uint8_t D_8012D6F8;
    extern void CheckStreamRequests(int32_t a);
    extern void Title2Function_07894(uint8_t *s, int32_t n, int32_t sel, int32_t big);
    uint32_t ok;
    int32_t arena;
    int32_t player;

    CheckStreamRequests(0);
    if (mTitleMpMode == 0) {
        /* Register hint (emits no instruction): keeps the mode in v1 and the constant 8 in v0 as in retail. */
        register int32_t mode __asm__("$3") = mTitleMode;
        arena = sf_elevator_door_info_npc;
        if (mode == 8)
            ok = BitArrayTest(mMpArenasUnlocked, arena);
        else
            ok = 1;
        if (BitArrayTest(mMpArenasLoaded, arena))
            Title2Function_07894(mData + 0x1C4F0, 10, arena, ok);
    }
    player = gGameOptionFlagsB;
    if (BitArrayTest(mMpPlayersLoaded, player))
        Title2Function_07894(mData + 0x1C6A8, 27, player, 1);
    player = D_8012D6F8;
    if (BitArrayTest(mMpPlayersLoaded, player))
        Title2Function_07894(mData + 0x1CB78, 27, player, 1);
}
