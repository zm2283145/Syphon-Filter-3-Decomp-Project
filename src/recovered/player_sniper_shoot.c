/* PlayerSniperShoot: name is a GUESS (SF3 routine after the 0x8003FC28 callback, which is named
 * iPlayerSniperShotCB here as a guess); copies the sniper target into the shot record and queues the callback. */
#include <stdint.h>
typedef struct { int32_t vx, vy, vz, pad; } VECTOR_;
extern VECTOR_ *SniperGetTarget(uint8_t *sniper, int32_t *hit);
extern void iPlayerSniperShotCB();
extern void EGSDisplayQueueInterrupt(void (*fn)(), int a, void *b);

void PlayerSniperShoot(uint8_t *sniper)
{
    uint8_t *obj = *(uint8_t **)(sniper + 32);
    uint8_t *link = obj + 4;
    int32_t hit;

    if (!(*(int32_t *)(obj + 52) & 0x10)) {
        *(VECTOR_ *)(obj + 32) = *SniperGetTarget(sniper, &hit);
        obj[53] = 8;
        EGSDisplayQueueInterrupt(iPlayerSniperShotCB, 1, link);
    }
}

