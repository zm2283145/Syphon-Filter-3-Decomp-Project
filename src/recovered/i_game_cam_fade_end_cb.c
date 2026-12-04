#include <stdint.h>

/* iGameCamFadeEndCB: SF2 SYPHON.MAP name by position (iGameCamFadeStartCB, iGameCamFadeEndCB, iEndScriptedCam; SF3
 * 180 vs SF2 148 bytes). Fade-end callback of a scripted camera: clears the player's joystick flag, restores
 * interface mode 1, clears the scripted-camera flag, posts message 1/2 with 0x22 << 16 | object while the player is
 * alive (SF3 addition), ends the scripted camera on the object (iEndScriptedCam, SF2 positional name of 0x80039AE4),
 * clears a second flag (SF3 addition) and forgets the object. Global names are guesses. */
extern uint8_t *gPlayerInfo;
extern uint8_t **gGobjArray;
extern int32_t gScriptedCamObjID;     /* name is a guess */
extern uint8_t gScriptedCamActive;    /* name is a guess */
extern uint8_t gScriptedCamPending[]; /* name is a guess */
extern void InterfaceSetMode(int32_t a, int32_t mode);
extern void SysPostMessage(int32_t type, int32_t msg, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f);
extern void iEndScriptedCam(uint8_t *gobj, int32_t flag);

void iGameCamFadeEndCB(void)
{
    uint8_t *player = gPlayerInfo;
    int32_t hp;

    (*(uint8_t **)(*(uint8_t **)(player + 32) + 244))[20] = 0;
    InterfaceSetMode(0, 1);
    hp = *(int16_t *)(*(uint8_t **)(player + 24) + 8);
    gScriptedCamActive = 0;
    if (hp > 0)
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gScriptedCamObjID | 0x220000, 0, 0, 0);
    iEndScriptedCam(gGobjArray[gScriptedCamObjID], 1);
    gScriptedCamPending[0] = 0;
    gScriptedCamObjID = -1;
}