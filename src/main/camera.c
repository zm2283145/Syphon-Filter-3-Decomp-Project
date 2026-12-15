/* SF3 unit: camera_activate | CameraActivate */
#include <stdint.h>
#include <stddef.h>

/* Adapted from SF1 camera_calls.c: SF3 compacts gCameraList when a camera
 * is deactivated. Names from the SF2 prototype SYPHON.MAP. */
extern uint32_t gCameraList[2];

int CameraActivate(char *camera, unsigned char enabled)
{
    unsigned char result = 1;
    int slot, next;
    if (enabled == 1)
        CameraActivate(camera, 0);
    if (camera == NULL)
        result = 0;
    else {
        for (slot = 0; slot < 2; ++slot) {
            if (enabled == 1) {
                if (gCameraList[slot] == 0) {
                    gCameraList[slot] = (uint32_t)camera;
                    break;
                }
            } else if (gCameraList[slot] == (uint32_t)camera) {
                gCameraList[slot] = 0;
                for (next = slot + 1; next < 2; next++)
                    gCameraList[next - 1] = gCameraList[next];
                gCameraList[1] = 0;
                break;
            }
        }
        if (slot >= 2)
            result = 0;
    }
    return result;
}
/* SF3 unit: camera_display | CameraDisplay */
#include "sf3/recovered.h"

int32_t CameraDisplay(const SfCameraDisplayView *camera, uint32_t enabled)
{
    int32_t result = 1;
    SfCameraDisplayPacketView *display;
    if (camera == 0 ||
        (display = (SfCameraDisplayPacketView *)(uintptr_t)camera->display) == 0)
        result = 0;
    else {
        uint16_t flags;
        if ((uint8_t)enabled == 1)
            flags = (uint16_t)(display->flags | 1u);
        else
            flags = (uint16_t)(display->flags & 0xfffeu);
        display->flags = flags;
    }
    return result;
}

/* SF3 unit: camera_set_mode | CameraSetMode */
#include "sf3/recovered.h"

/* CameraSetMode: SYPHON.MAP name. The nested inline helpers iCameraGetModeMoveValue, iCameraGetTargetValue and
 * iCameraGetEntTarget are AUTHORED names (inlined in retail, no MAP symbol). The two-level inline for the target lookup
 * reproduces retail's separate return copy (move v0,t0 / move v1,v0). Jump tables: .rdata 0x8010937C, 112 bytes. */
unsigned char CameraSetMode(uint8_t *cam, uint8_t *mode, uint8_t *info)
{
typedef struct { int32_t w[4]; } CamVec4;
typedef struct {
    int32_t value;
    int32_t *valuePtr;
    CamVec4 vec;
    int32_t *vecPtr;
} CamMoveInfo;
typedef struct {
    uint8_t kind;
    uint8_t pad[3];
    int32_t type;
    int32_t data;
    int32_t moveIndex;
    uint32_t moveType;
    int32_t target;
    int32_t targetType;
} CamModeEntry;

    extern unsigned char CameraGetMoveValue(void *source, void *aux, uint32_t type, CamMoveInfo *move);
    inline unsigned char iCameraGetModeMoveValue(uint8_t *list, int32_t index, uint32_t type, CamMoveInfo *move)
    {
        uint8_t *m = list + index * 324;
        unsigned char ok;
        switch (type) {
        case 0: ok = CameraGetMoveValue(m + 12, 0, *(uint32_t *)(m + 4), move); break;
        case 1: ok = CameraGetMoveValue(m + 60, 0, *(uint32_t *)(m + 4), move); break;
        case 2: ok = CameraGetMoveValue(m + 156, m + 188, *(uint32_t *)(m + 4), move); break;
        case 3: ok = CameraGetMoveValue(m + 172, m + 204, *(uint32_t *)(m + 4), move); break;
        case 4: ok = CameraGetMoveValue(m + 220, m + 268, *(uint32_t *)(m + 4), move); break;
        case 5: ok = CameraGetMoveValue(m + 236, m + 284, *(uint32_t *)(m + 4), move); break;
        case 6: ok = CameraGetMoveValue(m + 252, m + 300, *(uint32_t *)(m + 4), move); break;
        case 7: ok = CameraGetMoveValue(m + 140, 0, *(uint32_t *)(m + 4), move); break;
        default: ok = 0; break;
        }
        return ok;
    }
    inline int32_t iCameraGetTargetValue(uint8_t *cam, int32_t target, int32_t type)
    {
    int32_t ok = 1;
    int32_t *src;
    CamMoveInfo *move;
    if (target == -2) {
        src = (int32_t *)(cam + 12);
        move = (CamMoveInfo *)(cam + 168);
        switch (type) {
        case 0:
            move->value = src[0];
            move->valuePtr = src;
            break;
        case 1:
            move->vec = *(CamVec4 *)(src + 1);
            move->vecPtr = src + 1;
            break;
        case 2:
            move->vec = *(CamVec4 *)(src + 5);
            move->vecPtr = src + 5;
            break;
        case 3:
            move->vec = *(CamVec4 *)(src + 9);
            move->vecPtr = src + 9;
            break;
        case 7:
            move->vec = *(CamVec4 *)(src + 25);
            move->vecPtr = src + 25;
            break;
        case 9:
            move->value = src[33];
            move->valuePtr = src + 33;
            break;
        default:
            switch (type) {
            case 4:
                move->vec = *(CamVec4 *)(src + 13);
                move->vecPtr = src + 13;
                break;
            case 5:
                move->vec = *(CamVec4 *)(src + 17);
                move->vecPtr = src + 17;
                break;
            case 6:
                move->vec = *(CamVec4 *)(src + 21);
                move->vecPtr = src + 21;
                break;
            default:
                ok = 0;
                break;
            }
            break;
        }
        return ok;
    } else {
        src = (int32_t *)(target * 140 + *(int32_t *)(cam + 156));
        move = (CamMoveInfo *)(cam + 168);
        switch (type) {
        case 0:
            move->value = src[0];
            move->valuePtr = src;
            break;
        case 1:
            move->vec = *(CamVec4 *)(src + 1);
            move->vecPtr = src + 1;
            break;
        case 2:
            move->vec = *(CamVec4 *)(src + 5);
            move->vecPtr = src + 5;
            break;
        case 3:
            move->vec = *(CamVec4 *)(src + 9);
            move->vecPtr = src + 9;
            break;
        case 7:
            move->vec = *(CamVec4 *)(src + 25);
            move->vecPtr = src + 25;
            break;
        case 9:
            move->value = src[33];
            move->valuePtr = src + 33;
            break;
        default:
            if (type == 8) {
                move->vec = *(CamVec4 *)(src + 29);
                move->vecPtr = src + 29;
            } else {
                ok = 0;
            }
            break;
        }
        return ok;
    }
    return ok;
    }


    inline int32_t iCameraGetEntTarget(uint8_t *cam, CamModeEntry *ent)
    {
        if (ent->target != -1 && ent->targetType != -1)
            return iCameraGetTargetValue(cam, ent->target, ent->targetType);
        return 0;
    }

    uint8_t *oldMode;
    unsigned char ok = 1;
    int32_t i;
    uint8_t *dst;
    uint8_t *src;
    CamModeEntry *ent;

    if (info == 0)
        ok = *(uint8_t **)(cam + 216) != 0;
    else
        *(uint8_t **)(cam + 216) = info;

    if (ok == 1) {
        oldMode = *(uint8_t **)(cam + 8);
        *(uint8_t **)(cam + 8) = mode;
        for (i = 0; i < *(int32_t *)(cam + 160); i++) {
            dst = *(uint8_t **)(cam + 164) + i * 324;
            src = *(uint8_t **)(*(uint8_t **)(cam + 216) + 4) + i * 48;
            ent = (CamModeEntry *)*(uint8_t **)(*(uint8_t **)(cam + 8) + 12) + i;

            if (dst != 0 && src != 0 && ent != 0) {
                dst[0] = ent->kind;
                *(int32_t *)(dst + 4) = ent->type;
                *(int32_t *)(dst + 8) = ent->data;
                if (*(int32_t *)(dst + 4) == 0) {
                    *(int32_t *)(dst + 156) = *(int32_t *)(dst + 188) = 0x80000001;
                    *(int32_t *)(dst + 172) = *(int32_t *)(dst + 204) = 0x7FFFFFFF;
                } else {
                    *(int32_t *)(dst + 156) = *(int32_t *)(dst + 188) = 0x80000001;
                    *(int32_t *)(dst + 160) = *(int32_t *)(dst + 192) = 0x80000001;
                    *(int32_t *)(dst + 164) = *(int32_t *)(dst + 196) = 0x80000001;
                    *(int32_t *)(dst + 172) = *(int32_t *)(dst + 204) = 0x7FFFFFFF;
                    *(int32_t *)(dst + 176) = *(int32_t *)(dst + 208) = 0x7FFFFFFF;
                    *(int32_t *)(dst + 180) = *(int32_t *)(dst + 212) = 0x7FFFFFFF;
                }
                EGSMiscMemcpy(dst + 220, src, 12);
                EGSMiscMemcpy(dst + 268, src, 12);
                if (*(int32_t *)(dst + 4) == 0) {
                    *(int32_t *)(dst + 140) = 0;
                } else {
                    *(int32_t *)(dst + 140) = 0;
                    *(int32_t *)(dst + 144) = 0;
                    *(int32_t *)(dst + 148) = 0;
                }
            } else {
                ok = 0;
            }
        }
    }
    if (ok == 1) {
        for (i = 0; i < *(int32_t *)(cam + 160); i++) {
            unsigned char moveOk;
            uint32_t targetOk;
            int32_t *moveSrc;
            int32_t *targetVec;
            int32_t *targetVal;
            ent = (CamModeEntry *)*(uint8_t **)(*(uint8_t **)(cam + 8) + 12) + i;
            dst = *(uint8_t **)(cam + 164) + i * 324;

            if (ent->moveType < 2) {
                moveOk = iCameraGetModeMoveValue(*(uint8_t **)(cam + 164), ent->moveIndex, ent->moveType, (CamMoveInfo *)(cam + 168));
            } else {
                moveOk = 0;
            }
            moveSrc = *(int32_t **)(cam + 192);
            targetOk = iCameraGetEntTarget(cam, ent);
            targetVec = *(int32_t **)(cam + 192);
            targetVal = *(int32_t **)(cam + 172);

            if (moveOk == 1)
                *(int32_t **)(dst + 316) = moveSrc;
            else if (targetOk == 1 && ent->targetType != 0)
                *(int32_t **)(dst + 316) = targetVec;
            else
                *(int32_t *)(dst + 316) = 0;
            if (targetOk == 1 && ent->targetType == 0)
                *(int32_t **)(dst + 320) = targetVal;
            else
                *(int32_t *)(dst + 320) = 0;
        }
    }

    if (ok == 1 && *(uint8_t **)(cam + 8) != oldMode)
        ok = (**(unsigned char (**)(uint8_t *))*(uint8_t **)(cam + 8))(cam);
    return ok;
}
/* SF3 unit: camera_reset_frame_info | CameraResetFrameInfo */
/* CameraResetFrameInfo: name from the SF2 prototype SYPHON.MAP. Resets frame-info record 'index' (140-byte records
 * at camera +156): stores 'value' at +0, optionally the position block (+116), recomputes it with
 * iCameraUpdateFrameInfo and clears the four motion vectors (+20, +36, +68, +84). Field names are guesses. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } SfVector;
extern void iCameraUpdateFrameInfo(uint8_t *info);

void CameraResetFrameInfo(uint8_t *camera, int index, int32_t value, SfVector *pos)
{
    uint8_t *info = *(uint8_t **)(camera + 156) + index * 140;

    *(int32_t *)info = value;
    if (pos != 0) {
        *(SfVector *)(info + 116) = *pos;
    }
    iCameraUpdateFrameInfo(info);
    *(int32_t *)(info + 20) = 0;
    *(int32_t *)(info + 24) = 0;
    *(int32_t *)(info + 28) = 0;
    *(int32_t *)(info + 36) = 0;
    *(int32_t *)(info + 40) = 0;
    *(int32_t *)(info + 44) = 0;
    *(int32_t *)(info + 68) = 0;
    *(int32_t *)(info + 72) = 0;
    *(int32_t *)(info + 76) = 0;
    *(int32_t *)(info + 84) = 0;
    *(int32_t *)(info + 88) = 0;
    *(int32_t *)(info + 92) = 0;
}
/* SF3 unit: camera_move_target | CameraGetMoveValue CameraSetMoveValue CameraSetTarget CameraShiftTarget */
#include "sf3/camera_move.h"

int32_t CameraGetMoveValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    (void)auxiliary;
    if (word == 0)
        scratch->packet_08.word[0] = value->word[0];
    else if (word < 3) {
        scratch->packet_08 = *value;
    } else
        result = 0;
    if (result == 1)
        scratch->source_18 = (SfAddress)(uintptr_t)value;
    return result;
}

int32_t CameraSetMoveValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    if (word == 0) {
        value->word[0] = scratch->packet_08.word[0];
        if (scratch->enabled_2c == 1 && auxiliary != NULL)
            auxiliary->word[0] = scratch->packet_08.word[0];
    } else if (word < 3) {
        if (scratch->components_1c.word[0] == 1)
            value->word[0] = scratch->packet_08.word[0];
        if (scratch->components_1c.word[1] == 1)
            value->word[1] = scratch->packet_08.word[1];
        if (scratch->components_1c.word[2] == 1)
            value->word[2] = scratch->packet_08.word[2];
        if (scratch->enabled_2c == 1 && auxiliary != NULL) {
            if (scratch->components_1c.word[0] == 1)
                auxiliary->word[0] = scratch->packet_08.word[0];
            if (scratch->components_1c.word[1] == 1)
                auxiliary->word[1] = scratch->packet_08.word[1];
            if (scratch->components_1c.word[2] == 1)
                auxiliary->word[2] = scratch->packet_08.word[2];
        }
    } else
        result = 0;
    return result;
}

int32_t CameraSetTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        iCameraSetTargetScalar(channel, scratch);
        break;
    case 1:
        iCameraSetTargetVector(channel, scratch);
        break;
    case 2:
        iCameraSetTargetAngle(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

int32_t CameraShiftTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        iCameraShiftTargetScalar(channel, scratch);
        break;
    case 1:
        iCameraShiftTargetVector(channel, scratch);
        break;
    case 2:
        iCameraShiftTargetAngle(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}


/* SF3 unit: camera_set_target_components | iCameraSetTargetAngle iCameraSetTargetScalar iCameraSetTargetVector */
#include "sf3/camera_move.h"

int32_t iCameraSetTargetScalar(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    int32_t input;
    int32_t value;
    int32_t result = 1;
    input = (int32_t)scratch->packet_08.word[0];
    if (input < (int32_t)channel->value_9c.word[0])
        value = (int32_t)channel->value_9c.word[0];
    else {
        if ((int32_t)channel->value_ac.word[0] >= input)
            value = input;
        else
            value = (int32_t)channel->value_ac.word[0];
    }
    ((SfOffset4 *)channel->unknown_3c)->word[0] = (uint32_t)value;
    channel->value_8c.word[0] = 1;
    if (scratch->enabled_2c == 1)
        result = cameraCopyTargetToDefaultValue(channel, NULL);
    return (uint8_t)result;
}

int32_t iCameraSetTargetVector(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint32_t matrix[8];
    int32_t input, value;
    uint8_t result = 1;
    if (((SfAddress *)channel->unknown_13c)[1] != 0) {
        EGSFrameGetMatrix((const SfFrame *)(uintptr_t)*(SfAddress *)(uintptr_t)((SfAddress *)channel->unknown_13c)[1], 0, (SfMatrixView32 *)matrix);
        EGSGeometry_ReverseTransformVector(&scratch->packet_08, matrix, &scratch->packet_08);
    }
    if (scratch->components_1c.word[0] == 1) {
        input = (int32_t)scratch->packet_08.word[0];
        if (input < (int32_t)channel->value_9c.word[0])
            value = (int32_t)channel->value_9c.word[0];
        else {
            if ((int32_t)channel->value_ac.word[0] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[0];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[0] = (uint32_t)value;
        channel->value_8c.word[0] = 1;
    }
    if (scratch->components_1c.word[1] == 1) {
        input = (int32_t)scratch->packet_08.word[1];
        if (input < (int32_t)channel->value_9c.word[1])
            value = (int32_t)channel->value_9c.word[1];
        else {
            if ((int32_t)channel->value_ac.word[1] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[1];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[1] = (uint32_t)value;
        channel->value_8c.word[1] = 1;
    }
    if (scratch->components_1c.word[2] == 1) {
        input = (int32_t)scratch->packet_08.word[2];
        if (input < (int32_t)channel->value_9c.word[2])
            value = (int32_t)channel->value_9c.word[2];
        else {
            if ((int32_t)channel->value_ac.word[2] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[2];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[2] = (uint32_t)value;
        channel->value_8c.word[2] = 1;
    }
    if (((SfAddress *)channel->unknown_13c)[0] != 0) {
        scratch->packet_08.word[0] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[0];
        scratch->packet_08.word[1] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[1];
        scratch->packet_08.word[2] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[2];
    }
    if (scratch->enabled_2c == 1)
        result = (uint8_t)cameraCopyTargetToDefaultValue(channel, &scratch->components_1c);
    return result;
}

int32_t iCameraSetTargetAngle(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    int32_t input, value;
    uint32_t *position;
    uint8_t result = 1;
    if (scratch->components_1c.word[0] == 1) {
        input = (int32_t)scratch->packet_08.word[0];
        if (input < (int32_t)channel->value_9c.word[0])
            value = (int32_t)channel->value_9c.word[0];
        else {
            if ((int32_t)channel->value_ac.word[0] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[0];
        }
        scratch->packet_08.word[0] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[0]) {
            limitAngleToPlusOrMinus180(value, &((SfOffset4 *)channel->unknown_3c)->word[0]);
            position = &channel->value_0c.word[0];
            limitAngleToPlusOrMinus180((int32_t)*position, position);
            getClosestEquivalentAngle((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[0], (int32_t *)position);
        }
        channel->value_8c.word[0] = 1;
    }
    if (scratch->components_1c.word[1] == 1) {
        input = (int32_t)scratch->packet_08.word[1];
        if (input < (int32_t)channel->value_9c.word[1])
            value = (int32_t)channel->value_9c.word[1];
        else {
            if ((int32_t)channel->value_ac.word[1] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[1];
        }
        scratch->packet_08.word[1] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[1]) {
            limitAngleToPlusOrMinus180(value, &((SfOffset4 *)channel->unknown_3c)->word[1]);
            position = &channel->value_0c.word[1];
            limitAngleToPlusOrMinus180((int32_t)*position, position);
            getClosestEquivalentAngle((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[1], (int32_t *)position);
        }
        channel->value_8c.word[1] = 1;
    }
    if (scratch->components_1c.word[2] == 1) {
        input = (int32_t)scratch->packet_08.word[2];
        if (input < (int32_t)channel->value_9c.word[2])
            value = (int32_t)channel->value_9c.word[2];
        else {
            if ((int32_t)channel->value_ac.word[2] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[2];
        }
        scratch->packet_08.word[2] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[2]) {
            limitAngleToPlusOrMinus180(value, &((SfOffset4 *)channel->unknown_3c)->word[2]);
            position = &channel->value_0c.word[2];
            limitAngleToPlusOrMinus180((int32_t)*position, position);
            getClosestEquivalentAngle((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[2], (int32_t *)position);
        }
        channel->value_8c.word[2] = 1;
    }
    if (scratch->enabled_2c == 1)
        result = (uint8_t)cameraCopyTargetToDefaultValue(channel, &scratch->components_1c);
    return result;
}


/* SF3 unit: camera_shift_target_components | iCameraShiftTargetAngle iCameraShiftTargetScalar iCameraShiftTargetVector limitAngleToPlusOrMinus180 */
#include "sf3/camera_move.h"

int abs(int value);

int32_t iCameraShiftTargetScalar(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    return (uint8_t)iCameraSetTargetScalar(channel, scratch);
}

int32_t iCameraShiftTargetVector(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
    return (uint8_t)iCameraSetTargetVector(channel, scratch);
}

int32_t iCameraShiftTargetAngle(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
    return (uint8_t)iCameraSetTargetAngle(channel, scratch);
}

void limitAngleToPlusOrMinus180(int32_t value, uint32_t *output)
{
    if (abs(value) > 4096)
        EGSMath_ValueModulus(value, 4096, &value);
    if (value > 2048)
        value = (int32_t)((uint32_t)value - 4096u);
    else if (value < -2048)
        value = (int32_t)((uint32_t)value + 4096u);
    *output = (uint32_t)value;
}

/* SF3 unit: closest_equivalent_angle | getClosestEquivalentAngle */
#include "sf3/recovered.h"

void getClosestEquivalentAngle(int32_t angle, int32_t reference, int32_t *output)
{
    int32_t difference = (int32_t)((uint32_t)angle - (uint32_t)reference);

    if (difference > 0x800) {
        *output = (int32_t)((uint32_t)angle - 0x1000U);
    } else if (difference < -0x800) {
        *output = (int32_t)((uint32_t)angle + 0x1000U);
    } else {
        *output = angle;
    }
}

/* SF3 unit: camera_copy_target_default | cameraCopyTargetToDefaultValue */
#include "sf3/camera_move.h"

int32_t cameraCopyTargetToDefaultValue(SfCameraMoveChannel *channel, SfOffset4 *components)
{
    uint8_t result = 1;
    SfOffset4 *orientation = (SfOffset4 *)channel->unknown_3c;
    SfOffset4 *state = (SfOffset4 *)(channel->unknown_3c + 0x10);
    if (channel->word_04 == 0)
        state->word[0] = orientation->word[0];
    else if (components != NULL) {
        if (components->word[0] == 1)
            state->word[0] = orientation->word[0];
        if (components->word[1] == 1)
            state->word[1] = orientation->word[1];
        if (components->word[2] == 1)
            state->word[2] = orientation->word[2];
    } else
        result = 0;
    return result;
}

/* SF3 unit: camera_update_passes | cameraUpdate */
#include <stdint.h>
#include <stddef.h>
#include "sf3/scratchpad.h"

/* cameraUpdate (0x80030414; lower-case c, distinct from CameraUpdate at
 * 0x800319F0 - both names are in the SF2 prototype SYPHON.MAP).
 * Runs each camera pass on the scratchpad stack (0x1F8003DC), saving the
 * caller's SP at 0x1F8003FC, as retail does (sf3/scratchpad.h): the stack
 * switch and the call form one asm block. The camera's mode table pointer
 * at +8 holds two callbacks (authored view). */

typedef struct SfCameraModeOps {
    void *unknown_00;
    void (*update_targets)(char *camera);
    void (*update_moves)(char *camera);
} SfCameraModeOps;

extern void iCameraUpdateFrameInfoList(char *camera);
extern void iCameraUpdateMoveInfoList(char *camera);
extern void cameraUpdateModeIndependentMoveInfo(char *camera);

void cameraUpdate(char *camera)
{
    SF_SCRATCHPAD_CALL1(iCameraUpdateFrameInfoList, camera);
    (*(SfCameraModeOps **)(camera + 8))->update_targets(camera);
    SF_SCRATCHPAD_CALL1(iCameraUpdateMoveInfoList, camera);
    (*(SfCameraModeOps **)(camera + 8))->update_moves(camera);
    SF_SCRATCHPAD_CALL1(cameraUpdateModeIndependentMoveInfo, camera);
    SF_LOAD_DELAY_NOP(); /* the epilogue's RA reload follows the SP restore */
}
/* SF3 unit: camera_update_basic_move_info | updateBasicMoveInfo */
#include "sf3/camera_move.h"

void updateBasicMoveInfo(SfPositionState *state, const SfOffset4 *input, uint8_t vector)
{
    SfOffset4 previous_value, previous_velocity;
    if (!vector) {
        previous_value.word[0] = state->value_00.word[0];
        previous_velocity.word[0] = state->velocity_10.word[0];
        state->value_00.word[0] = input->word[0];
        state->velocity_10.word[0] = (state->value_00.word[0] - previous_value.word[0]) << 12;
        state->acceleration_20.word[0] = state->velocity_10.word[0] - previous_velocity.word[0];
    } else {
        previous_value = state->value_00;
        previous_velocity = state->velocity_10;
        state->value_00 = *input;
        state->velocity_10.word[0] = state->value_00.word[0] - previous_value.word[0];
        state->velocity_10.word[1] = state->value_00.word[1] - previous_value.word[1];
        state->velocity_10.word[2] = state->value_00.word[2] - previous_value.word[2];
        EGSMath_VectorINTtoFIX(state->velocity_10.word, state->velocity_10.word);
        state->acceleration_20.word[0] = state->velocity_10.word[0] - previous_velocity.word[0];
        state->acceleration_20.word[1] = state->velocity_10.word[1] - previous_velocity.word[1];
        state->acceleration_20.word[2] = state->velocity_10.word[2] - previous_velocity.word[2];
    }
}

/* SF3 unit: camera_transform_point_upright | iCameraTransformPointByUprightFrame */
#include "sf3/recovered.h"

typedef struct SfTransformVector4 { int32_t x, y, z, pad; } SfTransformVector4;
typedef struct SfTransformMatrix { int16_t m[3][3]; int16_t pad; uint32_t t[3]; } SfTransformMatrix;

/* Read-only {0, 4096, 0, 0} up vector (descriptive guess name). */
extern const SfTransformVector4 sf3_camera_up_source;

uint32_t iCameraTransformPointByUprightFrame(const SfOffset4 *point, uintptr_t frame_address, SfOffset4 *output)
{
    const SfTransformMatrix *frame=(const SfTransformMatrix *)frame_address;
    SfTransformVector4 right;
    SfTransformVector4 up;
    SfTransformVector4 forward;
    SfTransformVector4 translation;
    SfTransformMatrix matrix;
    SfTransformMatrix reflected;
    int32_t forward_x, forward_y, forward_z, up_x, up_y, up_z;
    up = sf3_camera_up_source;
    reflected.m[0][0] = frame->m[0][0];
    reflected.m[0][1] = -frame->m[0][1];
    reflected.m[0][2] = frame->m[0][2];
    reflected.m[1][0] = -frame->m[1][0];
    reflected.m[1][1] = frame->m[1][1];
    reflected.m[1][2] = -frame->m[1][2];
    reflected.m[2][0] = frame->m[2][0];
    reflected.m[2][1] = -frame->m[2][1];
    reflected.m[2][2] = frame->m[2][2];
    forward.x = reflected.m[0][2];
    forward.y = reflected.m[1][2];
    forward.z = reflected.m[2][2];
    if (forward.y) {
        forward.y = 0;
        GTEMath_VectorNormal((const uint32_t *)&forward, (uint32_t *)&forward);
    }
    forward_z = forward.z;
    forward_x = forward.x;
    up_x = up.x;
    up_y = up.y;
    up_z = up.z;
    forward_y = forward.y;
    right.x = forward_z;
    right.y = 0;
    right.z = 0u - (uint32_t)forward_x;
    matrix.m[0][0] = (int16_t)(forward_z);
    matrix.m[1][0] = (int16_t)(0);
    matrix.m[2][0] = (int16_t)(0u - (uint32_t)forward_x);
    matrix.m[0][1] = (int16_t)(up_x);
    matrix.m[1][1] = (int16_t)(up_y);
    matrix.m[2][1] = (int16_t)(up_z);
    matrix.m[0][2] = (int16_t)(forward_x);
    matrix.m[1][2] = (int16_t)(forward_y);
    matrix.m[2][2] = (int16_t)(forward_z);
    translation.x = frame->t[0];
    translation.y = frame->t[1];
    translation.z = frame->t[2];
    translation.y = 0u - (uint32_t)translation.y;
    matrix.t[0] = translation.x;
    matrix.t[1] = translation.y;
    matrix.t[2] = translation.z;
    (void)right;
    ApplyMatrixLV((const uint8_t *)&matrix, point->word, output->word);
    output->word[0] += matrix.t[0];
    output->word[1] += matrix.t[1];
    return output->word[2] += matrix.t[2];
}

/* SF3 unit: i_camera_update_frame_info | iCameraUpdateFrameInfo */
#include <stdint.h>
#include <stddef.h>

/* Ported from SF2 src/recovered/sf2_i_camera_update_frame_info.c; names
 * from the SF2 SYPHON.MAP. */
void iCameraUpdateFrameInfo(int *camera)
{
    extern void iCameraTransformPointByUprightFrame(int *, int, int *);
    extern void updateBasicMoveInfo(int *, int *, int);
    extern int EGSFrameGetOrientation(void *, void *, int *);
    int point[4];
    if (camera[0]) {
        iCameraTransformPointByUprightFrame(camera + 29, camera[0], point);
        updateBasicMoveInfo(camera + 1, point, 1);
        EGSFrameGetOrientation((void *)camera[0], 0, camera + 25);
    }
}
/* SF3 unit: i_camera_update_frame_info_list | iCameraUpdateFrameInfoList */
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

/* SF3 unit: camera_update_mode_independent_move_info | cameraUpdateModeIndependentMoveInfo */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_camera_update_mode_independent_move_info.c; names from the SF2 SYPHON.MAP. */

void cameraUpdateModeIndependentMoveInfo(uint8_t *camera)
{
    struct vec4 { int x, y, z, w; };
    extern void updateBasicMoveInfo(uint8_t *, struct vec4 *, int);
    extern int EGSGeometry_RotationMatrixToAngleYXZ(short *, struct vec4 *);
    struct vec4 v;
    struct vec4 angles;
    struct { short m[9]; int t[3]; } mat;
    int *f = *(int **)(camera + 12);
    unsigned short *s;
    struct vec4 *p;
    v.x = f[5];
    v.y = f[6];
    v.z = f[7];
    v.y = -v.y;
    updateBasicMoveInfo(camera + 16, &v, 1);
    EGSFrameGetLocalZ(*(uint8_t **)(camera + 12), 0, camera + 112);
    s = *(unsigned short **)(camera + 12);
    mat.m[0] = s[0];
    mat.m[1] = -s[1];
    mat.m[2] = s[2];
    mat.m[3] = -s[3];
    mat.m[4] = s[4];
    mat.m[5] = -s[5];
    mat.m[6] = s[6];
    mat.m[7] = -s[7];
    mat.m[8] = s[8];
    p = &angles;
    EGSGeometry_RotationMatrixToAngleYXZ(mat.m, p);
    updateBasicMoveInfo(camera + 64, p, 1);
}

/* SF3 unit: camera_update_move_info_list | iCameraUpdateMoveInfoList */
/* iCameraUpdateMoveInfoList: name from the SF2 prototype SYPHON.MAP. Steps every active (+0 == 1) 324-byte camera
 * move-info record: updateBasicMoveInfo on its position/target, iCameraSeekToTarget, then per axis either snaps the
 * current value to the target or clears the axis' hold flag (only the first axis for records that are not moving),
 * and copies the "next" orientation/state blocks over the current ones. Always returns 1. Field names are guesses. */
#include <stdint.h>
typedef struct { int32_t m[8]; } Block32;
typedef struct {
    uint8_t active; uint8_t pad1[3];
    int32_t moving;                 /* +4 */
    uint8_t pad8[52];
    int32_t cur[3];                 /* +60 */
    uint8_t pad72[4];
    int32_t target[3];              /* +76 */
    uint8_t pad88[4];
    uint8_t basic[48];              /* +92 */
    int32_t hold[3];                /* +140 */
    uint8_t pad152[4];
    Block32 state;                  /* +156 */
    Block32 nextState;              /* +188 */
    uint32_t words[12];             /* +220 */
    uint32_t nextWords[12];         /* +268 */
    uint8_t pad316[8];
} CameraMoveInfo;                   /* 324 bytes */
extern void updateBasicMoveInfo(void *basic, int32_t *cur, int moving);
extern void iCameraSeekToTarget(CameraMoveInfo *info);
extern int EGSMiscMemcpy(void *dst, void *src, int words);

int iCameraUpdateMoveInfoList(uint8_t *camera)
{
    int i;
    uint8_t result = 1;
    CameraMoveInfo *info;
    int moving;

    for (i = 0; i < *(int32_t *)(camera + 160); i++) {
        info = &(*(CameraMoveInfo **)(camera + 164))[i];
        if (info != 0 && info->active == 1) {
            moving = info->moving != 0;
            updateBasicMoveInfo(info->basic, info->cur, moving);
            iCameraSeekToTarget(info);
            if (!moving) {
                if (info->hold[0] == 0)
                    info->cur[0] = info->target[0];
                else
                    info->hold[0] = 0;
            } else {
                if (info->hold[0] == 0)
                    info->cur[0] = info->target[0];
                else
                    info->hold[0] = 0;
                if (info->hold[1] == 0)
                    info->cur[1] = info->target[1];
                else
                    info->hold[1] = 0;
                if (info->hold[2] == 0)
                    info->cur[2] = info->target[2];
                else
                    info->hold[2] = 0;
            }
            info->state = info->nextState;
            EGSMiscMemcpy(info->words, info->nextWords, 12);
        }
    }
    return result;
}


/* SF3 unit: camera_seek_to_target | iCameraSeekToTarget */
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

/* SF3 unit: seek_to_target | seekToTarget */
#include "sf3/recovered.h"

/* seekToTarget: SF2 SYPHON.MAP name by position (364 bytes in both games). One step of a 1-D spring seek: value +0,
 * velocity +4 (12-bit fraction), acceleration +8, target +12, max velocity +24, max acceleration +28 (negative: no
 * limit), spring +32. The wanted velocity (target - value) * spring is approached within the acceleration limit,
 * without overshooting it or reversing toward it, then clamped to the velocity limit; the value moves by the velocity
 * rounded away from zero. Field names are guesses. */
void seekToTarget(int32_t *seek)
{
    SfOffset4 t;
    int32_t want;
    int32_t lim;
    int32_t lim2;
    int32_t w;
    int32_t v;

    if (seek[0] == seek[3] && seek[1] == 0 && seek[2] == 0)
        return;
    want = (seek[3] - seek[0]) * seek[8];
    lim = seek[7];
    t.word[0] = want - seek[1];
    if (lim >= 0) {
        if (lim < (int32_t)t.word[0])
            t.word[0] = lim;
        else if ((int32_t)t.word[0] < -lim)
            t.word[0] = -lim;
    }
    t.word[1] = seek[1] + t.word[0];
    if (((int32_t)t.word[1] > 0 && want <= 0) || ((int32_t)t.word[1] < 0 && want >= 0)) {
        t.word[1] = 0;
    } else if (((int32_t)t.word[1] > 0 && (int32_t)t.word[1] >= want) || ((int32_t)t.word[1] < 0 && want >= (int32_t)t.word[1])) {
        t.word[1] = want;
    }
    lim2 = seek[6];
    w = t.word[1];
    if (lim2 >= 0) {
        if (lim2 < w)
            t.word[1] = lim2;
        else if (w < -lim2)
            t.word[1] = -lim2;
        else
            t.word[1] = w;
    } else {
        t.word[1] = w;
    }
    v = t.word[1];
    seek[2] = v - seek[1];
    seek[1] = v;
    if (v >= 0)
        v += 4095;
    else
        v -= 4095;
    seek[0] += v / 4096;
}
/* SF3 unit: seek_to_xz_target | seekToXZTarget */
#include "sf3/recovered.h"

/* seekToXZTarget: SF2 SYPHON.MAP name by position. Spring-seeks a 3-D value (+0) toward its target (+48) in the XZ
 * plane: velocity +16, acceleration +32 (vectors of 4 words), max velocity / max acceleration / spring at +96/+100/+104.
 * The XZ offset is normalised, the move is projected onto that direction and run through seekToTarget, and the
 * resulting velocity is applied with Y left alone. Field names are guesses. */
typedef struct { int32_t vx, vy, vz, pad; } SeekVec;
typedef struct { SeekVec pos; SeekVec vel; SeekVec acc; SeekVec tgt; int32_t pad[8]; int32_t maxVel, maxAcc, spring; } SeekXYZ;

void seekToXZTarget(SeekXYZ *seek)
{
    extern void seekToTarget(int32_t *seek);
    SeekVec d;
    SeekVec n;
    SeekVec out;
    int32_t rec[10];
    int32_t x;
    int32_t y;
    int32_t z;

    if (seek->pos.vx == seek->tgt.vx && seek->vel.vx == 0 && seek->acc.vx == 0 && seek->pos.vz == seek->tgt.vz && seek->vel.vz == 0 && seek->acc.vz == 0)
        return;
    d.vx = seek->tgt.vx - seek->pos.vx;
    d.vy = 0;
    d.vz = seek->tgt.vz - seek->pos.vz;
    if (d.vx != 0 || d.vz != 0) {
        GTEMath_VectorNormal((const uint32_t *)&d, (uint32_t *)&n);
        rec[0] = 0;
        rec[3] = EGSMathFIXMul(d.vx, n.vx) + EGSMathFIXMul(d.vz, n.vz);
        rec[1] = EGSMathFIXMul(seek->vel.vx, n.vx) + EGSMathFIXMul(seek->vel.vz, n.vz);
        rec[2] = EGSMathFIXMul(seek->acc.vx, n.vx) + EGSMathFIXMul(seek->acc.vz, n.vz);
        rec[6] = seek->maxVel;
        rec[7] = seek->maxAcc;
        rec[8] = seek->spring;
        seekToTarget(rec);
        out.vx = EGSMathFIXMul(n.vx, rec[1]);
        out.vy = n.vy;
        out.vz = EGSMathFIXMul(n.vz, rec[1]);
    } else {
        out.vx = 0;
        out.vy = 0;
        out.vz = 0;
    }
    seek->acc.vx = out.vx - seek->vel.vx;
    seek->acc.vy = seek->acc.vy;
    seek->acc.vz = out.vz - seek->vel.vz;
    seek->vel.vx = out.vx;
    seek->vel.vy = seek->vel.vy;
    seek->vel.vz = out.vz;
    x = out.vx;
    if (x >= 0)
        x += 4095;
    else
        x -= 4095;
    out.vx = x / 4096;
    y = out.vy;
    if (y >= 0)
        y += 4095;
    else
        y -= 4095;
    out.vy = y / 4096;
    z = out.vz;
    if (z >= 0)
        z += 4095;
    else
        z -= 4095;
    out.vz = z / 4096;
    seek->pos.vx += out.vx;
    seek->pos.vy = seek->pos.vy;
    seek->pos.vz += out.vz;
}
/* SF3 unit: seek_to_xyz_target | seekToXYZTarget */
#include "sf3/recovered.h"

/* seekToXYZTarget: SF2 SYPHON.MAP name by position. Spring-seeks a 3-D value (+0) toward its target (+48): velocity
 * +16, acceleration +32 (vectors of 4 words), max velocity / max acceleration / spring at +96/+100/+104. The offset is
 * normalised, the motion is projected onto that direction and run through seekToTarget, and the resulting velocity
 * is applied. Field names are guesses. */
typedef struct { int32_t vx, vy, vz, pad; } SeekVec;
typedef struct { SeekVec pos; SeekVec vel; SeekVec acc; SeekVec tgt; int32_t pad[8]; int32_t maxVel, maxAcc, spring; } SeekXYZ;

void seekToXYZTarget(SeekXYZ *seek)
{
    extern void seekToTarget(int32_t *seek);
    SeekVec d;
    SeekVec n;
    SeekVec out;
    int32_t rec[10];
    int32_t x;
    int32_t y;
    int32_t z;

    if (seek->pos.vx == seek->tgt.vx && seek->vel.vx == 0 && seek->acc.vx == 0 && seek->pos.vy == seek->tgt.vy && seek->vel.vy == 0 && seek->acc.vy == 0 && seek->pos.vz == seek->tgt.vz && seek->vel.vz == 0 && seek->acc.vz == 0)
        return;
    d.vx = seek->tgt.vx - seek->pos.vx;
    d.vy = seek->tgt.vy - seek->pos.vy;
    d.vz = seek->tgt.vz - seek->pos.vz;
    if (d.vx != 0 || d.vy != 0 || d.vz != 0) {
        GTEMath_VectorNormal((const uint32_t *)&d, (uint32_t *)&n);
        rec[0] = 0;
        rec[3] = EGSMathFIXMul(d.vx, n.vx) + EGSMathFIXMul(d.vy, n.vy) + EGSMathFIXMul(d.vz, n.vz);
        rec[1] = EGSMathFIXMul(seek->vel.vx, n.vx) + EGSMathFIXMul(seek->vel.vy, n.vy) + EGSMathFIXMul(seek->vel.vz, n.vz);
        rec[2] = EGSMathFIXMul(seek->acc.vx, n.vx) + EGSMathFIXMul(seek->acc.vy, n.vy) + EGSMathFIXMul(seek->acc.vz, n.vz);
        rec[6] = seek->maxVel;
        rec[7] = seek->maxAcc;
        rec[8] = seek->spring;
        seekToTarget(rec);
        out.vx = EGSMathFIXMul(n.vx, rec[1]);
        out.vy = EGSMathFIXMul(n.vy, rec[1]);
        out.vz = EGSMathFIXMul(n.vz, rec[1]);
    } else {
        out.vx = 0;
        out.vy = 0;
        out.vz = 0;
    }
    seek->acc.vx = out.vx - seek->vel.vx;
    seek->acc.vy = out.vy - seek->vel.vy;
    seek->acc.vz = out.vz - seek->vel.vz;
    seek->vel = out;
    x = out.vx;
    if (x >= 0)
        x += 4095;
    else
        x -= 4095;
    out.vx = x / 4096;
    y = out.vy;
    if (y >= 0)
        y += 4095;
    else
        y -= 4095;
    out.vy = y / 4096;
    z = out.vz;
    if (z >= 0)
        z += 4095;
    else
        z -= 4095;
    out.vz = z / 4096;
    seek->pos.vx += out.vx;
    seek->pos.vy += out.vy;
    seek->pos.vz += out.vz;
}
/* SF3 unit: camera_update | CameraUpdate */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_camera_update.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void CameraUpdate(void)
{
    extern int gCameraList[2];
    extern void cameraUpdate(int);
    int i;
    for (i = 0; i < 2; i++) {
        if (gCameraList[i])
            cameraUpdate(gCameraList[i]);
    }
}

/* SF3 unit: camera_prepare_for_display | CameraPrepareForDisplay */
#include "sf3/recovered.h"

/* CameraPrepareForDisplay: SYPHON.MAP prototype name (opcode shape 1.000; SF1 counterpart sub_8001AF64, prototype
 * CameraUpdateBeforeDisplay, matched on claude/sf1-match-main d8fe596; its C form ported by claude match-main round
 * 10). Saves the display frame matrix and the projection of both cameras (gCameraList, gp) into
 * gCameraOriginalMatrices / gCameraOriginalProjections, then rescales each active camera with iCameraScale. The camera
 * list is read as 32-bit addresses as in the SF1 form; with typed pointers gcc strength-reduces the projection store,
 * which retail does not. */

void CameraPrepareForDisplay(void)
{
    extern uint32_t gCameraList[2];
    extern uint32_t gCameraOriginalMatrices[16];
    extern int32_t gCameraOriginalProjections[2];
    extern void iCameraScale(uint32_t *camera);
    int32_t i;
    SfFrame *frame;

    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0) {
            frame = **(SfFrame ***)gCameraList[i];
            EGSFrameGetMatrix(frame, 0, (SfMatrixView32 *)&gCameraOriginalMatrices[i * 8]);
            gCameraOriginalProjections[i] = *(uint16_t *)(*(uint8_t **)gCameraList[i] + 4);
        }
    }
    for (i = 0; i < 2; i++) {
        if (gCameraList[i] != 0)
            iCameraScale((uint32_t *)gCameraList[i]);
    }
}

/* SF3 unit: camera_restore_after_display | CameraRestoreAfterDisplay */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_camera_restore_after_display.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void CameraRestoreAfterDisplay(void)
{
    extern char **gCameraList[2];
    extern int gCameraOriginalProjections[];
    extern struct { int w[8]; } gCameraOriginalMatrices[];
    extern void EGSFrameSetMatrix(int, int, void *);
    int i;
    for (i = 0; i < 2; i++) {
        if (gCameraList[i]) {
            EGSFrameSetMatrix(*(int *)*gCameraList[i], 0, &gCameraOriginalMatrices[i]);
            *(short *)(*gCameraList[i] + 4) = gCameraOriginalProjections[i];
        }
    }
}

/* SF3 unit: i_camera_scale | iCameraScale */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_camera_scale.c; names from the SF2 SYPHON.MAP. */

int iCameraScale(uint8_t **camera)
{
    extern void EGSFrameSetLocalAxes(uint8_t *, int, int *, int *, int *);
    int x[4];
    int y[4];
    int z[4];
    int w[1];
    uint8_t *frame = *(uint8_t **)*camera;
    EGSFrameGetLocalAxes(frame, 0, x, y, z);
    x[0] = EGSMathFIXMul(x[0], 27648);
    x[1] = EGSMathFIXMul(x[1], 27648);
    x[2] = EGSMathFIXMul(x[2], 27648);
    y[0] = EGSMathFIXMul(y[0], 27648);
    y[1] = EGSMathFIXMul(y[1], 27648);
    y[2] = EGSMathFIXMul(y[2], 27648);
    EGSFrameSetLocalAxes(frame, 0, x, y, z);
    *(unsigned short *)(*camera + 4) = (*(unsigned short *)(*camera + 4) << 12) / 27648;
    return 1;
}

/* SF3 unit: i_game_camera_vector_camera_relative_to_world_relative | iGameCameraVector_CameraRelativeToWorldRelative */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80031CC0 (508 bytes). iGameCameraVector_CameraRelativeToWorldRelative: SF2 prototype SYPHON.MAP name
 * (0x80030F5C, unique best opcode-shape twin, ratio 1.000). Port of SF2
 * iGameCameraVector_CameraRelativeToWorldRelative (zm2283145/Syphon-Filter-2-Decomp-Project branch claude/sf2-match-
 * main fc8ad8e, src/recovered/sf2_claude_main_r11.c, SF2 0x800311F8, 508 bytes, all opcodes equal) unchanged. converts
 * a camera-relative offset (x right, y up, z forward) to world space: takes the camera yaw (look-at or scripted angle
 * parameter by +0x129A, scalar or vector per +2272), builds the forward vector with EGSGeometry_AngleToVectorYX, the
 * right vector (fwd.z, 0, -fwd.x), scales both by the offset (EGSMathFIXMul) and sums them with the up offset into
 * out. The scaled components are written through int pointers into the vectors (scalar stores), which lets retail
 * schedule each store after the next call's argument loads */
void iGameCameraVector_CameraRelativeToWorldRelative(uint8_t *camera, struct { int32_t x, y, z, w; } *rel, int32_t *out)
{
    struct vec4 { int32_t x, y, z, w; };
    struct vec4 ang;
    struct vec4 right;
    struct vec4 fwd;
    int32_t up;
    uint8_t *mode;

    if (camera[0x129A] == 0) {
        mode = *(uint8_t **)(camera + 164);
        if (!*(int32_t *)(mode + 2272))
            ang.x = *(int32_t *)(mode + 2280);
        else
            ang = *(struct vec4 *)(mode + 2280);
    } else {
        mode = *(uint8_t **)(camera + 164);
        if (!*(int32_t *)(mode + 2272))
            ang.x = *(int32_t *)(mode + 2328);
        else
            ang = *(struct vec4 *)(mode + 2328);
    }
    ang.z = 0;
    ang.x = 0;
    EGSGeometry_AngleToVectorYX(&ang, &fwd);
    right.x = fwd.z;
    right.y = 0;
    right.z = -fwd.x;
    ((int32_t *)&right)[0] = EGSMathFIXMul(right.x, rel->x);
    ((int32_t *)&right)[1] = EGSMathFIXMul(right.y, rel->x);
    ((int32_t *)&right)[2] = EGSMathFIXMul(right.z, rel->x);
    up = rel->y;
    ((int32_t *)&fwd)[0] = EGSMathFIXMul(fwd.x, rel->z);
    ((int32_t *)&fwd)[1] = EGSMathFIXMul(fwd.y, rel->z);
    ((int32_t *)&fwd)[2] = EGSMathFIXMul(fwd.z, rel->z);
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[0] += right.x;
    out[1] += right.y;
    out[2] += right.z;
    out[1] += up;
    out[0] += fwd.x;
    out[1] += fwd.y;
    out[2] += fwd.z;
}

/* SF3 unit: i_game_camera_calculate_world_relative_offset | iGameCameraCalculateWorldRelativeOffset */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_game_camera_calculate_world_relative_offset.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void iGameCameraCalculateWorldRelativeOffset(char *camera)
{
    struct vec4 { int w[4]; };
    extern void iGameCameraVector_CameraRelativeToWorldRelative(char *, struct vec4 *, char *);
    struct vec4 offset;
    char *mode = *(char **)(camera + 0xa4);
    if (*(int *)(mode + 0x28c) == 0)
        offset.w[0] = *(int *)(mode + 0x294);
    else
        offset = *(struct vec4 *)(mode + 0x294);
    iGameCameraVector_CameraRelativeToWorldRelative(camera, &offset, camera + 0x129c);
}

/* SF3 unit: game_camera_get_current_position | GameCameraGetCurrentPosition */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_camera_get_current_position.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameCameraGetCurrentPosition(char *camera, int *position)
{
    struct vec4 { int w[4]; };
    char *mode = *(char **)(camera + 0xa4);
    if (*(int *)(mode + 0x514) == 0)
        position[0] = *(int *)(mode + 0x51c);
    else
        *(struct vec4 *)position = *(struct vec4 *)(mode + 0x51c);
}

/* SF3 unit: game_camera_get_target_position | GameCameraGetTargetPosition */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_camera_get_target_position.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameCameraGetTargetPosition(char *camera, int *position)
{
    struct vec4 { int w[4]; };
    char *mode = *(char **)(camera + 0xa4);
    if (*(int *)(mode + 0x514) == 0)
        position[0] = *(int *)(mode + 0x54c);
    else
        *(struct vec4 *)position = *(struct vec4 *)(mode + 0x54c);
}

/* SF3 unit: game_camera_get_current_orientation | GameCameraGetCurrentOrientation */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_game_camera_get_current_orientation.c; names from the SF2 SYPHON.MAP. */

void GameCameraGetCurrentOrientation(uint8_t *camera, int *dir, int *roll)
{
    struct vec4 { int x, y, z, w; };
    extern void GameCameraGetCurrentPosition(uint8_t *, struct vec4 *);
    struct vec4 pos;
    struct vec4 target;
    struct vec4 r;
    uint8_t *mode;
    GameCameraGetCurrentPosition(camera, &pos);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int *)(mode + 976))
        target.x = *(int *)(mode + 984);
    else
        target = *(struct vec4 *)(mode + 984);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int *)(mode + 2272))
        r.x = *(int *)(mode + 2280);
    else
        r = *(struct vec4 *)(mode + 2280);
    dir[0] = target.x - pos.x;
    dir[1] = target.y - pos.y;
    dir[2] = target.z - pos.z;
    *roll = r.z;
}

/* SF3 unit: game_camera_get_target_orientation | GameCameraGetTargetOrientation */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_game_camera_get_target_orientation.c; names from the SF2 SYPHON.MAP. */

void GameCameraGetTargetOrientation(uint8_t *camera, int *dir, int *roll)
{
    struct vec4 { int x, y, z, w; };
    extern void GameCameraGetTargetPosition(uint8_t *, struct vec4 *);
    struct vec4 pos;
    struct vec4 target;
    struct vec4 r;
    uint8_t *mode;
    GameCameraGetTargetPosition(camera, &pos);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int *)(mode + 976))
        target.x = *(int *)(mode + 1032);
    else
        target = *(struct vec4 *)(mode + 1032);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int *)(mode + 2272))
        r.x = *(int *)(mode + 2328);
    else
        r = *(struct vec4 *)(mode + 2328);
    dir[0] = target.x - pos.x;
    dir[1] = target.y - pos.y;
    dir[2] = target.z - pos.z;
    *roll = r.z;
}

/* SF3 unit: camera_primary | GameCameraGetPrimaryGobj */
#include "sf3/recovered.h"

SfAddress GameCameraGetPrimaryGobj(const uint8_t *camera)
{
    return *(const SfAddress *)(camera + 0xdc);
}

/* SF3 unit: i_game_camera_get_frame_from_frame_number | iGameCameraGetFrameFromFrameNumber */
#include <stdint.h>
#include <stddef.h>

/* Name from the SF2 prototype SYPHON.MAP. The camera keeps one 60-byte frame
 * record per mode (index at +0x134); frames 0/1 live at +0xe68/+0xe6c. */
int iGameCameraGetFrameFromFrameNumber(uint8_t *camera, int frame)
{
    switch (frame) {
    case 0: {
        int offset = *(int *)(camera + 0x134) * 60;
        return *(int *)(camera + offset + 0xe68);
    }
    case 1: {
        int offset = *(int *)(camera + 0x134) * 60;
        return *(int *)(camera + offset + 0xe6c);
    }
    }
    return 0;
}
/* SF3 unit: i_game_camera_get_gobj_from_frame_number | iGameCameraGetGobjFromFrameNumber */
#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_i_game_camera_get_gobj_from_frame_number.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int iGameCameraGetGobjFromFrameNumber(char *camera, int number)
{
    extern int iGameCameraGetFrameFromFrameNumber(char *, int);
    int result = 0;
    int frame = iGameCameraGetFrameFromFrameNumber(camera, number);
    int first = 0;
    int second = 0;
    char *gobj = *(char **)(camera + 0xdc);
    if (gobj)
        first = *(int *)(*(char **)(gobj + 8) + 12);
    if (*(char **)(camera + 0xe0))
        second = *(int *)(*(char **)(*(char **)(camera + 0xe0) + 8) + 12);
    if (first && frame == first)
        result = (int)gobj;
    else if (second && frame == second)
        result = *(int *)(camera + 0xe0);
    return result;
}

/* SF3 unit: game_camera_gobj_get_default_frame_offset | GameCameraGobjGetDefaultFrameOffset */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_game_camera_gobj_get_default_frame_offset.c; names from the SF2 SYPHON.MAP. */

void GameCameraGobjGetDefaultFrameOffset(uint8_t *camera, uint8_t *gobj, int *offset)
{
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    offset[0] = 0;
    offset[1] = 0;
    offset[2] = 0;
    if (gobj && (unsigned char)(gobj[38] - 1) < 2)
        offset[1] = 70;
    if (gobj == *(uint8_t **)(camera + 220)) {
        struct cam { char pad[308]; int current; char pad2[3368]; struct { int mode; char pad[56]; } info[4]; } *cam = (struct cam *)camera;
        int mode = cam->info[cam->current].mode;
        if (iBitArrayTest(4, (uint32_t *)(camera + mode * 224 + 320))) {
            int *stack = (int *)(camera + 4876);
            int v = stack[stack[0]];
            if (v != (int)0x80000001)
                offset[1] = v;
        }
    }
}


/* SF3 unit: i_game_camera_reset_frame_info | iGameCameraResetFrameInfo */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_i_game_camera_reset_frame_info.c; names from the SF2 SYPHON.MAP. */

void iGameCameraResetFrameInfo(uint8_t *camera, int frame, int value)
{
    extern uint8_t *iGameCameraGetGobjFromFrameNumber(uint8_t *, int);
    extern void GameCameraGobjGetDefaultFrameOffset(uint8_t *, uint8_t *, int *);
    extern void CameraResetFrameInfo(uint8_t *, int, int, int *);
    struct cam { char pad[308]; int current; char pad2[3376]; struct { int a; int b; char pad[52]; } info[4]; } *cam = (struct cam *)camera;
    int offset[4];
    uint8_t *gobj;
    int *p;
    switch (frame) {
    case 0:
        cam->info[cam->current].a = value;
        break;
    case 1:
        cam->info[cam->current].b = value;
        break;
    default:
        return;
    }
    gobj = iGameCameraGetGobjFromFrameNumber(camera, frame);
    p = offset;
    GameCameraGobjGetDefaultFrameOffset(camera, gobj, p);
    CameraResetFrameInfo(camera, frame, value, p);
}

/* SF3 unit: i_game_camera_get_additional_yoffset_during_hang | iGameCameraGetAdditionalYOffsetDuringHang */
/* SF2 January SYPHON.MAP names this routine at 0x80031CE8. While the
 * followed object is hanging, its bit 21 and the camera mode select a
 * -32 offset. Otherwise the caller can request a +64 offset. */
#include <stdint.h>

int iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *camera, uint8_t want)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    uint8_t *obj = *(uint8_t **)(*(uint8_t **)(camera + 220) + 16);
    int mode = *(int32_t *)(camera + 308);

    if (obj[12] == 8) {
        if (BIT_ARRAY_TEST(obj, 21) && ((1792 >> mode) & 1))
            return -32;
        return (want != 0) << 6;
    }
    return 0;
}


/* SF3 unit: i_game_camera_set_mode | iGameCameraSetMode */
#include "sf3/recovered.h"

typedef struct SfCameraMoveScratch SfCameraMoveScratch;
typedef struct SfCameraMoveChannel SfCameraMoveChannel;

/* iGameCameraSetMode (SF3 US 0x80032540, 2816 bytes; SF2 twin iGameCameraSetMode 0x80031A78, same size).
 * Select the mode's frames and offset preset, reset affected move channels,
 * then install the follow limits. The third argument is unused in retail.
 *
 * FORCED MATCH (3 constructs, marked FORCED below and listed in the manifest row's forced_match):
 *  - do { } while (0) around the zoom target: its loop-end note ends gcc's first cse path, so the
 *    follow-limit calls take a fresh &mask (retail addiu s0,sp,24) instead of the struct-copy source
 *    address pseudo from the first MOVE after the switch (long-lived s5);
 *  - a second view of the mode entry (cam + mode * 60 + 3680 through off/p/m) in the 12/15/16 arm;
 *  - resetZoom, a duplicate of resetAngle (never changed separately).
 * Each plain rewrite was rebuilt and does not match (r25 d2/d3/d5/d6, r1, r2). */
int iGameCameraSetMode(uint8_t *cam, int mode, uint8_t flag, uint8_t cut)
{
    typedef struct {
        int x, y, z, w;
    } Vec;
    typedef struct {
        int p[8];
    } Params;
    typedef struct {
        int index, pad;
        void *a, *b;
        uint8_t *target, *move;
        Params params;
        uint8_t flag;
    } Mode;
    typedef struct {
        int pad;
        Vec offset, angle;
        int zoom, extra, res;
        Vec maxV, maxA, spring, v[8];
    } Preset;
    extern const Vec D_8010C114;
    extern int32_t CameraSetMoveValue(SfOffset4 *, SfOffset4 *, uint32_t, SfCameraMoveScratch *);
    extern int32_t iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *, uint8_t);
    extern int32_t CameraSetTarget(SfCameraMoveChannel *, SfCameraMoveScratch *);
    extern void iGameCameraResetFrameInfo(uint8_t *, int, int);
    extern void gameCameraSetFollowSpringiness(uint8_t *, SfOffset4 *, SfOffset4 *, int32_t *, SfOffset4 *,
                                               uint8_t);
    extern void gameCameraSetFollowMaxAcceleration(uint8_t *, SfOffset4 *, int32_t *, SfOffset4 *, uint8_t);
    extern void gameCameraSetFollowMaxVelocity(uint8_t *, SfOffset4 *, int32_t *, SfOffset4 *, uint8_t);
    extern void GameCameraRequestCut(uint8_t *);
#define STATE (*(uint8_t **)(cam + 164))
#define FIRST (*(uint8_t **)(cam + 220))
#define SECOND (*(uint8_t **)(cam + 224))
#define MODE (*(int *)(cam + 308))
#define VALUE (*(Vec *)(cam + 176))
#define MASK (*(Vec *)(cam + 196))
#define ALL(a, b, c)                                                                                       \
    mask.x = (a);                                                                                          \
    mask.y = (b);                                                                                          \
    mask.z = (c)
#define APPLY(v)                                                                                           \
    VALUE = (v);                                                                                           \
    MASK = mask;                                                                                           \
    cam[212] = 1
#define SCRATCH ((SfCameraMoveScratch *)(cam + 168))
#define MOVE(i, loc, to, base)                                                                             \
    {                                                                                                      \
        uint8_t *p;                                                                                        \
        APPLY(preset->v[i]);                                                                               \
        p = STATE;                                                                                         \
        CameraSetMoveValue((SfOffset4 *)(p + loc), (SfOffset4 *)(p + to), *(uint32_t *)(p + base),         \
                           SCRATCH);                                                                       \
    }
#define TARGET(off) CameraSetTarget((SfCameraMoveChannel *)(STATE + off), SCRATCH)
#define RESET(off)                                                                                         \
    {                                                                                                      \
        uint8_t *p = STATE + off;                                                                          \
        CameraSetMoveValue((SfOffset4 *)(p + 12), 0, *(uint32_t *)(p + 4), SCRATCH);                       \
        *(int *)(p + 28) = 0;                                                                              \
        *(int *)(p + 32) = 0;                                                                              \
        *(int *)(p + 36) = 0;                                                                              \
        *(int *)(p + 44) = 0;                                                                              \
        *(int *)(p + 48) = 0;                                                                              \
        *(int *)(p + 52) = 0;                                                                              \
    }
#define LINK(obj, field)                                                                                   \
    if (obj && *(uint8_t **)(obj + 8))                                                                     \
    entry->field = *(void **)(*(uint8_t **)(obj + 8) + 12)
    Mode *entry = (Mode *)(cam + 3680 + mode * 60);
    int previous = MODE;
    Preset *preset = (Preset *)(cam + 320 + entry->index * 224);
    Vec mask = D_8010C114;
    Vec offset;
    Vec angle, prev;
    Params params;
    int spring, accel, speed;
    uint8_t resetAngle;
    uint8_t resetOffset;
    int zoom = preset->zoom;
    uint8_t resetZoom; /* FORCED: duplicate of resetAngle (plain resetAngle does not match) */
    offset = preset->offset;
    resetAngle = previous == 17;
    resetOffset = resetAngle;
    resetZoom = resetAngle;
    MODE = mode;
    ALL(1, 1, 1);
    MOVE(7, 2440, 2472, 2272);
    MOVE(6, 2424, 2456, 2272);
    switch (mode) {
    case 5:
    case 14:
        entry->a = *(void **)(cam + 232);
        entry->b = 0;
        break;
    case 6:
    case 13:
        entry->a = *(void **)(cam + 232);
        LINK(FIRST, b);
        break;
    case 3:
    case 7:
    case 17:
        LINK(FIRST, a);
        LINK(SECOND, b);
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        if ((*(uint8_t **)(FIRST + 16))[12] == 8) {
            offset.y += iGameCameraGetAdditionalYOffsetDuringHang(cam, 0);
            resetOffset = 1;
        }
        LINK(FIRST, a);
        entry->b = 0;
        ALL(1, 0, 0);
        if (mode == 11)
            angle.x = preset->angle.x;
        else {
            uint8_t *p;
            ALL(1, 1, 0);
            p = STATE;
            if (!*(int *)(p + 2272))
                prev.x = *(int *)(p + 2280);
            else
                prev = *(Vec *)(p + 2280);
            if ((preset->angle.x - prev.x >= 0 ? preset->angle.x - prev.x : prev.x - preset->angle.x) < 114)
                angle.x = preset->angle.x;
            else
                angle.x = prev.x;
            angle.y = prev.y;
        }
        APPLY(angle);
        TARGET(2268);
        break;
    case 12:
    case 15:
    case 16: {
        /* FORCED: second view of entry (entry-> does not match) */
        int off = mode * 60;
        uint8_t *p = cam + off;
        Mode *m = (Mode *)(p + 3680);
        FIRST = m->target;
        SECOND = m->move;
        params = m->params;
        angle.x = params.p[5];
        angle.y = params.p[6];
        angle.z = params.p[7];
        cam[4762] = m->flag;
    }
        switch (mode) {
        case 15:
            SECOND = 0;
            entry->a = cam + 272;
            LINK(FIRST, b);
            EGSFrameSetPosition((SfFrame *)(cam + 272), 0, (void *)&angle);
            preset->zoom = 0;
            break;
        case 12:
        case 16:
            SECOND = 0;
            LINK(FIRST, a);
            entry->b = 0;
            break;
        }
        break;
    default:
        LINK(FIRST, a);
        entry->b = entry->a;
        if (mode == 1 || mode == 4) {
            ALL(1, 0, 0);
            APPLY(preset->angle);
            TARGET(2268);
        }
    }
    ALL(1, 1, 1);
    MOVE(0, 2488, 2536, 2272);
    MOVE(1, 2504, 2552, 2272);
    MOVE(2, 2520, 2568, 2272);
    MOVE(3, 2812, 2860, 2596);
    MOVE(4, 2828, 2876, 2596);
    MOVE(5, 2844, 2892, 2596);
    iGameCameraResetFrameInfo(cam, 0, (int)entry->a);
    iGameCameraResetFrameInfo(cam, 1, (int)entry->b);
    ALL(1, 1, 1);
    APPLY(offset);
    TARGET(648);
    if (resetOffset) {
        VALUE = offset;
        MASK = mask;
        RESET(648);
    }
    ALL(1, 1, 1);
    APPLY(preset->angle);
    TARGET(2592);
    if (resetAngle) {
        VALUE = preset->angle;
        MASK = mask;
        RESET(2592);
    }
    /* FORCED: do { } while (0) - ends the cse path so the follow calls recompute &mask */
    do {
        VALUE.x = preset->zoom;
        cam[212] = 1;
        TARGET(1944);
    } while (0);
    if (resetZoom) {
        VALUE.x = preset->zoom;
        RESET(1944);
    }
    if (preset->extra >= 0) {
        VALUE.x = preset->extra;
        cam[212] = 1;
        TARGET(0);
    }
    ALL(1, 1, 1);
    spring = preset->spring.x;
    accel = preset->maxA.x;
    speed = preset->maxV.x;
    gameCameraSetFollowSpringiness(cam, (SfOffset4 *)&preset->spring, 0, &spring, (SfOffset4 *)&mask, 1);
    gameCameraSetFollowMaxAcceleration(cam, (SfOffset4 *)&preset->maxA, &accel, (SfOffset4 *)&mask, 1);
    gameCameraSetFollowMaxVelocity(cam, (SfOffset4 *)&preset->maxV, &speed, (SfOffset4 *)&mask, 1);
    if (cut == 1)
        GameCameraRequestCut(cam);
    preset->zoom = zoom;
    cam[312] = 1;
#undef STATE
#undef FIRST
#undef SECOND
#undef MODE
#undef VALUE
#undef MASK
#undef ALL
#undef APPLY
#undef SCRATCH
#undef MOVE
#undef TARGET
#undef RESET
#undef LINK
    return 1;
}

/* SF3 unit: game_camera_set_mode_params | iGameCameraSetModeParams */
#include "sf3/recovered.h"

int iGameCameraSetModeParams(uint8_t *cam, int mode, int target, int move, int32_t *params, uint8_t flag)
{
    typedef struct {
        int32_t a, b, c, d;
        int16_t e;
        int16_t pad;
        int32_t f, g, h;
    } CamParams;
    typedef struct {
        uint8_t pad0[16];
        int32_t target;
        int32_t move;
        CamParams params;
        uint8_t flag;
    } CamMode;
    CamMode *m = (CamMode *)(cam + 3680 + mode * 60);
#define p ((CamParams *)params)
    int changed = 0;

    if (target != 0) {
        if (m->target != target) {
            m->target = target;
            changed = 1;
        }
    } else if (m->target == 0) {
        m->target = *(int32_t *)(cam + 220);
    }
    if (move != 0) {
        if (m->move != move) {
            m->move = move;
            changed = 1;
        }
    } else if (m->move == 0) {
        m->move = *(int32_t *)(cam + 224);
    }
    if (params != 0) {
        if (m->params.a != p->a || m->params.b != p->b || m->params.c != p->c || m->params.d != p->d
            || m->params.e != p->e || m->params.f != p->f || m->params.g != p->g || m->params.h != p->h) {
            m->params = *p;
            changed = 1;
        }
    }
    m->flag = flag;
    return changed;
}

/* SF3 unit: game_camera_set_mode | GameCameraSetMode */
/* GameCameraSetMode: ported from SF2 src/recovered/sf2_sweep_round10.c (SF2 0x8003270C, 1044 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 0x800331D4 twin; body unchanged. */
#include "sf2/recovered.h"

/* GameCameraSetMode: Sets the game camera mode: finds and handles a matching fixed camera, applies the mode parameters and updates the camera frame matrix. */
void GameCameraSetMode(uint8_t *ctx, int32_t idx, int32_t a2, int32_t a3, int32_t *pos, int16_t *mtx, uint8_t *cam, uint8_t flag, uint8_t a8)
{
    typedef struct { int32_t x, y, z; } SfVec;
    typedef struct { int16_t m[3][3]; int16_t pad; SfVec t; } SfMat;
    typedef struct { int32_t id; SfMat mat; } SfFixedCam;
    typedef struct { uint32_t flags; uint8_t pad[220]; } SfCamMode;
    typedef struct { int32_t mode; int32_t pad[3]; int32_t f16; int32_t f20; int32_t pad2[9]; } SfCamEnt;
    typedef struct {
        SfMat **frame;
        uint8_t pad4[216];
        int32_t f220, f224;
        uint8_t pad228[4];
        SfMat *cur;
        uint8_t pad236[36];
        SfMat mat;
        int32_t f304;
        uint8_t pad308[8];
        uint8_t state[48];
        SfCamMode modes[14];
        uint8_t pad3500[180];
        SfCamEnt ent[8];
    } SfCam;
    extern uint8_t iGameCameraHandleFixedCam(uint8_t *ctx, uint8_t *flag, int32_t idx, SfMat *mtx, uint8_t **cam);
    extern uint8_t iGameCameraSetModeParams(uint8_t *ctx, int32_t idx, int32_t a2, int32_t a3, SfMat *mtx, uint8_t a8);
    extern uint8_t SetOrClearState(uint8_t *state, int32_t kind, int32_t idx, uint8_t flag, int32_t *out);
    extern void EGSFrameSetMatrix(SfMat *dst, int32_t a1, SfMat *src);
    extern void sf_func_80031A78(uint8_t *ctx, int32_t mode, uint8_t flag, uint8_t a8);
#define CTX ((SfCam *)ctx)
#define POS ((SfVec *)pos)
#define MTX ((SfMat *)mtx)
    SfVec vec;
    SfMat mat;
    int32_t out;
    uint32_t w;
    uint8_t b0;
    uint8_t b1;
    uint8_t ok;
    SfMat *src;
    SfMat *dst;

    w = CTX->modes[CTX->ent[idx].mode].flags;
    b0 = w & 1;
    b1 = (w >> 1) & 1;
    if (idx == 0 && !flag)
        return;
    if (b0 || b1) {
        if (b0) {
            if (flag && pos == 0) {
                src = *CTX->frame;
                vec.x = src->t.x;
                vec.y = src->t.y;
                vec.z = src->t.z;
                vec.y = -vec.y;
                pos = (int32_t *)&vec;
            }
            if (pos) {
                mat.t.x = POS->x;
                mat.t.y = POS->y;
                mat.t.z = POS->z;
                mtx = (int16_t *)&mat;
            }
        } else {
            if (flag && mtx == 0) {
                src = *CTX->frame;
                mat.m[0][0] = src->m[0][0];
                mat.m[0][1] = -src->m[0][1];
                mat.m[0][2] = src->m[0][2];
                mat.m[1][0] = -src->m[1][0];
                mat.m[1][1] = src->m[1][1];
                mat.m[1][2] = -src->m[1][2];
                mat.m[2][0] = src->m[2][0];
                mat.m[2][1] = -src->m[2][1];
                mat.m[2][2] = src->m[2][2];
                mat.t.x = src->t.x;
                mat.t.y = -src->t.y;
                mat.t.z = src->t.z;
                mtx = (int16_t *)&mat;
            }
        }
        if (!iGameCameraHandleFixedCam(ctx, &flag, idx, MTX, &cam))
            return;
        if (cam)
            mtx = (int16_t *)(cam + 4);
    }
    if (flag)
        ok = iGameCameraSetModeParams(ctx, idx, a2, a3, MTX, a8);
    else
        ok = 0;
    if (!SetOrClearState(CTX->state, 18, idx, flag, &out)) {
        if (!ok)
            return;
        if (out != idx)
            return;
    }
    if (!flag) {
        cam = iGameCameraFindFirstFixedCamWithMatchingCameraMode((const uint8_t *)ctx, out);
        mtx = 0;
        if (cam)
            mtx = (int16_t *)(cam + 4);
        iGameCameraSetModeParams(ctx, out, a2, a3, MTX, a8);
    }
    if (mtx) {
        dst = &CTX->mat;
        if (CTX->f304 == 0) {
            dst->m[0][0] = MTX->m[0][0];
            dst->m[0][1] = -MTX->m[0][1];
            dst->m[0][2] = MTX->m[0][2];
            dst->m[1][0] = -MTX->m[1][0];
            dst->m[1][1] = MTX->m[1][1];
            dst->m[1][2] = -MTX->m[1][2];
            dst->m[2][0] = MTX->m[2][0];
            dst->m[2][1] = -MTX->m[2][1];
            dst->m[2][2] = MTX->m[2][2];
            dst->t.x = MTX->t.x;
            dst->t.y = -MTX->t.y;
            dst->t.z = MTX->t.z;
        } else
            EGSFrameSetMatrix(dst, 0, MTX);
        CTX->cur = &CTX->mat;
    }
    CTX->f220 = CTX->ent[out].f16;
    CTX->f224 = CTX->ent[out].f20;
    sf_func_80031A78(ctx, out, flag, a8);
#undef CTX
#undef POS
#undef MTX
}

/* SF3 unit: game_camera_reset_mode_to_default | GameCameraResetModeToDefault */
#include "sf3/recovered.h"

void GameCameraResetModeToDefault(uint8_t *camera, unsigned char flag)
{
    extern void GameCameraSetMode(uint8_t *, int, int, int, int, int *, int *, int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    int i;
    while (*(uint8_t **)(camera + 5356)) {
        int *entry = **(int ***)(camera + 5356);
        GameCameraSetMode(camera, entry[0], 0, 0, 0, entry + 1, entry, 0, flag);
    }
    for (i = 1; i < 18; i++) {
        if (iBitArrayTest(i, (uint32_t *)(camera + 316)))
            GameCameraSetMode(camera, i, 0, 0, 0, 0, 0, 0, flag);
    }
}

/* SF3 unit: i_game_camera_mode_init | iGameCameraModeInit */
#include "sf3/recovered.h"

/* iGameCameraModeInit: SYPHON.MAP name (SF2 positional, same 8-byte size). Default camera-mode init hook: always succeeds. */
int32_t iGameCameraModeInit(void)
{
    return 1;
}
/* SF3 unit: game_camera_update_lead_and_watch_offsets | GameCameraUpdateLeadAndWatchOffsets */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80033700 (988 bytes). GameCameraUpdateLeadAndWatchOffsets: SF2 prototype SYPHON.MAP name (0x80032894,
 * unique best opcode-shape twin, ratio 0.945). Port of SF2 GameCameraUpdateLeadAndWatchOffsets (zm2283145/Syphon-
 * Filter-2-Decomp-Project branch claude/sf2-match-main fc8ad8e, src/recovered/sf2_claude_main_r11.c, SF2 0x80032C38,
 * 900 bytes) plus one SF3 statement: after the ledge/rider adjustments the offset y is lowered by 64 when the object's
 * tagged bit 36 is set (if (BIT_TEST(st->+16, 36)) off.y -= 64;). for the camera's tracked objects (switch over slot 0
 * = +220, slot 1 = +224; the loop runs one slot) whose frame is the lead or watch gobj: fetches the mode's default
 * lead or watch offset and, outside modes 8-10, without the object's tagged bit 36 and when not riding a type-1
 * vehicle, raises it near ledges (105 - (y - ledge) when the gap is under 234, using FriendlyGobjGetReferenceY for
 * vehicle riders) and lowers it by 32 in mode 7 for pad type 2 / tagged bit 20 (mode 15 for slot 0 riders); stores the
 * result into the target's lead (+116) or watch (+256) offset */
void GameCameraUpdateLeadAndWatchOffsets(uint8_t *cam)
{
    #define BIT_TEST(ptr, idx) ({ \
            uint32_t *bits_ = (uint32_t *)(ptr); \
            int32_t index_ = (idx); \
            int32_t word_; \
            uint32_t mask_; \
            uint32_t tag_ = (uint32_t)bits_ & 3; \
            if (tag_) { \
                index_ += tag_ << 3; \
                bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
            } \
            word_ = index_ >> 5; \
            mask_ = 1 << (index_ & 0x1f); \
            (bits_[word_] & mask_) != 0; \
        })
    struct v4 { int32_t x, y, z, w; };
    struct v4 pos;
    struct v4 off;
    int32_t i;
    int32_t d;
    int32_t mode;
    uint8_t *st = 0;
    uint8_t *lead = *(uint8_t **)(*(uint8_t **)(cam + 156) + 0);
    uint8_t *watch = *(uint8_t **)(*(uint8_t **)(cam + 156) + 140);
    uint8_t *frame;
    uint8_t *g;
    uint8_t *p;

    for (i = 0; i < 1; i++) {
        switch (i) {
        case 0:
            st = *(uint8_t **)(cam + 220);
            break;
        case 1:
            st = *(uint8_t **)(cam + 224);
            break;
        }
        if (st == 0)
            continue;
        frame = *(uint8_t **)(*(uint8_t **)(st + 8) + 12);
        if (frame != lead && frame != watch)
            continue;
        if (*(int32_t *)(st + 12) == 0)
            continue;
        if ((uint32_t)(st[38] - 1) >= 2)
            continue;
        if (frame == lead)
            GameCameraModeGetDefaultLeadOffset(cam, *(int32_t *)(cam + 308), &off);
        else
            GameCameraModeGetDefaultWatchOffset(cam, *(int32_t *)(cam + 308), &off);
        mode = *(int32_t *)(cam + 308);
        if (!((uint32_t)(mode - 8) < 2 || mode == 10) && !BIT_TEST(*(uint32_t **)(st + 16), 36) &&
            !(st != 0 && *(uint8_t **)(st + 12) != 0 && (p = *(uint8_t **)(*(uint8_t **)(st + 12) + 352)) != 0 && *p == 1)) {
            g = *(uint8_t **)(st + 12);
            if (*(int32_t *)(g + 260) & 0x400) {
                if (st == 0 || g == 0 || *(uint8_t **)(g + 352) == 0) {
                    int32_t h = *(int16_t *)(*(uint8_t **)(st + 12) + 262);
                    pos.x = *(int32_t *)(frame + 20);
                    pos.y = *(int32_t *)(frame + 24);
                    pos.z = *(int32_t *)(frame + 28);
                    pos.y = -pos.y;
                    d = pos.y - h;
                    if (d < 234)
                        off.y += 105 - d;
                    if (*(int32_t *)(cam + 308) == 7) {
                        uint8_t *pad = *(uint8_t **)(st + 16);
                        if (pad[12] == 2 || BIT_TEST(pad, 20))
                            off.y -= 32;
                    }
                } else {
                    pos.x = *(int32_t *)(frame + 20);
                    pos.y = *(int32_t *)(frame + 24);
                    pos.z = *(int32_t *)(frame + 28);
                    pos.y = -pos.y;
                    d = pos.y - FriendlyGobjGetReferenceY(st, 1);
                    if (i == 0 && *(int32_t *)(cam + 308) == 15)
                        off.y -= 32;
                    else if (d < 234)
                        off.y += 105 - d;
                }
            }
        }
        if (BIT_TEST(*(uint32_t **)(st + 16), 36))
            off.y -= 64;
        if (frame == lead)
            *(struct v4 *)(*(uint8_t **)(cam + 156) + 116) = off;
        else
            *(struct v4 *)(*(uint8_t **)(cam + 156) + 256) = off;
    }
}

/* SF3 unit: i_game_camera_update_target_offset_angle | iGameCameraUpdateTargetOffsetAngle */
#include "sf3/recovered.h"

/* SF3 MAIN 0x80033ADC (748 bytes). iGameCameraUpdateTargetOffsetAngle: SF2 prototype SYPHON.MAP name (0x80032C18,
 * unique best opcode-shape twin, ratio 1.000). Port of SF2 iGameCameraUpdateTargetOffsetAngle (zm2283145/Syphon-
 * Filter-2-Decomp-Project branch claude/sf2-match-main fc8ad8e, src/recovered/sf2_claude_main_r11.c, SF2 0x80032FBC,
 * 748 bytes, all opcodes equal) unchanged apart from the default-vector data symbol (SF3 D_8010C114). angle-offset
 * camtroller target: unless the camera is locked (+308), takes the current mode's default pitch angle and, for a
 * tracked gobj with flag 0x400 (not riding a vehicle of type 1), turns it by the XZ-plane angle of the vector from the
 * camera frame to the target point - aligned along the gobj's wall plane when the gobj is near its ledge height (+262
 * > +266 - 70 and plane y in 2896..3547), or zeroed when the gobj has flag 0x40000; then sets the target angle, an up
 * vector (1, 0, 0) and the mode's target slot (+2592) through CameraSetTarget */
void iGameCameraUpdateTargetOffsetAngle(uint8_t *cam)
{
    struct v4 { int32_t x, y, z, w; };
    struct plane { struct v4 n, p; };
    extern struct v4 D_8010C114;
    struct v4 ang;
    struct v4 up;
    struct v4 dir;
    struct v4 pos;
    struct v4 tpos;
    struct plane pl;
    int32_t roll;
    int32_t angle;
    int32_t top;
    uint8_t *st;
    uint8_t *gobj;
    uint8_t *g;
    uint8_t *frame;
    uint8_t *p;

    st = *(uint8_t **)(cam + 220);
    if (*(int32_t *)(cam + 308) == 0 && st != 0) {
        gobj = *(uint8_t **)(st + 12);
        GameCameraCurrentModeGetDefaultPitchAngle(cam, &ang);
        if (gobj != 0 && (*(int32_t *)(gobj + 260) & 0x400)) {
            dir = D_8010C114;
            g = *(uint8_t **)(st + 12);
            if ((*(int32_t *)(g + 260) & 0x400) && ((p = *(uint8_t **)(g + 352)) == 0 || *p != 1)) {
                frame = **(uint8_t ***)cam;
                pos.x = *(int32_t *)(frame + 20);
                pos.y = *(int32_t *)(frame + 24);
                pos.z = *(int32_t *)(frame + 28);
                pos.y = -pos.y;
                tpos = *(struct v4 *)(*(uint8_t **)(cam + 156) + 4);
                dir.x = tpos.x - pos.x;
                dir.y = tpos.y - pos.y;
                dir.z = tpos.z - pos.z;
                top = *(int16_t *)(gobj + 266);
                pl = *(struct plane *)(*(uint8_t **)(gobj + 344) + 120);
                if (*(int16_t *)(gobj + 262) > top - 70 && (uint32_t)(pl.p.y - 2896) < 652) {
                    GameCameraGetTargetOrientation(cam, &dir, &roll);
                    EGSGeometry_VectorAlignAlongPlane(&dir, &pl.p, &dir);
                } else if (*(int32_t *)(*(uint8_t **)(st + 12) + 340) & 0x40000) {
                    dir.x = 0;
                    dir.y = 0;
                    dir.z = 0;
                }
            }
            if (dir.x != 0 || dir.y != 0 || dir.z != 0) {
                EGSGeometryINT_VectorGetAngleFromXZPlane(&dir, &angle);
                ang.x += angle;
            } else
                ang.x += 0;
        }
        up.x = 1;
        up.y = 0;
        up.z = 0;
        *(struct v4 *)(cam + 176) = ang;
        *(struct v4 *)(cam + 196) = up;
        cam[212] = 0;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 2592, cam + 168);
    }
}

/* SF3 unit: sf3_rotation_ease_update | sf3_rotation_ease_update */
#include "sf3/recovered.h"

/* sf3_rotation_ease_update 0x80037B98 (1020 bytes + 4-byte pad): no SF2/SF1 name; fresh C from the SF3
 * disassembly (copilot round 10). Its only caller is 0x80038648. Eases a 12-bit Euler rotation block at
 * owner+0x1330: steps the goal toward the destination over `steps` frames (wrapping each axis to
 * [-0x800, 0x800]), computes the clamped acceleration toward the goal (which retail leaves unused), then
 * builds a YXZ rotation from the current angles and applies it to the two attached frames at owner+0x1320.
 * Keys: sfWrapSub/sfClamp store through an out pointer, and sfVecStep scales the vector through a pointer
 * parameter (the first element's store is then a non-struct MEM, which retail schedules into the next
 * call's delay slot); sfRot is the same YXZ setup inline as iGameCameraUpdateTargetBasePosition. Field
 * names are guesses. */

typedef struct SfCrVec { int32_t x, y, z, pad; } SfCrVec;
typedef struct SfCrMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfCrMatrix;
typedef struct SfCrRot {
    SfCrVec cur;     /* 0x1330 */
    SfCrVec vel;     /* 0x1340 */
    SfCrVec goal;    /* 0x1350 */
    SfCrVec dest;    /* 0x1360 */
    int32_t steps;   /* 0x1370 */
    int32_t lim;     /* 0x1374 */
    int32_t scale;   /* 0x1378 */
} SfCrRot;
typedef struct SfCrObj { uint8_t pad_0[12]; void *frame; } SfCrObj;
typedef struct SfCrCam { uint8_t pad_0[0x1320]; SfCrObj *obj[2]; uint8_t pad_1328[8]; SfCrRot rot; } SfCrCam;

extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
extern void RotMatrixYXZ();
extern void EGSFrameSetRotationMatrix(void *frame, int32_t a, SfCrMatrix *m);

static inline void sfRot(int32_t *rr, int16_t *mm)
{
    struct { int16_t x, y, z, pad; } sv, t;
    memset(&t, 0, 8);
    t.x = rr[0];
    t.y = rr[1];
    t.z = rr[2];
    sv = t;
    RotMatrixYXZ(&sv, mm);
}

static inline void sfWrapSub(int32_t *out, int32_t from, int32_t to)
{
    *out = (to - from) & 0xFFF;
    if (*out > 0x800) *out -= 0x1000;
}

static inline void sfVecStep(int32_t *v, SfCrRot *r)
{
    v[0] = EGSMathFIXMul(v[0], EGSMathFIXDiv(1, r->steps));
    v[1] = EGSMathFIXMul(v[1], EGSMathFIXDiv(1, r->steps));
    v[2] = EGSMathFIXMul(v[2], EGSMathFIXDiv(1, r->steps));
}

static inline void sfClamp(int32_t *out, int32_t v, int32_t lim)
{
    if (v > lim) *out = lim;
    else if (v < -lim) *out = -lim;
    else *out = v;
}

void sf3_rotation_ease_update(SfCrCam *cam)
{
    SfCrRot *r = &cam->rot;
    int32_t d[4];
    int32_t a[4];
    int32_t s[4];
    SfCrMatrix m;
    int32_t i;

    if (r->lim == 0 || r->scale == 0)
        return;
    if (r->steps != 0) {
        if (r->steps == 1) {
            r->goal = r->dest;
        } else {
            sfWrapSub(&s[0], r->goal.x, r->dest.x);
            sfWrapSub(&s[1], r->goal.y, r->dest.y);
            sfWrapSub(&s[2], r->goal.z, r->dest.z);
            sfVecStep(s, r);
            r->goal.x = (r->goal.x + s[0]) & 0xFFF;
            if (r->goal.x > 0x800) r->goal.x -= 0x1000;
            r->goal.y = (r->goal.y + s[1]) & 0xFFF;
            if (r->goal.y > 0x800) r->goal.y -= 0x1000;
            r->goal.z = (r->goal.z + s[2]) & 0xFFF;
            if (r->goal.z > 0x800) r->goal.z -= 0x1000;
        }
    }
    sfWrapSub(&d[0], r->cur.x, r->goal.x);
    sfWrapSub(&d[1], r->cur.y, r->goal.y);
    sfWrapSub(&d[2], r->cur.z, r->goal.z);
    d[0] *= r->scale;
    d[1] *= r->scale;
    d[2] *= r->scale;
    a[0] = d[0] - r->vel.x;
    a[1] = d[1] - r->vel.y;
    a[2] = d[2] - r->vel.z;
    sfClamp(&a[0], a[0], r->lim);
    sfClamp(&a[1], a[1], r->lim);
    sfClamp(&a[2], a[2], r->lim);
    if (r->steps > 0)
        r->steps--;
    sfRot(&r->cur.x, &m.m[0][0]);
    for (i = 0; i < 2; i++) {
        if (cam->obj[i] != 0)
            EGSFrameSetRotationMatrix(cam->obj[i]->frame, 0, &m);
    }
}

/* SF3 unit: i_game_camera_hard_mode_message_cb | iGameCameraHardModeMessageCB */
#include <stdint.h>

/* iGameCameraHardModeMessageCB (name is a GUESS: SF3-only routine with no SF2 SYPHON.MAP counterpart; its address is
 * stored by a level overlay as a callback). On hard difficulty and for levels below 19 it shows string 0 of the
 * string table as an interface message (time 80). */
void iGameCameraHardModeMessageCB(void)
{
    extern uint8_t gDifficultyHard;
    extern int16_t gSysInfo;
    extern int32_t gStringTable[];
    extern int InterfaceMessage(int, int, int);

    if (gDifficultyHard && gSysInfo < 19)
        InterfaceMessage(0, gStringTable[0], 80);
}
