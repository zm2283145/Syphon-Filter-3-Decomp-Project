#include "sf3/recovered.h"

/* iCollisionSendMessages (SYPHON.MAP name by position, SF2 prototype 0x800B25E0 with the same references) */

/* iCollisionSendMessages (SYPHON.MAP name by position: SF2 prototype 0x800B25E0 between iCollisionAddFaceToList and
 * iCollisionGobjGetCurrentMoveDir, same references - gGobjArray, gameObjectsInfo, EGSMathFIXMul, SysPostMessage,
 * the +-0xB4F000 facing limits). For each touched face (count at *count) whose owner id (face->info halfword +0x12,
 * bits 4..13, minus 1) is valid, flagged (bit 14 of the same word) and whose face flag +0xA4 bit 0 is set, posts a
 * collision message 24/4 (gobj id, owner id, hit side) once per run of faces with the same owner: humans (type 1/2)
 * get the side from the facing/normal dot product (1 back, 2 side, 3 front), type 7 objects only when moving into
 * the face, objects whose info type byte +0x2A is 43 never. Local names are authored. */

typedef struct { int32_t vx, vy, vz, pad; } SfMsgVector;


static inline uint8_t iBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

void iCollisionSendMessages(uint8_t **faces, int32_t *count, uint8_t *gobj)
{
    SfMsgVector facing;
    int32_t dot[2];
    SfMsgVector vel;
    int32_t dot2[2];
    uint8_t *face;
    uint8_t *info;
    uint8_t *obj;
    int16_t *m;
    int32_t i;
    int32_t id;
    int32_t prev;
    int32_t side;
    uint8_t ok;
    uint8_t sent;

    prev = -1;
    sent = 0;
    for (i = 0; i < *count; i++) {
        face = faces[i];
        info = *(uint8_t **)(face + 0x90);
        id = ((uint32_t)(*(uint16_t *)(info + 0x12) << 18) >> 22) - 1;
        if (id != prev) sent = 0;
        if (id >= 0 && !sent && iBitArrayTest((uint32_t *)(info + 0x12), 14) && (*(uint32_t *)(face + 0xA4) & 1)) {
            obj = (uint8_t *)gGobjArray[id];
            ok = 1;
            side = 1;
            if ((uint8_t)(obj[0x26] - 1) < 2) {
                m = *(int16_t **)(*(uint8_t **)(obj + 8) + 0xC);
                facing.vx = m[2];
                facing.vy = m[5];
                facing.vz = m[8];
                facing.vy = -facing.vy;
                {
                    int32_t *d_ = dot;
                    *d_ = facing.vx * *(int32_t *)(face + 0x44) + facing.vy * *(int32_t *)(face + 0x48) +
                          facing.vz * *(int32_t *)(face + 0x4C);
                }
                if (dot[0] > 0xB4EFFF) {
                    side = 1;
                } else if (dot[0] >= -0xB4F000) {
                    side = 2;
                } else {
                    side = 3;
                }
            } else if (obj[0x26] == 7) {
                vel = *(SfMsgVector *)(*(uint8_t **)(obj + 0xC) + 0x20);
                {
                    int32_t *d_ = dot2;
                    *d_ = EGSMathFIXMul(vel.vx, *(int32_t *)(face + 0x44)) + EGSMathFIXMul(vel.vy, *(int32_t *)(face + 0x48)) +
                          EGSMathFIXMul(vel.vz, *(int32_t *)(face + 0x4C));
                }
                if (dot2[0] <= 0x10000) ok = 0;
            } else {
                if (gameObjectsInfo[id * 76 + 0x2A] == 43) ok = 0;
            }
            if (ok) {
                SysPostMessage(24, 4, *(int16_t *)(gobj + 2), id, side, 0, 0, 0);
                sent = 1;
            }
        }
        prev = id;
    }
}