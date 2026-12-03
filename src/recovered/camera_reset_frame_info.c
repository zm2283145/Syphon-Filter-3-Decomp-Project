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