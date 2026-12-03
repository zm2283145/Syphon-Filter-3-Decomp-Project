#include "sf3/recovered.h"

/* gFaceListPreparedCount and gMultiPlayerFlag are SF2 prototype SYPHON.MAP
 * counterpart names. gPlayerInfoFar aliases gPlayerInfo with absolute
 * addressing; gPlayer2InfoFar (second player record) is a guessed name. */
extern int32_t gFaceListPreparedCount;
extern uint8_t gMultiPlayerFlagFar[];
extern SfAddress gPlayerInfoFar[];
extern SfAddress gPlayer2InfoFar[];

void iFaceListRevert(SfAddress player);

void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void)
{
    if (gFaceListPreparedCount != 0) {
        if (--gFaceListPreparedCount <= 0) {
            iFaceListRevert(gPlayerInfoFar[0]);
            if (gMultiPlayerFlagFar[0]) {
                iFaceListRevert(gPlayer2InfoFar[0]);
            }
        }
    }
}
