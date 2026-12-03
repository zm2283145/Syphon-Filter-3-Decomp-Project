#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_game_camera_remove_fixed_cam.c with SF3 field offsets/constants (5280->5356); names from the SF2 SYPHON.MAP. */

int iGameCameraRemoveFixedCam(uint8_t *camera, uint32_t mode, const uint8_t *frame, SfAddress wanted)
{
    uint8_t *entry = iGameCameraFindFixedCamListEntry(camera, mode, frame, wanted);
    if (entry) {
        EGSListRemove((SfAddress *)(camera + 0x14ec), (SfListNode *)entry);
        **(int **)entry = -1;
        return 1;
    }
    return 0;
}
