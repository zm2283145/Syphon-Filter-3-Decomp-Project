#include "sf3/recovered.h"

int32_t EGSHogOpen(const char *name, uint32_t parameter, SfAddress *hog)
{
    SfAddress file;
    int32_t status;
    if (name == 0 || name == &sf3_hog_name_sentinel || hog == 0)
        return 1;
    *hog = 0;
    status = EGSFileOpen(name, &file);
    if (status == 0)
        status = EGSHogOpen_Common(file, parameter, hog, 0, 0);
    return status;
}
