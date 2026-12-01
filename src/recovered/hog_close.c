#include "sf3/recovered.h"

int32_t sf3_hog_close(SfAddress *hog)
{
    if (hog == 0 || *hog == 0 ||
        ((SfHog *)(uintptr_t)*hog)->header == 0)
        return 1;
    EGSMemFree(((SfHog *)(uintptr_t)*hog)->header);
    EGSMemFree(*hog);
    *hog = 0;
    return 0;
}
