#include "sf3/recovered.h"

/* iGameCameraScriptedCamSetupPath: SF2 SYPHON.MAP name (same slot and size: after
 * iGameCameraScriptedCamCollapsePathToSinglePoint in both games, 480 bytes; the report's two units 0x80039354 (140)
 * and 0x800393E0 (340) are this one function - 0x800393E0 is only a jal target inside it). Builds the scripted camera's
 * position spline (cam+5512) from the source gobj's path (cam+5504) and, when the look-at object (cam+5508) is a class
 * 0x4D object, its look-at spline (cam+6496); short paths (< 48 time units) collapse to a single point. */
void iGameCameraScriptedCamSetupPath(uint8_t *cam, uint8_t flags, uint8_t fixup, int32_t mode)
{
    extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(int32_t flag);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    extern void iGameCameraFixUpLastPathPointOfScriptedCamera(uint8_t *player, uint8_t *source, uint8_t *target,
                                                              int32_t flags);
    extern void iGameCameraScriptedCamGetPathFromGobj(uint8_t *gobj, int32_t flags, int32_t *points, int32_t *count,
                                                      int32_t *time);
    extern int32_t iGameCameraScriptedCamRecordTimeAtSplinePoints_l(uint8_t *spline, uint8_t *other, int32_t count,
                                                                    int32_t time)
        __asm__("iGameCameraScriptedCamRecordTimeAtSplinePoints");
    uint8_t *rec = cam + 5504;
    uint8_t *pos_spline = cam + 5512;
    uint8_t *target = *(uint8_t **)(cam + 5508);
    uint8_t *look_spline = cam + 6496;
    uint8_t *source = *(uint8_t **)(cam + 5504);
    uint8_t look = gameObjectsInfo[*(int16_t *)(target + 2) * 76 + 42] == 0x4D;
    union {
        int32_t words[34];
        SfCameraPathPoint records[17];
    } points;
    int32_t count;
    int32_t time;
    int32_t pos_count;
    int32_t look_time;
    int32_t look_count;

    if (fixup && look) {
        FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
        iGameCameraFixUpLastPathPointOfScriptedCamera(gPlayerInfo_gobj, source, target, flags);
        FriendlyRevertPlayerAndCameraFaceListsAfterUse();
    }
    iGameCameraScriptedCamGetPathFromGobj(source, flags, points.words, &count, &time);
    iGameCameraScriptedCamCreateSplineFromPath(points.records, count,
                                              (SfCameraPathPoint *)pos_spline, &pos_count);
    if (look) {
        iGameCameraScriptedCamGetPathFromGobj(target, flags, points.words, &count, &look_time);
        iGameCameraScriptedCamCreateSplineFromPath(points.records, count,
                                                  (SfCameraPathPoint *)look_spline, &look_count);
    }
    if (iGameCameraScriptedCamRecordTimeAtSplinePoints_l(pos_spline, look_spline, pos_count, time) < 48 && look) {
        iGameCameraScriptedCamCollapsePathToSinglePoint(pos_spline, pos_count);
        if (iGameCameraScriptedCamRecordTimeAtSplinePoints_l(look_spline, pos_spline, look_count, time) < 48)
            iGameCameraScriptedCamCollapsePathToSinglePoint(look_spline, look_count);
        rec[1976] = 1;
    } else {
        rec[1976] = 0;
    }
    {
        int32_t t = time;
        int32_t c = pos_count;
        *(int16_t *)(rec + 1982) = mode;
        *(int16_t *)(rec + 1984) = 0;
        *(int16_t *)(rec + 1986) = 0;
        *(int16_t *)(rec + 1978) = t;
        *(int16_t *)(rec + 1980) = c;
    }
}