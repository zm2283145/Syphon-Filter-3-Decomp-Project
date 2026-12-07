#include "sf3/camera_move.h"

/* SF3 MAIN 0x80034FCC (1324 bytes). iGameCameraCut: SF2 prototype SYPHON.MAP name (SF2 0x800340B8).
 * Snaps every camera move channel to its target and rebuilds the target offsets, base position and look-at
 * point. Fresh C from the SF3 disassembly; callees bound by address. Whole function rebuilds byte-exact
 * against SF3 retail; copilot sweep round 16. */

extern void iGameCameraUpdateTargetOffsetAngle(uint8_t *cam);
extern void iGameCameraUpdateTargetCircleAngle(uint8_t *cam);
extern void iGameCameraUpdateTargetOffset(uint8_t *cam);
extern void iGameCameraCalculateWorldRelativeOffset(uint8_t *cam);
extern void iGameCameraUpdateTargetBasePosition(uint8_t *cam);
extern void iGameCameraUpdateTargetLookAtPoint(uint8_t *cam);

void iGameCameraCut(uint8_t *cam)
{
    typedef struct {
        SfCameraMoveChannel channel[9];
    } Info;
    SfOffset4 worldOffset, circle, offset, offsetAngle, lookAt;
    SfOffset4 mask;
    int32_t angle, distance;
    /* authored helper name: the channel target is copied through an inline getter that
     * always copies four words for vector channels, even into scalar destinations. */
    inline void iGetTarget(SfCameraMoveChannel *t, SfOffset4 *p)
    {
        if (t->word_04 == 0) {
            p->word[0] = ((SfOffset4 *)t->unknown_3c)->word[0];
        } else {
            *p = *(SfOffset4 *)t->unknown_3c;
        }
    }
    inline void iReset(uint8_t *c, int k)
    {
        SfCameraMoveChannel *t = &(*(Info **)(c + 0xA4))->channel[k];
        CameraSetMoveValue(&t->value_0c, 0, t->word_04, (SfCameraMoveScratch *)(c + 0xA8));
        t->state_1c.word[0] = 0;
        t->state_1c.word[1] = 0;
        t->state_1c.word[2] = 0;
        t->state_2c.word[0] = 0;
        t->state_2c.word[1] = 0;
        t->state_2c.word[2] = 0;
    }

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[6], (SfOffset4 *)&angle);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08.word[0] = angle;
    iReset(cam, 6);
    iGameCameraUpdateTargetOffsetAngle(cam);

    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[8], &offsetAngle);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = offsetAngle;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 8);
    iGameCameraUpdateTargetCircleAngle(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[7], &offset);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = offset;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 7);
    iGameCameraUpdateTargetOffset(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[2], &circle);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = circle;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 2);
    iGameCameraCalculateWorldRelativeOffset(cam);
    iGameCameraUpdateTargetBasePosition(cam);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[1], &worldOffset);
    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = worldOffset;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 1);
    iGameCameraUpdateTargetLookAtPoint(cam);

    mask.word[0] = 1;
    mask.word[1] = 1;
    mask.word[2] = 1;
    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[3], &lookAt);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08 = lookAt;
    ((SfCameraMoveScratch *)(cam + 0xA8))->components_1c = mask;
    iReset(cam, 3);

    iGetTarget(&(*(Info **)(cam + 0xA4))->channel[0], (SfOffset4 *)&distance);
    ((SfCameraMoveScratch *)(cam + 0xA8))->packet_08.word[0] = distance;
    iReset(cam, 0);
}
