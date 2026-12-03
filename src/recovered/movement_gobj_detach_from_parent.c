#include "sf3/recovered.h"

/* Detaches a gobj by re-attaching it to no parent. Names from the SF2
 * prototype SYPHON.MAP (DetachFromParent follows AttachToParent there too). */
void MovementGobjDetachFromParent(uint8_t *gobj)
{
    extern void MovementGobjAttachToParent(uint8_t *gobj, uint8_t *parent);
    MovementGobjAttachToParent(gobj, 0);
}