#include "sf3/recovered.h"

/* EGSDisplayMonitorInit: SF2 SYPHON.MAP name by position (EGSDisplayFogSprite, EGSDisplayMonitorInit,
 * EGSDisplayMonitorOn in both games; SF3 348 vs SF2 272 bytes). Allocates a 92-byte monitor record for 'owner'
 * (size 140, two cleared tables at +12 and +28) and creates the shared monitor camera (gMonitorCam) on first use from
 * the default position and angles (sf3_monitor_camera_position / sf3_monitor_camera_angles: AUTHORED names). */
typedef struct {
    int16_t v[4];
} SfMonitorAngles;

extern const SfOffset4 sf3_monitor_camera_position; /* AUTHORED name */
extern SfMonitorAngles sf3_monitor_camera_angles;   /* AUTHORED name */
extern SfAddress gMonitorCam;

uint8_t *EGSDisplayMonitorInit(int32_t owner)
{
    uint8_t *mon = (uint8_t *)EGSMemMalloc(92);
    int32_t i;

    if (gMonitorCam == 0) {
        SfOffset4 position = sf3_monitor_camera_position;
        SfMonitorAngles angles = sf3_monitor_camera_angles;

        EGSCameraCreate(0, &position, 0, (uint8_t *)&angles, 4, 11, 100, &gMonitorCam);
    }
    mon[0] = 0;
    *(int16_t *)(mon + 4) = 0;
    *(int16_t *)(mon + 6) = 140;
    *(int32_t *)(mon + 8) = owner;
    for (i = 3; i >= 0; i--)
        ((int32_t *)(mon + 12))[i] = 0;
    for (i = 15; i >= 0; i--)
        ((int32_t *)(mon + 28))[i] = 0;
    return mon;
}