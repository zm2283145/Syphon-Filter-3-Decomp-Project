#include "sf3/recovered.h"

void SF3ObjSnkfHitObject(int16_t id, int16_t source)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gLevelAlerted;
    register uint8_t *base __asm__("$23");
    extern int32_t D_8012A64C;
    extern void InterfaceMessage(int32_t window, char *text, int32_t flag);
    extern void SF3ObjSnkfRaiseAlert(uint8_t delayed);
    uint8_t *gobj;
    int32_t kind;
    gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    kind = gameObjectsInfo[id * 76 + 0x2A];
    if (source == *(int16_t *)(gPlayerInfo + 2)
        || (gMultiPlayerFlag && source == *(int16_t *)(sf_gPlayer2Info + 2))) {
        if ((uint32_t)(kind - 0x7B) < 2 || gobj[0x26] == 7 || gobj[0x26] == 0x11 || kind == 0x27) {
            if (!gLevelAlerted) {
                register char *text __asm__("$5");
                register int32_t window __asm__("$4") = D_8012A64C;
                register uint8_t *start __asm__("$5");
                __asm__ ("" : "=r"(window) : "0"(window));
                start = base;
                __asm__ ("" : "=r"(start) : "0"(start));
                text = (char *)(start + 0x4B0);
                InterfaceMessage(window, text, 0);
                SF3ObjSnkfRaiseAlert(0);
            }
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)source | 0x160000, 0, 0, 0);
        }
    }
}
