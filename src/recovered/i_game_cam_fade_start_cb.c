#include <stdint.h>

/* iGameCamFadeStartCB: SF2 SYPHON.MAP name by position (iGameCameraScriptedCamUpdatePath, iGameCamFadeStartCB,
 * iGameCamFadeEndCB; SF3 168 vs SF2 140 bytes). Fade-start callback of a scripted camera: clears the player's
 * joystick flag (+20), switches the interface to mode 11 and posts message 16/4 for the scripted-camera object and,
 * while the player is alive (SF3 addition), message 1/2 with 0x21 << 16 | object. gScriptedCamObjID is a guessed name. */
extern uint8_t *gPlayerInfo;
extern int32_t gScriptedCamObjID; /* name is a guess */
extern void InterfaceSetMode(int32_t a, int32_t mode);
extern void SysPostMessage(int32_t type, int32_t msg, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f);

void iGameCamFadeStartCB(void)
{
    uint8_t *player = gPlayerInfo;

    (*(uint8_t **)(*(uint8_t **)(player + 32) + 244))[20] = 0;
    InterfaceSetMode(0, 11);
    SysPostMessage(16, 4, gScriptedCamObjID, gScriptedCamObjID, 0, 0, 0, 0);
    if (*(int16_t *)(*(uint8_t **)(player + 24) + 8) > 0)
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gScriptedCamObjID | 0x210000, 0, 0, 0);
}