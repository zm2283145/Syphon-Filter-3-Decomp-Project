/* ObjectSetBlinkingRadarOn: name from the SF2 prototype SYPHON.MAP. Flags the game object's radar blip as blinking
 * (+39 bit 0x20, plus 0x10 unless its class (+38) is 2 or 17) and adds it to the radar (ObjectRadarAdd) unless its
 * model is flagged and the object has no active state. Field names are guesses. */
#include <stdint.h>

extern uint8_t **gGobjArray;
extern uint8_t *gameObjectsInfo;
extern uint8_t *gameObjectsModelInfo;
extern void ObjectRadarAdd(int32_t id);

void ObjectSetBlinkingRadarOn(int32_t id)
{
    uint8_t *gobj = gGobjArray[id];
    uint8_t flags = gobj[39];

    gobj[39] = flags | 0x20;
    if (gobj[38] != 2 && gobj[38] != 17) {
        gobj[39] = flags | 0x30;
    }
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + id * 76) * 20 + 4) == 0
        || **(int32_t **)(gobj + 8) != 0) {
        ObjectRadarAdd(id);
    }
}