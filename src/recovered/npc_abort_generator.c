#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Built with cc1 -G16: gameObjectsInfo
 * is declared as a 12-byte view so it keeps retail's lui addressing while
 * the module variables stay GP-relative. */
extern short generatedID;
extern unsigned char NPCNumActive;
extern uint8_t *gameObjectsInfo[3]; /* 12-byte view: cc1 -G16 keeps lui addressing */
extern void GSDeactivateGameObject(uint8_t *gobj);

void NPCAbortGenerator(uint8_t *gobj)
{
    if (generatedID == *(short *)(gobj + 2)) {
        gobj[39] |= 2;
        NPCNumActive--;
        GSDeactivateGameObject(gobj);
        *(int *)(gameObjectsInfo[0] + generatedID * 76 + 44) = 0;
        {
            uint8_t *brain = *(uint8_t **)(gobj + 24);
            generatedID = -1;
            *(short *)(brain + 8) = -1;
        }
    }
}