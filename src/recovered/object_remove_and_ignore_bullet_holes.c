#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_object_remove_and_ignore_bullet_holes.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void ObjectRemoveAndIgnoreBulletHoles(unsigned char *object)
{
    extern void EGSDisplayRemoveDamage(unsigned char *);
    if (object[0x24] & 0x80) {
        object[0x24] &= 0x7f;
        EGSDisplayRemoveDamage(object);
    }
}
