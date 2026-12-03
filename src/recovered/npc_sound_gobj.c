/* NPCSoundGobj: name and globals from the SF2 prototype SYPHON.MAP (NPCSoundGobj 0x800754B4). */
#include <stdint.h>
#include <stddef.h>

extern uint8_t **gGobjArray;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Info; /* name is a guess (second player info pointer) */
extern void NPCSound(int sound, int arg, int arg2, int id);

void NPCSoundGobj(int sound, int id, int arg, int arg2)
{
    uint8_t *gobj;
    uint8_t *brain;

    if (id >= 0) {
        gobj = gGobjArray[id];
        if (gobj == gPlayerInfo || gobj == gPlayer2Info) {
            if (sound != 4) {
                sound = 6;
            }
        } else {
            brain = *(uint8_t **)(gobj + 28);
            if (brain == NULL || !(*(int32_t *)brain & 0x80)) {
                return;
            }
        }
        if (arg == 0) {
            arg = *(int32_t *)(gobj + 12);
        }
        NPCSound(sound, arg, arg2, id);
    }
}


