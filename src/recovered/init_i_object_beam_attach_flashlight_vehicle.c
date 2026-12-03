/* SF3 retail BIN/INIT.OVL +0x65E4: iObjectBeamAttachFlashlightVehicle. Ported from the SF2 recovered
 * src/recovered/overlay_init_round132.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
#include "sf2/recovered.h"

void iObjectBeamAttachFlashlightVehicle(uint8_t *object, uint8_t *source)
{
    typedef struct ObjectRecord {
        uint8_t before[0x24];
        SfAddress handle;
        uint8_t after[76 - 0x28];
    } ObjectRecord;
    extern uint8_t *InitCallee_80026274(int32_t size);
    extern void InitCallee_80017A80(uint8_t *beam);
    extern void InitCallee_80047984(uint8_t *object, int32_t kind);
    extern void InitCallee_800247A4(uint8_t *value);
    extern void InitCallee_8002497C(SfAddress a, SfAddress b);
    extern SfAddress InitGlobal_80121BFC;
    uint8_t *handle = InitCallee_80026274(8);
    uint8_t *beam = InitCallee_80026274(0x50);
    *(SfAddress *)handle = (SfAddress)(uintptr_t)beam;
    InitCallee_80017A80(beam);
    *(uint32_t *)(*(SfAddress *)handle + 4) |= 2;
    ((ObjectRecord *)(uintptr_t)InitGlobal_80121BFC)[*(int16_t *)(object + 2)].handle =
        (SfAddress)(uintptr_t)handle;
    object[0] |= 2;
    InitCallee_80047984(object, 2);
    InitCallee_800247A4((uint8_t *)(uintptr_t)(*(SfAddress *)handle + 8));
    {
        SfAddress beamAddress = *(SfAddress *)handle;
        SfAddress sourceAddress = *(SfAddress *)(source + 8);
        InitCallee_8002497C(*(SfAddress *)(beamAddress + 8),
                             *(SfAddress *)(sourceAddress + 0xC));
    }
    *(uint32_t *)(handle + 4) &= 0xFFFEFFFF;
    source[0] |= 2;
    *(uint16_t *)(handle + 4) = *(uint16_t *)(source + 2);
}
