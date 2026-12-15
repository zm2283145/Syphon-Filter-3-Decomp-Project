/* SF3 unit: hog_open_with_buffer | sf3_hog_open_with_buffer */
#include "sf3/recovered.h"

int32_t sf3_hog_open_with_buffer(const char *name, uint32_t parameter,
                                 SfAddress *hog, uint8_t *buffer,
                                 uint32_t reserved)
{
    SfAddress file;
    int32_t status;
    if (name == 0 || name == &sf3_hog_name_sentinel || hog == 0)
        return 1;
    *hog = 0;
    status = EGSFileOpen(name, &file);
    if (status == 0)
        status = EGSHogOpen_Common(file, parameter, hog, buffer, reserved);
    return status;
}

/* SF3 unit: hog_close | sf3_hog_close */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

int32_t EGSHogClose(SfAddress *hog)
{
    if (hog == 0 || *hog == 0 ||
        ((SfHog *)(uintptr_t)*hog)->header == 0)
        return 1;
    EGSMemFree(((SfHog *)(uintptr_t)*hog)->header);
    EGSMemFree(*hog);
    *hog = 0;
    return 0;
}

