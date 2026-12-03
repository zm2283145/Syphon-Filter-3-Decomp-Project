#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_camera_update_frame_info_list.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iCameraUpdateFrameInfoList(char *camera)
{
    extern void iCameraUpdateFrameInfo(char *);
    int i;
    for (i = 0; i < *(int *)(camera + 0x98); i++)
        iCameraUpdateFrameInfo(*(char **)(camera + 0x9c) + i * 140);
}
