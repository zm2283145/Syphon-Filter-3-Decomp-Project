#include "sf3/recovered.h"
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. Authored views: a display keeps
 * a busy word at +0x14 and its animation list head at +0x8c; an animation's
 * first word is its list node and +0x10 points at a definition whose flag
 * word at +0x28 marks hierarchical animations (bit 22). */
int EGSDisplayDeleteAnim(uint8_t *display, uint8_t *anim)
{
    unsigned int flags;
    uint8_t *ha;
    if (*(int *)(display + 0x14) == 0) {
        if (anim == NULL)
            return 1;
        flags = *(unsigned int *)(*(uint8_t **)(anim + 0x10) + 0x28);
        if (*(void **)anim != NULL) {
            if (flags & 0x400000) {
                goto check;
                do {
                    EGSDisplayHAStop(anim, *(short *)(ha + 4));
                check:
                    ha = (uint8_t *)(uintptr_t)EGSDisplayGetHA(anim, -1);
                } while (ha != NULL);
            }
            EGSListRemove((SfAddress *)(display + 0x8c), *(SfListNode **)anim);
            *(void **)anim = NULL;
        }
    }
    return 0;
}