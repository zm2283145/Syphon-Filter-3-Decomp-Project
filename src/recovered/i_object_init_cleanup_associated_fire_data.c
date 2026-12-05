/* iObjectInitCleanupAssociatedFireData: ported from SF2 src/recovered/overlay_sweep_round8.c (SF2 INIT +0x5FD8,
 * 368 bytes; SF2 main 7e9def8) onto its SF3 INIT +0x6014 twin; body unchanged. */
#include "sf2/recovered.h"

/* iObjectInitCleanupAssociatedFireData: January SYPHON.MAP name. Empties up to seven associated-fire lists, then
 * resets every path-driven type-7 object to its first point and its vehicle animation state. */
void iObjectInitCleanupAssociatedFireData(void) {
    typedef struct { int16_t count; int16_t pad[15]; SfAddress lists[8]; } ListSet;
    extern ListSet D_80168AA8;
    extern int32_t gLevelGameObjCount;
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void ObjectVehicleAnimDisplayState(uint8_t *, int32_t);
    int32_t i, n; SfListNode *node, *next; uint8_t *o;
    { int32_t m = 7; n = D_80168AA8.count; if (n > m) n = m; }
    for (i = 0; i < n; i++) {
        node = (SfListNode *)D_80168AA8.lists[i];
        while (node != 0) {
            next = (SfListNode *)node->next;
            EGSListRemove(&D_80168AA8.lists[i], node);
            node = next;
        }
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        o = (uint8_t *)gGobjArray[i];
        if (o[0x26] == 7 && (o[1] & 0x80)) {
            PathSetPositionToPoint(o, 0);
            if (*(uint16_t *)(gameObjectsInfo + *(int16_t *)(o + 2) * 0x4C + 0x4A) & 4) {
                ObjectVehicleAnimDisplayState(o, 0);
            }
        }
    }
}
