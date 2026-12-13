#include "sf3/recovered.h"

/* iCameraSeekToTarget (0x80030B64, 1800 bytes): name from the SF3 caller iCameraUpdateMoveInfoList's linkage. Camera
 * move step: when the move is active, spring-seeks the X component only (seekToTarget), or by mode all three
 * components (seekToXYZTarget), XZ (seekToXZTarget) then Y, or X/Y/Z separately, copying value/velocity/acceleration
 * through the shared seek scratch records at 0x8012B4F0 (scalar) and 0x8012B520 (vector). Returns 0 for an unknown
 * mode. Ported from SF1 src/recovered/demo_map_matches.c sub_8001A0A4 (same body; only callee and global names
 * changed to SF3's); scratch record names are guesses. */
uint8_t iCameraSeekToTarget(void *moveArg)
{
    typedef struct SfCamVec4 { int32_t vx, vy, vz, pad; } SfCamVec4;
    typedef struct SfCamSpringScalarT {
        int32_t value, vel, accel, target, targetVel, targetAccel, maxVel, maxAccel, gain;
    } SfCamSpringScalarT;
    typedef struct SfCamSpringVectorT {
        SfCamVec4 value, vel, accel, target, targetVel, targetAccel;
        int32_t maxVel, maxAccel, gain;
    } SfCamSpringVectorT;
    typedef struct SfCamMoveInfo {
        uint8_t active;
        uint8_t pad01[3];
        int32_t type;
        int32_t mode;
        SfCamVec4 value, vel, accel;
        uint8_t pad3c[32];
        SfCamVec4 motionValue, motionVel, motionAccel;
        uint8_t pad8c[80];
        SfCamVec4 limit[3];
    } SfCamMoveInfo;
    extern SfCamSpringScalarT gCamSeekScalar_8012B4F0;
    extern SfCamSpringVectorT gCamSeekVector_8012B520;
    void seekToTarget(SfCamSpringScalarT *);
    void seekToXYZTarget(SfCamSpringVectorT *);
    void seekToXZTarget(SfCamSpringVectorT *);
    SfCamMoveInfo *move = moveArg;
    uint8_t ret = 1;

    if (move->active == 1) {
        if (move->type == 0) {
            gCamSeekScalar_8012B4F0.value = move->value.vx;
            gCamSeekScalar_8012B4F0.vel = move->vel.vx;
            gCamSeekScalar_8012B4F0.accel = move->accel.vx;
            gCamSeekScalar_8012B4F0.target = move->motionValue.vx;
            gCamSeekScalar_8012B4F0.targetVel = move->motionVel.vx;
            gCamSeekScalar_8012B4F0.targetAccel = move->motionAccel.vx;
            gCamSeekScalar_8012B4F0.maxVel = move->limit[0].vx;
            gCamSeekScalar_8012B4F0.maxAccel = move->limit[1].vx;
            gCamSeekScalar_8012B4F0.gain = move->limit[2].vx;
            seekToTarget(&gCamSeekScalar_8012B4F0);
            move->value.vx = gCamSeekScalar_8012B4F0.value;
            move->vel.vx = gCamSeekScalar_8012B4F0.vel;
            move->accel.vx = gCamSeekScalar_8012B4F0.accel;
        } else {
            switch (move->mode) {
            case 0:
                gCamSeekVector_8012B520.value = move->value;
                gCamSeekVector_8012B520.vel = move->vel;
                gCamSeekVector_8012B520.accel = move->accel;
                gCamSeekVector_8012B520.target = move->motionValue;
                gCamSeekVector_8012B520.targetVel = move->motionVel;
                gCamSeekVector_8012B520.targetAccel = move->motionAccel;
                gCamSeekVector_8012B520.maxVel = move->limit[0].vx;
                gCamSeekVector_8012B520.maxAccel = move->limit[1].vx;
                gCamSeekVector_8012B520.gain = move->limit[2].vx;
                seekToXYZTarget(&gCamSeekVector_8012B520);
                move->value = gCamSeekVector_8012B520.value;
                move->vel = gCamSeekVector_8012B520.vel;
                move->accel = gCamSeekVector_8012B520.accel;
                break;
            case 1:
                gCamSeekVector_8012B520.value = move->value;
                gCamSeekVector_8012B520.vel = move->vel;
                gCamSeekVector_8012B520.accel = move->accel;
                gCamSeekVector_8012B520.target = move->motionValue;
                gCamSeekVector_8012B520.targetVel = move->motionVel;
                gCamSeekVector_8012B520.targetAccel = move->motionAccel;
                gCamSeekVector_8012B520.maxVel = move->limit[0].vx;
                gCamSeekVector_8012B520.maxAccel = move->limit[1].vx;
                gCamSeekVector_8012B520.gain = move->limit[2].vx;
                seekToXZTarget(&gCamSeekVector_8012B520);
                move->value = gCamSeekVector_8012B520.value;
                move->vel = gCamSeekVector_8012B520.vel;
                move->accel = gCamSeekVector_8012B520.accel;
                gCamSeekScalar_8012B4F0.value = move->value.vy;
                gCamSeekScalar_8012B4F0.vel = move->vel.vy;
                gCamSeekScalar_8012B4F0.accel = move->accel.vy;
                gCamSeekScalar_8012B4F0.target = move->motionValue.vy;
                gCamSeekScalar_8012B4F0.targetVel = move->motionVel.vy;
                gCamSeekScalar_8012B4F0.targetAccel = move->motionAccel.vy;
                gCamSeekScalar_8012B4F0.maxVel = move->limit[0].vy;
                gCamSeekScalar_8012B4F0.maxAccel = move->limit[1].vy;
                gCamSeekScalar_8012B4F0.gain = move->limit[2].vy;
                seekToTarget(&gCamSeekScalar_8012B4F0);
                move->value.vy = gCamSeekScalar_8012B4F0.value;
                move->vel.vy = gCamSeekScalar_8012B4F0.vel;
                move->accel.vy = gCamSeekScalar_8012B4F0.accel;
                break;
            case 2:
                gCamSeekScalar_8012B4F0.value = move->value.vx;
                gCamSeekScalar_8012B4F0.vel = move->vel.vx;
                gCamSeekScalar_8012B4F0.accel = move->accel.vx;
                gCamSeekScalar_8012B4F0.target = move->motionValue.vx;
                gCamSeekScalar_8012B4F0.targetVel = move->motionVel.vx;
                gCamSeekScalar_8012B4F0.targetAccel = move->motionAccel.vx;
                gCamSeekScalar_8012B4F0.maxVel = move->limit[0].vx;
                gCamSeekScalar_8012B4F0.maxAccel = move->limit[1].vx;
                gCamSeekScalar_8012B4F0.gain = move->limit[2].vx;
                seekToTarget(&gCamSeekScalar_8012B4F0);
                move->value.vx = gCamSeekScalar_8012B4F0.value;
                move->vel.vx = gCamSeekScalar_8012B4F0.vel;
                move->accel.vx = gCamSeekScalar_8012B4F0.accel;
                gCamSeekScalar_8012B4F0.value = move->value.vy;
                gCamSeekScalar_8012B4F0.vel = move->vel.vy;
                gCamSeekScalar_8012B4F0.accel = move->accel.vy;
                gCamSeekScalar_8012B4F0.target = move->motionValue.vy;
                gCamSeekScalar_8012B4F0.targetVel = move->motionVel.vy;
                gCamSeekScalar_8012B4F0.targetAccel = move->motionAccel.vy;
                gCamSeekScalar_8012B4F0.maxVel = move->limit[0].vy;
                gCamSeekScalar_8012B4F0.maxAccel = move->limit[1].vy;
                gCamSeekScalar_8012B4F0.gain = move->limit[2].vy;
                seekToTarget(&gCamSeekScalar_8012B4F0);
                move->value.vy = gCamSeekScalar_8012B4F0.value;
                move->vel.vy = gCamSeekScalar_8012B4F0.vel;
                move->accel.vy = gCamSeekScalar_8012B4F0.accel;
                gCamSeekScalar_8012B4F0.value = move->value.vz;
                gCamSeekScalar_8012B4F0.vel = move->vel.vz;
                gCamSeekScalar_8012B4F0.accel = move->accel.vz;
                gCamSeekScalar_8012B4F0.target = move->motionValue.vz;
                gCamSeekScalar_8012B4F0.targetVel = move->motionVel.vz;
                gCamSeekScalar_8012B4F0.targetAccel = move->motionAccel.vz;
                gCamSeekScalar_8012B4F0.maxVel = move->limit[0].vz;
                gCamSeekScalar_8012B4F0.maxAccel = move->limit[1].vz;
                gCamSeekScalar_8012B4F0.gain = move->limit[2].vz;
                seekToTarget(&gCamSeekScalar_8012B4F0);
                move->value.vz = gCamSeekScalar_8012B4F0.value;
                move->vel.vz = gCamSeekScalar_8012B4F0.vel;
                move->accel.vz = gCamSeekScalar_8012B4F0.accel;
                break;
            default:
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
