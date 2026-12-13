/* SF3 retail BIN/TITLE.OVL +0x5BF8: iTitleJoystick (1112 bytes). Written for SF3 from the retail disassembly; the assembler pads its .text to 1120 (8 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iTitleJoystick: title-screen pad handler for the current title mode. For each of the two pads it stops on an unplugged pad, checks the two cheat key entries (mode, item, buttons; a new press calls iTitleCheat), runs the key-repeat counter (10 frames, then every 3), edge-detects new presses and dispatches them: the mode select callback on X (pad 0, or the allowed items of modes 0, 10 and 13), the mode change callback on up/down, and SysPlaySong + iTitlePopMode on triangle in the modes flagged in the D_80150B54 bit array. Bit tests use the game's unaligned bit-array idiom (as in MENU iMenuJoystickHandle). */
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

typedef struct SfTitlePad { uint8_t status; uint8_t pad1[3]; uint16_t buttons; } SfTitlePad;
typedef struct SfTitleMode { int32_t flags; int32_t unk4; void (*select)(void); void (*change)(int32_t item); uint8_t unk10[16]; } SfTitleMode;
typedef struct SfTitleCheatKey { uint8_t mode; uint8_t item; uint16_t buttons; } SfTitleCheatKey;

void iTitleJoystick(int32_t mode)
{
    extern SfTitleMode mModes[];
    extern SfTitleCheatKey D_80157634[];
    extern uint32_t D_80157640[];
    extern int32_t D_80157648[];
    extern uint8_t D_80150B54[];
    extern int32_t mCurItem[];
    extern void EGSDeviceControllerRead(SfTitlePad **pad, int32_t port);
    extern void iTitleCheat(uint32_t index);
    extern void iTitlePopMode(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    SfTitleMode *m = &mModes[mode];
    SfTitlePad *pad;
    SfTitleCheatKey *cheat;
    uint32_t pressed;
    uint32_t buttons;
    uint32_t j;
    int32_t i;

    for (i = 0; i < 2; i++) {
        EGSDeviceControllerRead(&pad, i ? 4 : 0);
        if (pad->status == 0xff)
            return;
        buttons = pad->buttons;
        for (j = 0; j < 2; j++) {
            cheat = &D_80157634[j];
            if (mode == cheat->mode && mCurItem[0] == cheat->item && buttons == cheat->buttons &&
                D_80157640[i] != buttons) {
                D_80157640[i] = buttons;
                iTitleCheat(j);
                break;
            }
        }
        if (j < 2)
            return;
        if (buttons == D_80157640[i]) {
            if (--D_80157648[i] == 0) {
                D_80157648[i] = 3;
                D_80157640[i] = 0;
            }
        } else
            D_80157648[i] = 10;
        pressed = buttons & ~D_80157640[i];
        D_80157640[i] = buttons;
        if (pressed == 0)
            continue;
        if (mode == 8)
            continue;
        if (m->select && BIT_ARRAY_TEST(&pressed, 6)) {
            if (i == 0 || (mode == 0 && mCurItem[0] == 0) || (mode == 10 && mCurItem[0] == 1) || mode == 13) {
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
        if (BIT_ARRAY_TEST(D_80150B54, mode) && BIT_ARRAY_TEST(&pressed, 4)) {
            SysPlaySong(5, 0, 0, 0);
            iTitlePopMode();
        }
    }
}
