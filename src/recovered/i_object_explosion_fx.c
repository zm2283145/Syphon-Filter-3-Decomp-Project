#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_object_explosion_fx.c with the SF3 player camera offset (0xe0->0xf8); names from the SF2 SYPHON.MAP. */

void iObjectExplosionFX(int object, int song, int intensity)
{
    extern char *gPlayerInfo;
    extern void SysPlaySong(int, int, int, int);
    extern int gExploShakeVector[];
    extern void GameCameraShakeStart(int, int, int, int, int *, int, int);
    int camera = *(int *)(*(char **)(gPlayerInfo + 0x20) + 0xf8);
    SysPlaySong(1, song, 0, object);
    GameCameraShakeStart(camera, 0, intensity, 1, gExploShakeVector, 0, 0);
}
