#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/friendly_face_list_revert.c, SF2 retail 0x800B9958); names from the SF2 SYPHON.MAP. */

void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t collect)
{
    extern int32_t gFaceListPreparedCount;
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern void iFaceListCollectGameObjectPolys(SfAddress);
    extern void iFaceListPrepare(SfAddress);
    if (gFaceListPreparedCount++ <= 0) {
        if (collect) {
            iFaceListCollectGameObjectPolys(gPlayerInfo[0]);
            if (gMultiPlayerFlag_far[0] != 0)
                iFaceListCollectGameObjectPolys(gPlayerInfo[0x165]);
        }
        iFaceListPrepare(gPlayerInfo[0]);
        if (gMultiPlayerFlag_far[0] != 0)
            iFaceListPrepare(gPlayerInfo[0x165]);
    }
}
