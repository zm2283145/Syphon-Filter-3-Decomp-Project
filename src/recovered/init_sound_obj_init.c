/* SF3 retail BIN/INIT.OVL +0x8F18..+0x9068: SOUNDObjInit (336 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SOUNDObjInit (SF2 twin): SOUND object init from the ambient-object sound table; type-20 default sound id 0x23 (SF2 0x29). Renamed labels: D_8016A3D0->D_801706F0. */
/* SOUNDObjInit: SOUND object init: clears +0x27, marks the object (+0x24 bit 2 set, bit 1 clear), looks its sound key up in the ambient-object sound table (0x8016A3D0) and copies the sound id and two bytes (or defaults for type 20), posts message 16/5 for type 127, and clears the mark when the key is not found. */
void SOUNDObjInit(struct Gobj { uint8_t pad00[0x24]; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; uint16_t f28; } *obj, int32_t id, int32_t type)
{
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    struct GOI { uint8_t pad00[0x4a]; int16_t f4a; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern LevelSoundSet D_801706F0;
    int32_t key;
    uint8_t found;
    int32_t i, n;

    key = gGOI[id].f4a;
    found = 0;
    obj->f27 = 0;
    obj->f24 = (obj->f24 & ~2) | 4;
    n = D_801706F0.count;
    for (i = 0; i < n; i++) {
        if (D_801706F0.info.ids[i] == key) {
            found = 1;
            if (type != 20) {
                obj->f28 = D_801706F0.info.ids2[i];
                obj->f26 = D_801706F0.info.a[i];
                obj->f25 = D_801706F0.info.b[i];
            } else {
                obj->f28 = 0x23;
                obj->f26 = 0;
                obj->f25 = 0;
            }
            if (type == 127)
                SysPostMessage(16, 5, id, id, 0, 0, 0, 0);
            break;
        }
    }
    if (!found)
        obj->f24 &= ~4;
}
