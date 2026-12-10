#include <stdint.h>

/* SF3 retail 0x8004970C, 1444 bytes. The SF2 MAP name is corroborated by
 * SniperSetMode and iSniperClearMode caller bindings. Reconstructed from the
 * SF3 retail instructions after comparing SF1's aiming-mode entry helper.
 * SF3 has nine modes, object-local camera and UI records, and multiplayer or
 * hard-mode camera shake. Record views and local names describe accessed fields.
 * The existing G8 profile preserves the native scope-sound GP-relative load.
 * The switch table is verified separately and carries no new data credit. */

typedef struct SfSniperVector {
    int32_t x, y, z, pad;
} SfSniperVector;

extern int32_t iSniperGetHighestSetMode(uint8_t *state);
extern void JoystickSetCamtrollerModeSniper(uint8_t *, int32_t, int32_t);
extern void JoystickSetCamtrollerModeGrenade(uint8_t *, int32_t, int32_t);
extern void JoystickSetCamtrollerModeAim(uint8_t *, int32_t, int32_t);
extern void JoystickSetCamtrollerModeLook(uint8_t *, int32_t, int32_t);
extern void CameraSetTarget(uint8_t *, uint8_t *);
extern void CameraSetMoveValue(uint8_t *, uint8_t *, int32_t, uint8_t *);
extern void CameraShiftTarget(uint8_t *, uint8_t *);
extern void InterfaceSetMode(uint8_t *, int32_t);
extern uint8_t gMissionFailed[];
extern uint8_t gMultiPlayerFlag[];
extern uint8_t gDifficultyHard[];
extern int16_t sf3SniperScopeSound;
extern SfSniperVector D_8010CFCC;
extern SfSniperVector D_8010CFDC;
extern SfSniperVector D_8010CFEC;
extern SfSniperVector D_8010CFFC;
extern SfSniperVector D_8010D00C;
extern void *memset(void *, int32_t, uint32_t);
extern int32_t rand(void);

void iSniperUpdateMode(uint8_t *gobj, int32_t mode)
{
    uint8_t *data = *(uint8_t **)(gobj + 32);
    uint8_t *state = data + 536;
    uint8_t *player = *(uint8_t **)(data + 248);
    uint8_t *iface = *(uint8_t **)(data + 240);
    uint8_t active = 0;
    int32_t ui = 0;

    if ((uint32_t)iSniperGetHighestSetMode(state) < (uint32_t)mode) {
        int32_t value = 173;
        int32_t target = -1;

        *(int32_t *)(data + 540) = mode;
        switch (mode) {
        case 3:
            JoystickSetCamtrollerModeSniper(gobj, 1, 0);
            ui = 3;
            if (!state[409])
                *(int32_t *)(state + 96) = 827;
            target = *(int32_t *)(state + 96);
            value = 216;
            active = 1;
            break;
        case 2:
            if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 228) == 38)
                ui = 6;
            else
                ui = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228) != 35 ? 4 : 0;
            JoystickSetCamtrollerModeSniper(gobj, 1, 0);
            if (!state[409])
                *(int32_t *)(state + 92) = 827;
            target = *(int32_t *)(state + 92);
            value = sf3SniperScopeSound;
            active = 1;
            break;
        case 4:
        case 6:
            ui = mode == 6 ? 2 : 5;
            JoystickSetCamtrollerModeSniper(gobj, 1, 0);
            target = 367;
            active = 1;
            break;
        case 7:
        case 8:
            JoystickSetCamtrollerModeGrenade(gobj, 1, 0);
            if (mode == 8) {
                SfSniperVector a = D_8010CFCC;
                SfSniperVector b = D_8010CFDC;
                SfSniperVector c = D_8010CFEC;
                SfSniperVector d = D_8010CFFC;

                *(SfSniperVector *)(player + 176) = a;
                *(SfSniperVector *)(player + 196) = b;
                player[212] = 1;
                CameraSetTarget(*(uint8_t **)(player + 164) + 2268, player + 168);
                *(SfSniperVector *)(player + 176) = c;
                *(SfSniperVector *)(player + 196) = b;
                player[212] = 1;
                CameraSetMoveValue(*(uint8_t **)(player + 164) + 2440,
                                   *(uint8_t **)(player + 164) + 2472,
                                   *(int32_t *)(*(uint8_t **)(player + 164) + 2272), player + 168);
                *(SfSniperVector *)(player + 176) = d;
                *(SfSniperVector *)(player + 196) = b;
                player[212] = 1;
                CameraSetMoveValue(*(uint8_t **)(player + 164) + 2424,
                                   *(uint8_t **)(player + 164) + 2456,
                                   *(int32_t *)(*(uint8_t **)(player + 164) + 2272), player + 168);
            }
            break;
        case 1:
        case 5:
            JoystickSetCamtrollerModeAim(gobj, 1, 0);
            active = 1;
            break;
        case 9:
            JoystickSetCamtrollerModeLook(gobj, 1, 0);
            break;
        default:
            *(int32_t *)(data + 540) = 0;
            break;
        }
        *(int32_t *)(player + 176) = value;
        player[212] = 1;
        CameraSetMoveValue(*(uint8_t **)(player + 164) + 156,
                           *(uint8_t **)(player + 164) + 188,
                           *(int32_t *)(*(uint8_t **)(player + 164) + 4), player + 168);
        if (target > 0) {
            *(int32_t *)(player + 176) = target;
            player[212] = 1;
            CameraSetTarget(*(uint8_t **)(player + 164), player + 168);
        }
        if (ui && !gMissionFailed[0])
            InterfaceSetMode(iface, ui);
    }
    if ((gMultiPlayerFlag[0] || gDifficultyHard[0]) && active) {
        SfSniperVector limits = D_8010D00C;
        SfSniperVector copy;
        SfSniperVector point;

        memset(&point, 0, sizeof(point));
        point.x = rand() % 113 - 56;
        point.y = rand() % 113 - 56;
        point.z = 0;
        copy = point;
        *(SfSniperVector *)(player + 176) = copy;
        *(SfSniperVector *)(player + 196) = limits;
        player[212] = 1;
        CameraShiftTarget(*(uint8_t **)(player + 164) + 2268, player + 168);
    }
    if ((uint32_t)mode < 10)
        *(uint32_t *)(state + 8) |= 1u << mode;
    else
        (*(uint8_t **)(gobj + 8))[8] &= ~0x10;
}
