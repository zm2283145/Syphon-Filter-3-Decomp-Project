/* SF3 retail BIN/INIT.OVL +0x46BC. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_b.c (MIT).
 * SF3 player records are 1428 bytes with the interface at +0xF0 and the camera
 * at +0xF8 (SF2: 1372, +0xD8 and +0xE0). */
#include "sf2/recovered.h"

void SetupMultiplayer(void)
{
    typedef struct {
        SfAddress gobj;
        uint8_t unknown_004[236];
        SfAddress interface;
        uint8_t unknown_0f4[4];
        SfAddress camera;
        uint8_t unknown_0fc[1176];
    } SfPlayerInfo1428;
    extern SfPlayerInfo1428 gPlayerInfo[2];
    extern void EGSDisplaySplitScreen(SfAddress first, SfAddress second);
    extern void InterfaceSetClientRegion(SfAddress interface, SfAddress region);
    SfPlayerInfo1428 *first = &gPlayerInfo[0];
    SfPlayerInfo1428 *second = &gPlayerInfo[1];
    if (second->gobj != 0) {
        gMultiPlayerFlag = 1;
    } else {
        gMultiPlayerFlag = 0;
    }
    if (gMultiPlayerFlag) {
        EGSDisplaySplitScreen(*(SfAddress *)(uintptr_t)(gPlayerInfo[0].gobj + 8),
                              *(SfAddress *)(uintptr_t)(gPlayerInfo[1].gobj + 8));
        InterfaceSetClientRegion(first->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)first->camera + 12));
        InterfaceSetClientRegion(second->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)second->camera + 12));
    } else {
        InterfaceSetClientRegion(first->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)first->camera + 12));
    }
}
