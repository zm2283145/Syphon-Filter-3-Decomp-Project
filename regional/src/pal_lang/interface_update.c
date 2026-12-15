/* Localized PAL version of src/recovered/interface_update.c. Address notes below refer to that source. */
#define PAL_HUD_SHIFT ((PAL_HUD_GLYPHS - 19) * 16)
#include "sf3/recovered.h"

/* InterfaceUpdate: SF2 SYPHON.MAP name (same slot: after iPlaceTargetCursor; SF3 368 vs SF2 348 bytes - SF3 adds a mode 5
 * case). Per-frame update of both players' interfaces (gInterface[0..1]): target cursor (mode 1), radar, the owner's
 * weapon, countdown (+2952 record), markers; an animating interface (+108) skips the rest, otherwise the scope /
 * sniper doodads are updated by mode and the bars refreshed. iInterfaceModeFiveUpdate (0x80063224) is an AUTHORED
 * guess name for an SF3-only routine; the other callee names are the SF2 MAP names of the same call sites. */
void InterfaceUpdate(void)
{
    extern uint8_t *gInterface[];
    extern void iPlaceTargetCursor(uint8_t *iface);
    extern void iInterfaceUpdateRadar(uint8_t *iface);
    extern void WeaponUpdate(uint8_t *gobj);
    extern void iInterfaceCountdownUpdate(uint8_t *iface, uint8_t *cd);
    extern void iInterfaceUpdateMarkers(uint8_t *iface);
    extern void InterfaceAnimate(uint8_t *iface);
    extern void iInterfaceDoScope(uint8_t *iface);
    extern void iInterfaceModeFiveUpdate(uint8_t *iface);
    extern void InterfaceSetSniperDoodads(uint8_t *iface);
    extern void iInterfaceUpdateBars(uint8_t *iface);
    int32_t i;

    for (i = 0; i < 2; i++) {
        uint8_t *iface = gInterface[i];
        uint8_t *owner;

        if (iface == NULL)
            continue;
        owner = **(uint8_t ***)(iface + 32);
        if (*(int32_t *)(iface + 104) == 1)
            iPlaceTargetCursor(iface);
        if (*(int32_t *)(iface + (2320 + PAL_HUD_SHIFT)) != 0)
            iInterfaceUpdateRadar(iface);
        if (*(int32_t *)(iface + 32) != 0 && owner != NULL)
            WeaponUpdate(owner);
        if (*(int32_t *)(iface + (3160 + PAL_HUD_SHIFT)) != 0)
            iInterfaceCountdownUpdate(iface, iface + (2952 + PAL_HUD_SHIFT));
        if (*(int32_t *)(iface + (740 + PAL_HUD_SHIFT)) != 0)
            iInterfaceUpdateMarkers(iface);
        if (*(int32_t *)(iface + 108) != 0) {
            InterfaceAnimate(iface);
            continue;
        }
        switch (*(int32_t *)(iface + 104)) {
        case 0:
        case 14:
            break;
        case 4:
            iInterfaceDoScope(iface);
            InterfaceSetSniperDoodads(iface);
            break;
        case 5:
            iInterfaceModeFiveUpdate(iface);
            break;
        case 6:
            InterfaceSetSniperDoodads(iface);
            break;
        }
        if (*(int32_t *)(iface + 32) != 0)
            iInterfaceUpdateBars(iface);
    }
}
