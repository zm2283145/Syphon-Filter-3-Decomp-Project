/* iAssociateFireWithObject: ported from SF2 src/recovered/overlay_sweep_round8.c (SF2 INIT +0x61E0, 352 bytes;
 * SF2 main 7e9def8) onto SF3 INIT +0x621C; body unchanged. */
#include "sf2/recovered.h"

/* iAssociateFireWithObject: January SYPHON.MAP name. Raises the fire level of every object on the source fire list and
 * links them to the object, then walks the fire chain and computes each object fire offset once. */
void iAssociateFireWithObject(int32_t level, uint8_t *obj, uint8_t *src) {
    typedef struct { int32_t model; uint8_t pad04[0x44]; int16_t fireLink; int16_t pad4A; } GOInfoT;
    typedef struct { uint8_t f0; uint8_t f1; int16_t id; uint32_t w4; } GobjHdrT;
    typedef struct { int16_t count; int16_t pad[15]; SfAddress lists[8]; } ListSet;
    extern ListSet D_80168AA8;
    extern void iCalcOffsetOfFireFromObject(uint8_t *, uint8_t *);
    SfListNode *node;
    uint8_t *o;
    int32_t id;
    uint32_t w = *(uint32_t *)(src + 4);
    if (((w & 0xF000) >> 12) < level) {
        w &= 0xFF;
        if (level >= 8) {
            level = 7;
        }
        for (node = (SfListNode *)D_80168AA8.lists[w]; node != 0; node = (SfListNode *)node->next) {
            o = (uint8_t *)node->value;
            ((GOInfoT *)gameObjectsInfo)[((GobjHdrT *)o)->id].fireLink = ((GobjHdrT *)obj)->id;
            ((GobjHdrT *)o)->w4 = (((GobjHdrT *)o)->w4 & 0xFFFF0FFF) | ((level << 12) & 0xF000);
        }
        id = *(int16_t *)(obj + 2);
        do {
            obj = (uint8_t *)gGobjArray[id];
            if (!(obj[0x27] & 2)) {
                obj[0x27] |= 2;
                iCalcOffsetOfFireFromObject(obj, src);
            }
            id = *(int16_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x48);
        } while (id != -1);
    }
}
