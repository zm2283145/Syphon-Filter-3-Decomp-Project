/* EGSDisplaySplitScreen: names from the SF2 prototype SYPHON.MAP (0x800177B0); EGSCamera layout is a guess. */
#include <stdint.h>

typedef struct { int16_t x, y, w, h; } RECT;
typedef struct {
    uint8_t pad0[6];
    uint16_t flags;
    uint8_t mode;
    uint8_t pad1[3];
    RECT *viewport;
} EGSCamera; /* layout guess */

extern uint8_t gPlayerInfo[]; /* player info records, 1428 bytes each; +248 holds the camera handle */
extern uint8_t gSplitVertical;
extern RECT hR1;
extern RECT hR2;
extern RECT vR1;
extern RECT vR2;
extern void EGSCameraSetReferenceAnim(EGSCamera *camera, int anim);

void EGSDisplaySplitScreen(int anim1, int anim2)
{
    EGSCamera *cam1 = **(EGSCamera ***)(gPlayerInfo + 248);
    EGSCamera *cam2 = **(EGSCamera ***)(gPlayerInfo + 1428 + 248);

    cam1->flags |= 0x200;
    if (gSplitVertical) {
        cam1->viewport = &vR1;
    } else {
        cam1->viewport = &hR1;
    }
    EGSCameraSetReferenceAnim(cam1, anim1);
    cam2->flags |= 0x200;
    if (gSplitVertical) {
        cam2->viewport = &vR2;
    } else {
        cam2->viewport = &hR2;
    }
    cam2->mode = 0;
    EGSCameraSetReferenceAnim(cam2, anim2);
}

