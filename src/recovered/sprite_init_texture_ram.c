#include "sf3/recovered.h"

/* SF2's mapped callees are EGSHogGetBlockByName and EGSTextureCreate. */
extern SfAddress sf3_egs_hog_get_block_by_name_role(SfAddress hog,
                                                     SfAddress name,
                                                     SfAddress texture);
extern SfAddress sf3_egs_texture_create_role(SfAddress texture);

uint8_t SpriteInitTextureRam(SfAddress hog, SfAddress name, SfAddress texture)
{
    uint8_t missing = sf3_egs_hog_get_block_by_name_role(hog, name, texture) == 0;
    if (missing == 1 && sf3_egs_texture_create_role(texture))
        missing = 0;
    return missing;
}
