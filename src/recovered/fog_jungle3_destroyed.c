#include "sf3/recovered.h"

extern SfAddress InitGlobal_80121BFC;
extern int32_t sf3_fog_jungle3_first_object;
extern void sf3_fog_jungle3_vector_call(uint8_t *input, const int32_t *vector,
                                       uint32_t mode);

void SF3FOG_Jungle3Destroyed(int16_t index)
{
    uint8_t *tracked = (uint8_t *)(uintptr_t)gGobjArray[sf3_fog_jungle3_first_object];

    if (*(const uint8_t *)(uintptr_t)(InitGlobal_80121BFC + index * 76 + 42) == 95) {
        const uint8_t *destroyed = (const uint8_t *)(uintptr_t)gGobjArray[index];
        const uint8_t *state = (const uint8_t *)(uintptr_t)*(const SfAddress *)(destroyed + 8);
        const int32_t *coords = (const int32_t *)(uintptr_t)*(const SfAddress *)(state + 12);
        int32_t from[4], to[4];
        int32_t distance;
        register int32_t *from_pos;

        from[0] = coords[5];
        from[1] = coords[6];
        from[2] = coords[7];
        from[1] = (int32_t)(0u - (uint32_t)from[1]);

        state = (const uint8_t *)(uintptr_t)*(const SfAddress *)(tracked + 8);
        coords = (const int32_t *)(uintptr_t)*(const SfAddress *)(state + 12);
        from_pos = from;
        to[0] = coords[5];
        to[1] = coords[6];
        to[2] = coords[7];
        to[1] = (int32_t)(0u - (uint32_t)to[1]);

        EGSGeometry_GetFuzzyDistancePoint2Point(to, from_pos, &distance);
        if (distance < 1280)
            sf3_fog_jungle3_vector_call(tracked, from_pos, 0);
    }
}
