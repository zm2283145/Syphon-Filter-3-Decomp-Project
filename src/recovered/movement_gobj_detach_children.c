/* MovementGobjDetachChildren: name by position from the SF2 prototype SYPHON.MAP; SF3 detaches the single
 * child linked at move info +392 (layout guess). */
#include <stdint.h>
extern void MovementGobjDetachFromParent(void *gobj);

void MovementGobjDetachChildren(uint8_t *gobj)
{
    uint8_t *move = *(uint8_t **)(gobj + 12);
    void *child = *(void **)(move + 392);
    if (child != 0) {
        MovementGobjDetachFromParent(child);
    }
}

