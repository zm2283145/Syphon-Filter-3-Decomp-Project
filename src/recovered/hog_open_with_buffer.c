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
