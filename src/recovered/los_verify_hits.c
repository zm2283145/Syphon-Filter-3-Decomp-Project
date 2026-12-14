#include "sf3/recovered.h"

/* iLOSVerifyHits: name is a GUESS - SF3 split the back half of SYPHON.MAP LOSVerifyHits (SF2 0x8009AC94, 492 bytes) into this helper, called from LOSVerifyHits; the SF3 body adds a material penetration test. Walks the sorted LOS hits, marks blocking/penetrable hits and collects up to 7 type-2 hits within losMaxDistance+20. Global names losTestHit/losBlocker/losSortedCount/losHitsSorted follow the SF2 MAP by layout; losSourceGobj (the LOS source gobj, los->0xA0), losSourceWeapon (weapon index of the source), losMaterialLimit, losMaterialStrength, losResultCount, losResultHits, losResultGobjs are GUESSES. Material compare through int locals keeps the signed slt. */

typedef struct SfLosVHit {
    uint32_t flags;
    uint32_t distance;
    int32_t type;
    uint8_t pad_0c[0x3C];
    uint8_t *gobj;
    uint16_t *face;
} SfLosVHit;

extern uint32_t losSortedCount;
extern SfLosVHit *losTestHit;
extern SfLosVHit *losBlocker;
extern SfLosVHit *losHitsSorted[];
extern int32_t losSourceWeapon;
extern uint8_t losMaterialLimit[] __asm__("D_80116D50");
extern uint8_t losMaterialStrength[] __asm__("D_80116D78");
extern int16_t losMaxDistance __asm__("losEndPointZ");
extern uint8_t *losSourceGobj;
extern uint32_t losResultCount;
extern SfLosVHit *losResultHits[];
extern SfAddress losResultGobjs[];


void iLOSVerifyHits(void)
{

    uint32_t i;

    losTestHit = 0;
    for (i = 0; i < losSortedCount; i++) {
        SfLosVHit *hit = losHitsSorted[i];
        int32_t type = hit->type;

        hit->flags = 0;
        if (type == 0) {
            uint16_t *face = hit->face;
            int32_t mat = face[1] & 0x1F;
            int32_t limit, strength;
            hit->flags = 0x402;
            if (losSourceGobj && (limit = losMaterialLimit[losSourceWeapon], strength = losMaterialStrength[mat], limit >= strength)) {
                hit->type = -1;
                hit->flags = 1;
                if (face[1] & 0x20) {
                    hit->flags = 17;
                }
                if (losTestHit == 0) {
                    hit->flags |= 0x100;
                    losTestHit = hit;
                }
                continue;
            }
        }
        if (type == 666) {
            continue;
        }
        if (hit->distance > (uint32_t)losMaxDistance || type != 2) {
            uint32_t flags = hit->flags;
            losBlocker = hit;
            hit->flags = flags | 0x400;
            if (losTestHit == 0) {
                hit->flags = flags | 0x500;
                losTestHit = hit;
            }
            if (type == 1) {
                hit->flags |= 8;
            }
            return;
        }
        if (hit->distance < (uint32_t)(losMaxDistance + 20) && hit->type == 2) {
            int32_t id = hit ? (*(uint16_t *)(hit->gobj + 20) & 0x3FF) : -1;
            if (losResultCount >= 7) {
                return;
            }
            losResultHits[losResultCount] = hit;
            losResultGobjs[losResultCount] = gGobjArray[id];
            losResultCount++;
            hit->flags |= 4;
        }
    }
}
