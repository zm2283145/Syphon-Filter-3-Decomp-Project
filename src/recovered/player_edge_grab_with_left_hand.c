#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_player_edge_grab_with_left_hand.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void PlayerEdgeGrabWithLeftHand(char *gobj)
{
    extern char iPlayerEdgeGrabInfoIdle13_ForceLeftHand[];
    extern void CollisionGobjSetModeEdgeGrab(char *, char *);
    if (gobj && *(char **)(gobj + 12) && *(int *)(*(char **)(gobj + 12) + 0x160))
        CollisionGobjSetModeEdgeGrab(gobj, iPlayerEdgeGrabInfoIdle13_ForceLeftHand);
}
