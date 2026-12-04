#include "sf3/recovered.h"

/* iCollisionCalculateRelocation: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800B4034); symbols relocated to SF3 addresses. */

void iCollisionCalculateRelocation(uint8_t *data)
{
    typedef struct { int32_t vx, vy, vz, pad; } RelocVector;
    typedef struct {
        uint8_t pad_00[0x10];
        int32_t depth_10;
        int32_t position[3];
        uint8_t pad_20[4];
        uint8_t *face_24;
        uint8_t pad_28[0xC];
        int32_t distance_34;
        uint32_t flags_38;
        int32_t limit_3c;
        int32_t reach_40;
        uint8_t pad_44[0x10];
        RelocVector push_54;
        RelocVector slide_64;
        int32_t rest_74[3];
    } RelocData;
    RelocData *reloc = (RelocData *)data;
    int32_t direction[3];
    int32_t scaled[3];
    int32_t scale;
    int32_t reach, limit, depth, amount;
    int16_t *normal;

    depth = reloc->depth_10 << 12;
    reach = reloc->reach_40;
    normal = *(int16_t **)(reloc->face_24 + 8);
    limit = reloc->limit_3c;
    if (reloc->distance_34 >= reach) {
        if (!(reloc->flags_38 & 0x10)) {
            direction[0] = normal[0];
            direction[1] = normal[1];
            direction[2] = normal[2];
        } else {
            direction[0] = -normal[0];
            direction[1] = -normal[1];
            direction[2] = -normal[2];
        }
        amount = reach - limit + depth;
        reloc->push_54.vx = EGSMathFIXMul(direction[0], amount);
        reloc->push_54.vy = EGSMathFIXMul(direction[1], amount);
        reloc->push_54.vz = EGSMathFIXMul(direction[2], amount);
        if (amount <= 0) {
            reloc->slide_64 = reloc->push_54;
        } else {
            reloc->slide_64.vx = EGSMathFIXMul(direction[0], reach);
            reloc->slide_64.vy = EGSMathFIXMul(direction[1], reach);
            reloc->slide_64.vz = EGSMathFIXMul(direction[2], reach);
        }
        reloc->rest_74[0] = reloc->push_54.vx - reloc->slide_64.vx;
        reloc->rest_74[1] = reloc->push_54.vy - reloc->slide_64.vy;
        reloc->rest_74[2] = reloc->push_54.vz - reloc->slide_64.vz;
    } else {
        {
            int32_t *scale_p = &scale;
            *scale_p = EGSMathFIXDiv(limit - depth, reach);
        }
        {
            int32_t *out = scaled;
            out[0] = EGSMathFIXMul(reloc->position[0], scale);
            out[1] = EGSMathFIXMul(reloc->position[1], scale);
            out[2] = EGSMathFIXMul(reloc->position[2], scale);
        }
        reloc->push_54.vx = scaled[0] - reloc->position[0];
        reloc->push_54.vy = scaled[1] - reloc->position[1];
        reloc->push_54.vz = scaled[2] - reloc->position[2];
        reloc->slide_64 = reloc->push_54;
        reloc->rest_74[0] = 0;
        reloc->rest_74[1] = 0;
        reloc->rest_74[2] = 0;
    }
    ((struct { uint32_t low : 5; uint32_t near : 1; uint32_t high : 26; } *)&reloc->flags_38)->near = limit - reach - depth < 0x4CC1;
}
