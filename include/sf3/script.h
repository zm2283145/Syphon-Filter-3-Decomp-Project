#ifndef SF3_SCRIPT_H
#define SF3_SCRIPT_H

#include "sf3/recovered.h"

/* Script-system views. Global names come from the SF2 prototype SYPHON.MAP
 * counterparts; structure field names are authored descriptions. */
typedef struct SfScriptView {
    uint8_t pad_00[12];
    uint16_t *vars_0c;
    int16_t *timers_10;
} SfScriptView;

extern SfScriptView *ssLevelScript;
extern SfScriptView *ssCurrentScript;
void PushScriptState(SfScriptView *script, uint32_t event);

static inline uint16_t ssVarGet(uint16_t var)
{
    SfScriptView *script;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return script->vars_0c[(uint8_t)var];
}

static inline void ssVarSetValue(uint16_t var, uint16_t value)
{
    SfScriptView *script;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    script->vars_0c[(uint8_t)var] = value;
}

static inline void ssVarAddValue(uint16_t var, uint16_t value)
{
    SfScriptView *script;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    script->vars_0c[(uint8_t)var] += value;
}

static inline void ssVarSubValue(uint16_t var, uint16_t value)
{
    SfScriptView *script;

    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    script->vars_0c[(uint8_t)var] -= value;
}

#define SS_GOBJ(index) (gGobjArray[(int16_t)(index)])
#define SS_GOBJ_HITPOINTS(index) \
    (*(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(SS_GOBJ(index) + 0x18u) + 8u))

#define SS_GOBJ_FIELD(index, offset) \
    (*(SfAddress *)(uintptr_t)(SS_GOBJ(index) + (offset)))

/* NPC AI flag words at gobj+0x1c. Bit names are authored guesses. */
typedef struct SfNpcAiFlagsView {
    unsigned int flags_00_0 : 17;
    unsigned int stopped : 1;
    unsigned int flags_00_18 : 5;
    unsigned int moving : 1;
    unsigned int flags_00_24 : 6;
    unsigned int walking : 1;
    unsigned int running : 1;
    unsigned int head_shot : 1;
    unsigned int flags_04_1 : 2;
    unsigned int cover_fire : 1;
    unsigned int miss_fire : 1;
    unsigned int flags_04_5 : 11;
    unsigned int cop : 1;
    unsigned int flags_04_17 : 2;
    unsigned int head_aiming : 1;
    unsigned int flags_04_20 : 4;
    unsigned int blind : 1;
    unsigned int flags_04_25 : 1;
    unsigned int report : 1;
    unsigned int flags_04_27 : 1;
    unsigned int clueless_aiming : 1;
    unsigned int flags_04_29 : 3;
    uint32_t word_08;
    unsigned int flags_0c_0 : 6;
    unsigned int hit_probability : 2;
    unsigned int flags_0c_8 : 24;
    int16_t head_aiming_target_10;
} SfNpcAiFlagsView;
#define SS_NPC_AI(index) ((SfNpcAiFlagsView *)(uintptr_t)SS_GOBJ_FIELD(index, 0x1cu))

/* gPlayerInfo is the SF2 prototype SYPHON.MAP name of the counterpart global. */
extern SfAddress gPlayerInfo;

/* Tagged bit array: the low two pointer bits bias the bit index by tag*8.
 * Helper name is a guess; retail code is consistent with an inline. */
static inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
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
#endif
