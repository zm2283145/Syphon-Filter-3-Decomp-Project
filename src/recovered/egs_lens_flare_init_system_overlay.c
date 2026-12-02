#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round33.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void EGSLensFlareInitSystem(void *context)
{
    extern SfAddress Sf3LensFlareSourcesRole;
    extern SfAddress Sf3LensFlareResultsRole;
    extern SfAddress Sf3LensFlareCreateRole(SfAddress source, void *context);
    int32_t i = 0;
    SfAddress *dest = &Sf3LensFlareResultsRole;
    SfAddress *source = &Sf3LensFlareSourcesRole;
    while (i < 4) {
        *dest = Sf3LensFlareCreateRole(*source, context);
        source++;
        dest++;
        i++;
    }
}
