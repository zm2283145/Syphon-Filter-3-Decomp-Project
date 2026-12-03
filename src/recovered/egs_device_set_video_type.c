#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egsdevice_set_video_type.c; names from the SF2 SYPHON.MAP. */

void EGSDeviceSetVideoType(short mode)
{
    extern SfRectangleView sf_video_clear_rect_8011ede8;
    extern void ResetGraph(int);
    extern void SetVideoMode(int);
    SfRectangleView rect = sf_video_clear_rect_8011ede8;
    ResetGraph(0);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    SetVideoMode(mode);
}
