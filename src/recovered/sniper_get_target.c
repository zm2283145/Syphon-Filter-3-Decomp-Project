/* SniperGetTarget: name by position from the SF2 prototype SYPHON.MAP (SF1 counterpart in main_a_retail.c);
 * SF3 takes the sniper record and returns the hit/aim position records (+236 / +76; layout guesses). */
#include <stdint.h>
#include <stddef.h>
typedef struct { uint8_t pad0[8]; int32_t type; uint8_t pad1[60]; uint8_t *object; } LOSHit;
extern int32_t gLevelGameObjCount;
extern uint8_t **gGobjArray;
extern uint8_t gMultiPlayerFlag;

#define LOS_HIT_VALID(h) ({ int _v = 0; if ((h) != NULL && (uint32_t)((h)->type - 1) < 2) _v = 1; _v; })

uint8_t *SniperGetTarget(uint8_t *sniper, int32_t *out)
{
    uint8_t *data = *(uint8_t **)(sniper + 20);
    int32_t result = -1;

    if (out != NULL) {
        LOSHit *hit = (LOSHit *)(data + 140);
        if (LOS_HIT_VALID(hit)) {
            int id = ({ int _id = -1; if (hit != NULL && (uint32_t)(hit->type - 1) < 2) _id = *(uint16_t *)(hit->object + 20) & 0x3FF; _id; });
            if (id >= 0 && id < gLevelGameObjCount
                && (gGobjArray[id][38] == 2 || gMultiPlayerFlag)
                && *(int32_t *)(*(uint8_t **)(sniper + 32) + 548) != 0) {
                result = id;
            }
        }
    }
    if (out == NULL) {
        return data + 76;
    }
    *out = result;
    return data + 236;
}



