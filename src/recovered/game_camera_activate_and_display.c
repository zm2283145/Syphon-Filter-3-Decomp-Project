#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP. */
extern void GameCameraActivate(int camera, unsigned char enable);
extern void GameCameraDisplay(int camera, unsigned char enable);

void GameCameraActivateAndDisplay(int camera, unsigned char enable)
{
    GameCameraActivate(camera, enable);
    GameCameraDisplay(camera, enable);
}