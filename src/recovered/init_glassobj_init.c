/* SF3 retail BIN/INIT.OVL +0x7418: GLASSObjInit (616 bytes). The name follows the SF2
 * prototype SYPHON.MAP order (GENObjInit, GLASSObjInit, iObjectHelicopterAttachRotor),
 * which matches the SF3 layout; the body was recovered from an m2c draft for SF3.
 * Retail places iObjectHelicopterAttachRotor directly after it with no padding; compiled
 * together with helicopter_attach_rotor.c, finish_helicopter_init.c and
 * init_helicopterobj_init.c, the whole 0x7418-0x7868 allocation (1104 bytes) is exact. */
#include "sf3/recovered.h"

extern void InitCallee_80161B70(int16_t id, int32_t zero);
extern void InitCallee_8009B464(uint8_t *box);
extern uint8_t InitCallee_8016946C(SfAddress object, uint8_t value);
extern void InitCallee_8004E24C(uint8_t *object, void *source, int32_t mode);
extern void InitCallee_801644AC(uint8_t *object, int32_t x, int32_t y, int32_t z);
extern uint8_t InitGlobal_8012FB0C[];

void GLASSObjInit(uint8_t *object, int32_t mode)
{
    InitCallee_80161B70(*(int16_t *)(object + 2), 0);
    object[0x26] = (mode == 0x61) ? 3 : (mode == 0x29) ? 0xF : 0xE;
    *(int32_t *)(object + 0x10) = 0;
    object[0] &= 0x35;
    object[1] &= 0x7F;
    if ((uint32_t)(mode - 0x26) >= 2 && mode != 0x28) {
        if (mode != 0x24) {
            object[0] &= 0xFE;
            if ((uint32_t)(mode - 0x2B) < 2 || mode == 0x25) {
                InitCallee_8009B464(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10));
                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x3A) = 0x180;
                if (mode != 0x2B) {
                    InitCallee_8016946C((SfAddress)object, 0);
                }
            } else if (mode == 0x29) {
                InitCallee_8009B464(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10));
                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x3A) = 0x180;
            } else if (mode == 0x61) {
                (*(uint8_t **)(object + 8))[9] = 0x40;
                object[1] |= 0x80;
            }
        } else {
            object[0] |= 1;
            *(int32_t *)(*(uint8_t **)(object + 8) + 0x18) = 0;
            (*(uint8_t **)(object + 8))[9] = 0x17;
        }
    } else {
        object[0] |= 1;
        *(int32_t *)(*(uint8_t **)(object + 8) + 0x18) = 0;
        (*(uint8_t **)(object + 8))[9] = 0x15;
        object[0x24] |= 0x20;
    }
    if (((*(uint8_t **)(object + 8))[0xA] & 8) || object[0x26] == 0xF) {
        object[0x24] |= 0x80;
    } else {
        object[0x24] &= 0x7F;
    }
    InitCallee_8004E24C(object, InitGlobal_8012FB0C, 0);
    if (mode == 0x61 && !((*(uint8_t **)(object + 8))[0xA] & 8)) {
        object[0] |= 1;
        *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = -1;
    }
    InitCallee_801644AC(object, 0x20, 0x10, 0x20);
}
