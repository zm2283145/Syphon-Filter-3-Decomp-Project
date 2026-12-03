#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_game_camera_create_scrim_anim.c; names from the SF2 SYPHON.MAP. */

int GameCameraCreateScrimAnim(int *camera, short *object)
{
    extern void EGSFrameCreate(int *, short *);
    extern void EGSAnimSimpleCreate(short *, int, int, int *);
    extern void FixupEMDGameObject(short *, int);
    extern void EGSDisplayAddAnim(uint8_t *, int);
    int frame;
    int anim;
    EGSFrameCreate(&frame, object);
    EGSAnimSimpleCreate(object, frame, 0x1300000, &anim);
    FixupEMDGameObject(object, anim);
    object[1] = 240;
    *(int *)(anim + 0x18) = camera[0];
    EGSDisplayAddAnim(gCameraArray, anim);
    return anim;
}
