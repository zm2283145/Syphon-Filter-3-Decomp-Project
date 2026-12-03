/* PlayerFootCASAnimCB: name by position from the SF2 prototype SYPHON.MAP (between PlayerLeftFootCASAnimCB
 * and iPlayerRegisterPushForce); field meanings are guesses. */
#include <stdint.h>
#include <stddef.h>
extern uint8_t **gGobjArray;

void PlayerFootCASAnimCB(int16_t id)
{
    uint8_t *gobj = gGobjArray[id];
    uint8_t *info;
    uint8_t *foot;

    if (gobj == NULL) return;
    info = *(uint8_t **)(gobj + 12);
    if (info == NULL) return;
    foot = *(uint8_t **)(info + 352);
    if (foot == NULL) return;
    foot[284] = 0;
    foot[285] = 0;
    foot[286] = 0;
}

