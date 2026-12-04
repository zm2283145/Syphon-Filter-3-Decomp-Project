#include "sf3/recovered.h"

/* iCASProcessAnimDep: SF2 prototype SYPHON.MAP name. For each of the three CAS channels whose
 * request state is 2, applies the requested action, runs the action's dependency callback and/or
 * posts its message, then clears the channel. Table, struct and field names are guesses except
 * gCASAnimDataList. */
typedef struct { int16_t arg; int16_t pad; int16_t callback; int16_t message; } CASAction;
typedef struct { int32_t pad0; uint32_t flags; } CASAnimData;
typedef struct {
    int32_t channel;
    int32_t data[3];
    int32_t state[3];
    int32_t action[3];
    uint8_t pair[3][2];
    uint8_t pad46[2];
    int32_t param[3];
} CASDepState;

extern CASAction *gCASActionList[];      /* guess: 0x8012F480 */
extern CASAnimData *gCASAnimDataList[];
extern void (*gCASDepCallbacks[])(int id, int arg);   /* guess: 0x80115EE4 */
extern void iCASUpdateActionData(uint8_t *gobj, CASAction *action, uint8_t *pair, int param);

void iCASProcessAnimDep(uint8_t *gobj)
{
    CASDepState *dep = (CASDepState *)(*(uint8_t **)(*(uint8_t **)(gobj + 16) + 16) + 8);
    int i;

    for (i = 0; i < 3; i++) {
        if (dep->state[i] == 2) {
            CASAction *action = gCASActionList[dep->action[i]];
            CASAnimData *data = gCASAnimDataList[dep->data[i]];
            int param = dep->param[i];
            dep->channel = i;
            iCASUpdateActionData(gobj, action, dep->pair[i], param);
            if (data != NULL && (data->flags & 1) && action->callback != -1)
                gCASDepCallbacks[action->callback](*(int16_t *)(gobj + 2), action->arg);
            if (data != NULL && (data->flags & 2) && action->message != -1)
                SysPostMessage((uint8_t)action->message, 5, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
            dep->state[i] = 0;
            dep->data[i] = 255;
            dep->action[i] = 0;
            dep->pair[i][0] = 0;
            dep->pair[i][1] = 0;
            dep->param[i] = 0;
        }
    }
}
