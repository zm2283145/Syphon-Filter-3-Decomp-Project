#include "sf3/recovered.h"

extern void iGameCameraScriptedCamSubdividePathCurve(int16_t **ctrl, int16_t *out,
                                                     int32_t *count, int32_t depth);

void iGameCameraScriptedCamCreateSplineFromPath(const SfCameraPathPoint *points,
                                               int32_t count,
                                               SfCameraPathPoint *out,
                                               int32_t *out_count)
{
    SfCameraPathPoint left;
    SfCameraPathPoint middle;
    SfCameraPathPoint right;
    int16_t *ctrl[3];
    int32_t i;

    *out_count = 1;
    out[0] = points[0];
    for (i = 1; i < count - 1; i++) {
        iGameCameraScriptedCamGetMidPoint((const int16_t *)&points[i],
                                         (const int16_t *)&points[i - 1], (int16_t *)&left);
        left.w = -1;
        middle = points[i];
        iGameCameraScriptedCamGetMidPoint((const int16_t *)&points[i + 1],
                                         (const int16_t *)&points[i], (int16_t *)&right);
        right.w = -1;
        ctrl[0] = (int16_t *)&left;
        ctrl[1] = (int16_t *)&middle;
        ctrl[2] = (int16_t *)&right;
        out[(*out_count)++] = left;
        iGameCameraScriptedCamSubdividePathCurve(ctrl, (int16_t *)out, out_count, 0);
    }
    if (count >= 3)
        out[(*out_count)++] = right;
    out[(*out_count)++] = points[count - 1];
}
