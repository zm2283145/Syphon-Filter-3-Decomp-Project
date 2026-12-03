#include "sf3/recovered.h"

extern SfAddress mNPCCombatModeCallback;

SfAddress NPCCombatModeCallback(SfAddress callback)
{
    SfAddress previous = mNPCCombatModeCallback;

    mNPCCombatModeCallback = callback;
    return previous;
}
