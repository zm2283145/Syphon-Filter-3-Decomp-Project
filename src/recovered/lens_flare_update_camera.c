#include "sf3/recovered.h"

SfAddress iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(SfAddress camera);
void iEGSLensFlareCalculatePositionsAndRegisterInDisplay(SfAddress camera, SfAddress list);

void EGSLensFlareUpdateCamera(SfAddress camera)
{
    SfAddress list;

    if (*(SfAddress *)(uintptr_t)(camera + 0x1d4u) != 0) {
        list = 0;
        list = iEGSLensFlareGetCandidateLightSourcesAndCalculateBrightnesses(camera);
        iEGSLensFlareCalculatePositionsAndRegisterInDisplay(camera, list);
        EGSListFlush(&list);
    }
}
