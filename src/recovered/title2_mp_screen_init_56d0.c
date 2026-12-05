/* SF3 retail BIN/TITLE2.OVL +0x56D0: a multiplayer-screen initializer, a
 * 688-byte .text. No SF1/SF2 source; written from the retail disassembly. */
#include "sf2/recovered.h"

extern uint8_t *mData;
extern int32_t D_8015D110;
extern int32_t D_8015D114;
extern int32_t D_8015D118;
extern int32_t D_8015D12C;
extern int32_t D_8015D130;
extern int32_t mCurItem[];
extern char D_80151180[];
extern int32_t D_80150AD8;
extern int32_t D_8015C79C;
extern uint32_t D_8015C788;
extern uint32_t mMpArenasUnlocked;
extern int gCheatInfo;
extern void Title2Function_09818(int32_t value);

void Title2Function_056D0(void)
{
    int32_t left;
    int32_t middle;
    int32_t right;
    int32_t fallback;
    uint32_t unlocked;
    int cheats;
    uint8_t *data;

    D_8015D114 = 2;
    D_8015D118 = 3;
    D_8015D110 = 0;
    D_8015D12C = 1;
    D_8015D130 = 1;
    mCurItem[0] = 0;
    mCurItem[1] = 0;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
    left = TextAddWindow(-89, -27, 178, 99);
    TextSetWindowColor(left, 110, 130, 200);
    TextSetWindowJustification(left, 0);
    *(int32_t *)(mData + 0x8004) = left;
    middle = TextAddWindow(-160, 18, 150, 100);
    TextSetWindowColor(middle, 110, 130, 200);
    TextSetWindowJustification(middle, -1);
    *(int32_t *)(mData + 0x8008) = middle;
    right = TextAddWindow(10, 18, 150, 100);
    TextSetWindowColor(right, 110, 130, 200);
    TextSetWindowJustification(right, 1);
    *(int32_t *)(mData + 0x800C) = right;
    EGSFileOpen(D_80151180, (SfAddress *)(mData + 0x18CEC));
    EGSFileReadHogDirectory((SfFileSlot *)*(SfAddress *)(mData + 0x18CEC),
                            (SfHogSectorHeaderView *)(mData + 0x184EC));
    OpenHogForStreaming(D_80151180, (SfHogSectorHeaderView *)(mData + 0x184EC));
    Title2Function_09818(-1);
    data = mData;
    fallback = D_80150AD8;
    unlocked = D_8015C788;
    cheats = gCheatInfo;
    *(int32_t *)(data + 0x17CE8) = 4096;
    D_8015C79C = fallback;
    mMpArenasUnlocked = unlocked;
    if (cheats & 0x400)
        mMpArenasUnlocked = unlocked | 0x20;
    if (cheats & 0x800)
        mMpArenasUnlocked |= 0x40;
    if (cheats & 0x1000)
        mMpArenasUnlocked |= 0x80;
    if (cheats & 0x2000)
        mMpArenasUnlocked |= 0x100;
    if (cheats & 0x4000)
        mMpArenasUnlocked |= 0x200;
}
