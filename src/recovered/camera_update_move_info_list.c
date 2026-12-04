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

