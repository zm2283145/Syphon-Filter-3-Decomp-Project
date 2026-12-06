#include "sf3/recovered.h"

/* SF3 MAIN 0x80049CB0 (820 bytes). iSniperClearMode: twin of SF2 iSniperClearMode (SF2 0x80048B20, prototype
 * SYPHON.MAP name; opcode shape identical, 820 bytes), port of SF2 claude/sf2-match-main 6418a5a
 * (src/recovered/sf2_claude_main_r22.c) with the SF3 layout shifts: gobj sub-object fields +0x18 (sniper state +536,
 * player +248, interface +240, weapon bits +244), interface active flag +104 and mode word +100 (SF2 +100/+96). leaves
 * the player's highest active aim/sniper mode: for modes 2/3 re-arms the sniper camera target from the player's view
 * record (+0xA4: 827 when the camera is not in use, one word or the whole vector from +0x3C) when bit 11 of the weapon
 * bit array is set, then restores the camtroller mode (sniper, grenade after recording the manual aim point, aim or
 * look by mode), clears the request word and the HUD flag bit 4, resets the interface mode unless it is 11/12 (SF2
 * 10/11), clears the mode bit and the next highest set bit, and calls iSniperUpdateMode. Fresh C; 9-case switch with
 * its jump table at 0x8010D044 (SF2 0x8010A36C) */
void iSniperClearMode(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t x, y, z, pad; } SfSnVec;
    extern void JoystickSetCamtrollerModeSniper(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeGrenade(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeAim(uint8_t *gobj, int32_t a, int32_t b);
    extern void JoystickSetCamtrollerModeLook(uint8_t *gobj, int32_t a, int32_t b);
    extern void PlayerRecordGrenadeTargetPointUponManualAimRelease(uint8_t *gobj);
    extern void iSniperUpdateMode(uint8_t *gobj, int32_t mode);
    extern uint32_t sfSetMode(uint8_t *iface, int32_t mode) __asm__("InterfaceSetMode");
    uint8_t *state;
    uint8_t *player;
    uint8_t *iface;
    uint8_t *view;
    int32_t mode;
    uint8_t cleared = 0;

    state = *(uint8_t **)(gobj + 32) + 536;
    player = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 248);
    mode = iSniperGetHighestSetMode(state);
    iface = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 240);
    switch (mode) {
    case 3:
        if (BIT_ARRAY_TEST(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 244) + 476, 11)) {
            if (!state[409]) {
                *(int32_t *)(state + 96) = 827;
            } else {
                view = *(uint8_t **)(player + 164);
                if (!*(int32_t *)(view + 4))
                    *(int32_t *)(state + 96) = *(int32_t *)(view + 60);
                else
                    *(SfSnVec *)(state + 96) = *(SfSnVec *)(view + 60);
            }
            JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        }
        cleared = 1;
        break;
    case 2:
        if (BIT_ARRAY_TEST(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 244) + 476, 11)) {
            if (!state[409]) {
                *(int32_t *)(state + 92) = 827;
            } else {
                view = *(uint8_t **)(player + 164);
                if (!*(int32_t *)(view + 4))
                    *(int32_t *)(state + 92) = *(int32_t *)(view + 60);
                else
                    *(SfSnVec *)(state + 92) = *(SfSnVec *)(view + 60);
            }
            JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        }
        cleared = 1;
        break;
    case 4:
    case 6:
        JoystickSetCamtrollerModeSniper(gobj, 0, 0);
        cleared = 1;
        break;
    case 7:
        PlayerRecordGrenadeTargetPointUponManualAimRelease(gobj);
    case 8:
        JoystickSetCamtrollerModeGrenade(gobj, 0, 0);
        cleared = 1;
        break;
    case 1:
    case 5:
        JoystickSetCamtrollerModeAim(gobj, 0, 0);
        cleared = 1;
        break;
    case 9:
        JoystickSetCamtrollerModeLook(gobj, 0, 0);
        cleared = 1;
        break;
    }
    *(int32_t *)(state + 4) = 0;
    (*(uint8_t **)(gobj + 8))[8] &= ~0x10;
    if (*(int32_t *)(iface + 104) && (uint32_t)(*(int32_t *)(iface + 100) - 11) >= 2)
        sfSetMode(iface, 1);
    if (cleared)
        *(uint32_t *)(state + 8) &= ~(1 << mode);
    mode = iSniperGetHighestSetMode(state);
    *(uint32_t *)(state + 8) &= ~(1 << mode);
    iSniperUpdateMode(gobj, mode);
#undef BIT_ARRAY_TEST
}
