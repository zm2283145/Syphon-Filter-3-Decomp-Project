/* SF3 unit: ss_nearest_chain | ssNearestChainObjectWithin */
#include "sf3/recovered.h"

/* Names are GUESSES (see file comment). */

/* Guessed names (SF3-only script helpers after ObjectIDGetFuzzyXZDistance; no SF2 counterpart):
   ssNearestChainObjectUpdate 0x800B5924 finds the object of an object-info chain (next link at +0x30) nearest to
   player 1 and records it in ssNearestChainValid/Id/Distance (gp 0x8012205E/0x80122060/0x80122064; the previous id
   goes to ssNearestChainPrevId 0x80122062). ssNearestChainObjectWithin returns whether a recorded nearest object
   exists and the given distance reaches it. The empty routine after it (0x800B5AF0, jr ra; nop) is not credited:
   8-byte stubs fail the unique-identity rule. Compiled with gcc-2.7.2-psx. */

extern uint8_t ssNearestChainValid;
extern int16_t ssNearestChainDistance;
extern void ssNearestChainObjectUpdate(uint16_t id);

int32_t ssNearestChainObjectWithin(uint16_t id, uint32_t distance)
{
    int32_t result;

    ssNearestChainObjectUpdate(id);
    result = 0;
    if (ssNearestChainValid)
        result = !(distance < ssNearestChainDistance);
    return result;
}

