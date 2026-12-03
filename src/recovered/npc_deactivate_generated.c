/* NPCDeactivateGenerated: name from the SF2 prototype SYPHON.MAP; SF3 adds a gSysInfo / object-flag (0x400000) gate. */
#include <stdint.h>
extern int16_t gSysInfo[];
extern void GSDeactivateGameObject(const uint8_t *gobj);

int NPCDeactivateGenerated(uint8_t *gobj)
{
    int deactivated = 0;
    if (**(int32_t **)(gobj + 8)) {
        if (gSysInfo[0] != 0 || !(*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) & 0x400000)) {
            GSDeactivateGameObject(gobj);
            deactivated = 1;
        }
    }
    return deactivated;
}

