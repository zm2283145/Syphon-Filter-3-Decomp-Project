#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_movement_find_gobj_on_list.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int iMovementFindGobjOnList(char *gobj)
{
    extern char *mMovementList;
    char *node;
    for (node = mMovementList; node; node = *(char **)(*(char **)(node + 12) + 0x18c)) {
        if (node == gobj)
            return 1;
    }
    return 0;
}
