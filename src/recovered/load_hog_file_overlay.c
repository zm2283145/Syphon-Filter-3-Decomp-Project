#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round11.c
 * (2026 Timur Gagiev); see the project LICENSE. */
int32_t LoadHogFile(const char *directory, const char *stem,
                    SfAddress *hog, uint32_t parameter)
{
    extern const char Sf3LoadHogFormatRole[];
    char path[32];
    sprintf(path, Sf3LoadHogFormatRole, directory, stem);
    return EGSHogOpen(path, parameter, hog) == 0;
}
