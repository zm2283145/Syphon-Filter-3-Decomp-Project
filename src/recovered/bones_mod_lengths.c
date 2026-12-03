#include "sf3/script.h"

/* SF2 prototype SYPHON.MAP names (BonesMod* sequence). The "applies to a player or to a gobj with
 * state bit 30" test is an inline helper returning uint8_t: the narrow return type gives retail's copy
 * of the result into v0 before the test. gPlayer2Info (second player record) and the helper name are guesses. */
extern SfAddress gPlayer2Info;

static inline uint8_t iBonesModApplies(SfAddress gobj)
{
    uint32_t result = 0;

    if (gobj == gPlayerInfo || gobj == gPlayer2Info
        || iBitArrayTest(30, *(uint32_t **)(uintptr_t)(gobj + 0x10u))) {
        result = 1;
    }
    return result;
}
void iGameSysGobjForceFemaleSkeletonHackStep1(SfAddress gobj);
void iShrinkPlayerWhenCrawling(SfAddress gobj);

void BonesModLengths(SfAddress gobj)
{
    if (iBonesModApplies(gobj)) {
        iGameSysGobjForceFemaleSkeletonHackStep1(gobj);
        iShrinkPlayerWhenCrawling(gobj);
    }
}