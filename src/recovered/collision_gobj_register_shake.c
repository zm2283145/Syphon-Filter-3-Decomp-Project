#include "sf3/recovered.h"

/* CollisionGobjRegisterShake: name and callee names from the SF2 prototype SYPHON.MAP (same 600-byte size and call sequence as SF2 0x8009005C); turns a collision force above a threshold into a camera shake scaled by sqrt(mass), for the player camera(s). */

/* Name and callee names from the SF2 prototype SYPHON.MAP (same 600-byte size and call sequence as SF2 0x8009005C). */
typedef struct SfShakeVector {
    int32_t vx, vy, vz, pad;
} SfShakeVector;

extern uint8_t *gPlayerGobj1[] __asm__("gPlayerInfo");
extern uint8_t *gPlayerGobj2[] __asm__("gPlayerInfo+0x594");
extern uint8_t *gPlayerCamera1[] __asm__("gPlayerInfo+0xF8");
extern uint8_t *gPlayerCamera2[] __asm__("gPlayerInfo+0x68C");
extern uint8_t gMultiPlayerFlag_far[];
extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
extern int32_t SquareRoot12(int32_t value);
extern void GameCameraShakeStart(uint8_t *camera, int32_t a, int32_t b, int32_t c, SfShakeVector *shake,
                                 uint8_t *source, int32_t d);

void CollisionGobjRegisterShake(uint8_t *gobj, int32_t *force, int32_t threshold)
{
    int32_t modulus[2];
    SfShakeVector shake;
    int32_t scale;

    EGSMath_VectorModulus(force, modulus);
    if (threshold < modulus[0]) {
        scale = *(int32_t *)(*(uint8_t **)(gobj + 0x0c) + 0x120);
        if (scale < 0)
            scale = 4096;
        scale = SquareRoot12(scale * 10);
        shake.vx = scale * (abs(force[0]) / 4096) / 4096;
        shake.vy = scale * (abs(force[1]) / 4096) / 4096;
        shake.vz = scale * (abs(force[2]) / 4096) / 4096;
        if (gobj == gPlayerGobj1[0] || gobj == gPlayerGobj2[0]) {
            shake.vx = EGSMathFIXMul(shake.vx, 409);
            shake.vy = EGSMathFIXMul(shake.vy, 409);
            shake.vz = EGSMathFIXMul(shake.vz, 409);
            GameCameraShakeStart(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF8), 0, 2, 2, &shake, 0, 0);
        } else {
            shake.vx = EGSMathFIXMul(shake.vx, 82);
            shake.vy = EGSMathFIXMul(shake.vy, 82);
            shake.vz = EGSMathFIXMul(shake.vz, 82);
            GameCameraShakeStart(gPlayerCamera1[0], 0, 5, 1, &shake, *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c), 0);
            if (gMultiPlayerFlag_far[0])
                GameCameraShakeStart(gPlayerCamera2[0], 0, 5, 1, &shake, *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c), 0);
        }
    }
}