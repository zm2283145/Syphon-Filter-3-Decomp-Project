/* SF3 USA retail TITLE2 +0x8E18..+0x9358: iTitleJoystick, 1344 bytes.
 * The existing TITLE pad handler supplies the shared key-repeat and
 * unaligned bit-array idioms. SF3 retail determines the mode-2 gate,
 * mode-15 selection controls, two hidden unlock chords and multiplayer
 * dispatch. Names follow the SF2 original MAP order iTitleJoystickMp,
 * iTitleJoystick, iTitleHandleOff; no prototype code is admitted.
 * These structures are access views, not claims of complete input records.
 * All original code and the sole allocated .text match, with no data credit.
 */
#include "sf2/recovered.h"

#define BIT_ARRAY_TEST(ptr, idx) ({ \
    uint32_t *p_ = (uint32_t *)(ptr); \
    uint32_t *b_ = p_; \
    uint32_t t_ = (uint32_t)p_ & 3; \
    int32_t i_ = (idx); \
    int32_t w_; \
    uint32_t m_; \
    if (t_) { \
        i_ += t_ << 3; \
        b_ = (uint32_t *)((uint32_t)p_ & ~3u); \
    } \
    w_ = i_ >> 5; \
    m_ = 1 << (i_ & 0x1f); \
    (b_[w_] & m_); \
})


typedef struct SfTitlePad { uint8_t status; uint8_t unknown1[3]; uint16_t buttons; } SfTitlePad;
typedef struct SfTitleMode { int32_t unknown0, unknown4; void (*select)(void); void (*change)(int32_t item); uint8_t unknown10[16]; } SfTitleMode;

extern SfTitleMode mModes[];
extern int32_t mTitleMode;
extern uint8_t *mData;
extern uint32_t D_8015E700;
extern int32_t mMpArenasUnlocked;
extern int32_t D_8015D1FC;
extern int32_t gCheatInfo;
extern int32_t mTitleMpMode[];
extern uint32_t D_8015D200[];
extern int32_t D_8015D208[];
extern int32_t mCurItem[];
extern uint8_t D_80150E3C[];
extern int32_t EGSDeviceControllerRead(SfTitlePad **, uint32_t);
extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
extern void Title2Function_05CC4(uint32_t pressed);
extern void Title2Function_08794(int32_t player, uint32_t pressed);
extern void iTitlePopMode(void);

void iTitleJoystick(int32_t mode)
{
    SfTitleMode *m = &mModes[mode];
    SfTitlePad *pad;
    uint32_t pressed;
    uint32_t buttons;
    int32_t i;

    if (mTitleMode == 2 && *(int32_t *)(mData + 0x9A7C) == 6)
        return;
    for (i = 0; mode == 15 ? i <= 0 : i < 2; i++) {
        EGSDeviceControllerRead(&pad, i ? 4 : 0);
        if (pad->status == 0xFF)
            return;
        buttons = pad->buttons;
        D_8015E700 = buttons;
        if (i == 0 && mTitleMode == 15 && mMpArenasUnlocked != -1 && D_8015D1FC == 1 && buttons == 0x25) {
            SysPlaySong(5, 0, 0, 0);
            mMpArenasUnlocked = -1;
            gCheatInfo |= 0x8000;
            return;
        }
        if (i != 0 && mMpArenasUnlocked != -1 && D_8015E700 == 0x8C && mTitleMpMode[0] == 0) {
            SysPlaySong(5, 0, 0, 0);
            mMpArenasUnlocked = -1;
            return;
        }
        if (buttons == D_8015D200[i]) {
            if (--D_8015D208[i] == 0) {
                D_8015D208[i] = 3;
                D_8015D200[i] = 0;
            }
        } else
            D_8015D208[i] = 10;
        pressed = buttons & ~D_8015D200[i];
        D_8015D200[i] = buttons;
        if (mode == 0) {
            mCurItem[0] = 0;
            m->select();
            return;
        }
        if (pressed == 0)
            continue;
        if (mode == 15) {
            Title2Function_05CC4(pressed);
            return;
        }
        if (mode != 8) {
            if (m->select && BIT_ARRAY_TEST(&pressed, 6)) {
                if (i == 0 || (mode == 0 && mCurItem[0] == 0) ||
                    (mode == 10 && mCurItem[0] == 1) || mode == 13 || mode == 1) {
                    m->select();
                    return;
                }
            }
            if (m->change) {
                if (BIT_ARRAY_TEST(&pressed, 14) || BIT_ARRAY_TEST(&pressed, 13))
                    m->change(mCurItem[0] + 1);
                if (BIT_ARRAY_TEST(&pressed, 12) || BIT_ARRAY_TEST(&pressed, 15))
                    m->change(mCurItem[0] - 1);
            }
            if (BIT_ARRAY_TEST(D_80150E3C, mode) && BIT_ARRAY_TEST(&pressed, 4)) {
                SysPlaySong(5, 0, 0, 0);
                iTitlePopMode();
            }
        } else {
            Title2Function_08794(i, pressed);
        }
    }
}

#undef BIT_ARRAY_TEST
