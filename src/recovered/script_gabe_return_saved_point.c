#include "sf3/recovered.h"

/* SF3-only script command after ssGabeTeleport: runs a player routine (0x800491FC, which re-places the
 * player via TerrainZoom/ratan2 from a saved point) on player 0. All names here are guesses. */
extern SfAddress gPlayerInfo[];
void sf3_player_return_to_saved_point(SfAddress player);

void ssGabeReturnToSavedPoint(void)
{
    sf3_player_return_to_saved_point(gPlayerInfo[0]);
}