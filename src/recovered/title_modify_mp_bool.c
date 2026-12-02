#include "sf3/recovered.h"

/* SF2's mapped callee is TextSetStringIntensity. The corresponding SF3
 * callee role is inferred; its original SF3 symbol is not available. */
extern void sf3_text_set_string_intensity_role(uint32_t string, uint32_t red,
                                                uint32_t green, uint32_t blue);

void iModifyMpBool(const uint32_t *objects, uint32_t enabled)
{
    if (enabled) {
        sf3_text_set_string_intensity_role(objects[0], 55, 65, 100);
        sf3_text_set_string_intensity_role(objects[1], 180, 180, 240);
    } else {
        sf3_text_set_string_intensity_role(objects[0], 180, 180, 240);
        sf3_text_set_string_intensity_role(objects[1], 55, 65, 100);
    }
}
