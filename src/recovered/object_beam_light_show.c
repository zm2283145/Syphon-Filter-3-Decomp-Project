#include "sf3/recovered.h"

/* ObjectBeamLightShow: SF2 SYPHON.MAP name by position (SF2 order ObjectBeamLightConsider, ObjectBeamLightShow,
 * ObjectBeamLightHide, ObjectBeamSourceCanHaveLensFlare; SF3 364 vs SF2 452 bytes). Turns a beam light on unless it
 * is already lit (beam params +4 bit 16) or its switch object (info +72) is an active object with health left:
 * re-evaluates it (ObjectBeamLightConsider, SF2 positional name of 0x80047A14) and, when that lit it, enables the
 * display flashlight and shows the light in the source object's sectors. */
void ObjectBeamLightShow(uint8_t *gobj)
{
    extern void ObjectBeamLightConsider(uint8_t *gobj);
    extern void EGSDisplayFlashlightOn(int32_t light);
    extern void ObjectFlashlightSectorsShow(uint8_t *gobj, int32_t light);
    uint8_t *beam = *(uint8_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36);
    uint8_t *source;
    uint8_t *other;

    if (*(int16_t *)(beam + 4) != -1)
        source = gGobjArray[*(int16_t *)(beam + 4)];
    else
        source = NULL;
    if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72) != -1)
        other = gGobjArray[*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72)];
    else
        other = NULL;
    if (beam != NULL && !(*(uint32_t *)(beam + 4) & 0x10000)
        && (other == NULL || !(other[0] & 0x40) || *(int16_t *)(*(uint8_t **)(other + 24) + 8) <= 0)) {
        ObjectBeamLightConsider(gobj);
        if (*(uint32_t *)(beam + 4) & 0x10000) {
            EGSDisplayFlashlightOn(*(int32_t *)beam);
            if (source != NULL)
                ObjectFlashlightSectorsShow(source, *(int32_t *)beam);
        }
    }
}