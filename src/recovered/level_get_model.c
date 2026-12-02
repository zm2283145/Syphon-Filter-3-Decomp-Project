#include "sf3/recovered.h"

extern SfAddress sf3_level_permanent_hog_word;
uint32_t sf3_level_model_lookup_call_view(SfAddress header, uint32_t value,
                                         uint32_t *output);

uint32_t LevelGetModel(uint32_t value, uint32_t *output)
{
    uint32_t result =
        sf3_level_model_lookup_call_view(sf3_level_permanent_hog_word, value,
                                        output);

    if (result)
        *output = 0;
    return result;
}
