#include "sf3/recovered.h"

/* Adapted from the MIT-licensed SF2 recovered overlay_init_round92.c
 * (2026 Timur Gagiev); see the project LICENSE. */
void SYSCameraInit(void)
{
    extern void Sf3CameraClearRole(void *destination, int32_t value, int32_t size);
    extern void Sf3CameraSmallClearRole(void *destination, int32_t value, int32_t size);
    extern uint8_t Sf3CameraBuffer0;
    extern uint8_t Sf3CameraBuffer1;
    extern uint8_t Sf3CameraBuffer2;
    extern int16_t Sf3CameraGlobal0;
    extern int32_t Sf3CameraGlobal1;
    extern int32_t Sf3CameraGlobal2;
    extern int32_t Sf3CameraGlobal3;
    Sf3CameraGlobal0 = 0;
    Sf3CameraGlobal1 = 0;
    Sf3CameraGlobal2 = 0;
    Sf3CameraClearRole(&Sf3CameraBuffer0, 0, 0x230);
    Sf3CameraClearRole(&Sf3CameraBuffer1, 0, 0x1950);
    Sf3CameraSmallClearRole(&Sf3CameraBuffer2, 0, 8);
    Sf3CameraGlobal3 = 0;
}
