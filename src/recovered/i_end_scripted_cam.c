#include <stdint.h>

/* iEndScriptedCam: SF2 SYPHON.MAP name by position (iGameCamFadeEndCB, iEndScriptedCam, CAMERAObjDispatch; SF3 308 vs
 * SF2 328 bytes). Ends a scripted camera: while the fade flag is set it only re-arms itself as the interface done
 * callback (iGameCamFadeEndCB, interface mode 12, remembering the object); otherwise it returns the player's camera to scripted-controller mode,
 * requests a get-behind if the joystick mode was 18, restores the interface mode, clears the scripted-camera state,
 * re-adds the use strings and runs (once) the pending end callback. Global names are guesses. */
extern uint8_t *gPlayerInfo;
extern int32_t gScriptedCamObjID;    /* name is a guess */
extern uint8_t gScriptedCamActive;   /* name is a guess */
extern int32_t gScriptedCamTime;     /* name is a guess */
extern int32_t gScriptedCamPoint;    /* name is a guess */
extern void (*gScriptedCamEndCallback)(void); /* name is a guess */
extern void InterfaceSetMode(int32_t a, int32_t mode);
extern void InterfaceSetDoneCallback(int32_t a, void (*cb)(uint8_t *, uint8_t));
extern void JoystickSetCamtrollerModeScripted(uint8_t *a, int32_t b, uint8_t *c, uint8_t *d, uint8_t e);
extern void JoystickCameraRequestGetBehind(uint8_t *gobj);
extern void UseReAddUseStringsAfterScriptCamEnd(int32_t id);
extern void iGameCamFadeEndCB(uint8_t *gobj, uint8_t flag);

void iEndScriptedCam(uint8_t *gobj, uint8_t flag)
{
    uint8_t *player = gPlayerInfo;
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(player + 32) + 244);
    uint8_t getBehind = *(int32_t *)(joy + 472) == 18;
    void (*cb)(void);

    if (gScriptedCamActive) {
        joy[20] = 1;
        if (gScriptedCamObjID == -1)
            gScriptedCamObjID = *(int16_t *)(gobj + 2);
        InterfaceSetMode(0, 12);
        InterfaceSetDoneCallback(0, iGameCamFadeEndCB);
        return;
    }
    if (gobj[0])
        flag = 1;
    JoystickSetCamtrollerModeScripted(player, 0, player, player, flag);
    if (getBehind)
        JoystickCameraRequestGetBehind(player);
    InterfaceSetMode(*(int32_t *)(*(uint8_t **)(player + 32) + 240), 1);
    gScriptedCamTime = 0;
    gScriptedCamPoint = -1;
    UseReAddUseStringsAfterScriptCamEnd(((struct { int16_t type; int16_t id; } *)player)->id);
    cb = gScriptedCamEndCallback;
    if (cb != 0) {
        gScriptedCamEndCallback = 0;
        cb();
    }
}