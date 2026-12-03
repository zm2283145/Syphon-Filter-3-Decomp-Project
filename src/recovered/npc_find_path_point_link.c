#include <stdint.h>
#include <stddef.h>

/* Path points are 12 bytes: a flag half at +6 whose bits 8-11 select a
 * group bit, and three signed link indices at +8 (authored view). Name from
 * the SF2 prototype SYPHON.MAP. */
typedef struct SfNpcPathPoint12 {
    short unknown_00[3];
    unsigned short flags;
    signed char links[3];
    signed char unknown_0b;
} SfNpcPathPoint12;

int npcFindPathPointLink(SfNpcPathPoint12 *points, int index, unsigned int mask, unsigned int want)
{
    int found = -1;
    int i;
    for (i = 0; i < 3; i++) {
        int link = *(signed char *)((unsigned int)i + (unsigned int)points[index].links);
        if (link >= 0 && ((1 << ((points[link].flags & 0xf00) >> 8)) & mask) == want) {
            found = link;
            break;
        }
    }
    return found;
}