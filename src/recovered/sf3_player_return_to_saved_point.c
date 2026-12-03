#include "sf3/recovered.h"

/* sf3_player_return_to_saved_point: SF3-only routine (no SF2 prototype counterpart between
 * ObjectTeleportPlayer and ObjectDoQuip); the name is the guess already used by the matched caller
 * ssGabeReturnToSavedPoint. Teleports the player to the saved point and faces it along the saved
 * direction. Saved-point global names are guesses. */
extern int16_t gSavedPointSector;    /* guess (gp) */
extern int32_t gSavedPointDir[4];    /* guess */
extern int32_t gSavedPointPos[4];    /* guess */
extern void TerrainZoom(SfAddress gobj, int32_t *point, int sector, int flag);
extern int32_t ratan2(int32_t y, int32_t x);

void sf3_player_return_to_saved_point(SfAddress player)
{
    SfOffset4 rot;

    if (gSavedPointSector == -1)
        return;
    TerrainZoom(player, gSavedPointPos, gSavedPointSector, 1);
    rot.word[1] = ratan2(gSavedPointDir[0], gSavedPointDir[2]);
    EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)gSavedPointDir, rot.word);
    rot.word[2] = 0;
    *(SfOffset4 *)(*(uint8_t **)((uint8_t *)player + 12) + 192) = rot;
    gSavedPointSector = -1;
}
