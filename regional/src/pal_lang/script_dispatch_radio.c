/* Localized PAL version of regional/src/pal/script_dispatch_radio.c. Address notes below refer to that source. */
/* PAL adaptation of src/recovered/script_dispatch_radio.c. Address notes below refer to US. */
#include <stdint.h>

typedef struct {
    uint8_t reserved[16];
    uintptr_t state;
} Actor;

typedef struct {
    uint8_t reserved[12];
    const uint16_t *radioArgs;
} Script;

enum { XA_TIMESTAMP_GP_OFFSET = 0x704 };

extern Actor *gPlayerInfo;
extern volatile uint32_t ssThisXA, ssExecuteTime;
extern int16_t ssRadioXA;
extern volatile uint16_t ssRadioXAData;
extern int16_t ssXAVolume;
extern int32_t ssRadioWait;
extern const Script *ssRadioScript;
extern void PlayerRequestRadio(int xa, int mode, int arg);

#define BIND(value) __asm__ ("" : "=r"(value) : "0"(value))

void sf_func_800B5AF8(void)
{
    uint32_t framePadding[2];
    register int xa __asm__("$4") = ssRadioXA;
    register uint32_t queued __asm__("$8");
    register uintptr_t state __asm__("$5");
    register int bit __asm__("$3");
    register int offset __asm__("$6");
    register uintptr_t aligned __asm__("$7");
    register uint32_t one __asm__("$9");
    register int stopped __asm__("$2") = -1;

    __asm__ ("" : "=m"(framePadding), "=r"(xa), "=r"(stopped)
               : "1"(xa), "2"(stopped));
    queued = xa;
    if (xa == stopped)
        return;
    BIND(queued);
    bit = 11;
    if (!gPlayerInfo) {
        ssRadioXA = -1;
        return;
    }

    state = gPlayerInfo->state;
    BIND(state);
    offset = state & 3;
    aligned = state;
    if (offset) {
        register int advance __asm__("$2") = offset << 3;
        BIND(advance);
        bit = advance + 11;
        BIND(bit);
        advance = -4;
        BIND(advance);
        aligned = state & advance;
    }
    {
        register int index __asm__("$2") = bit >> 5;
        BIND(index);
        bit &= 31;
        BIND(bit);
        one = 1;
        BIND(one);
        index = ((const uint32_t *)aligned)[index];
        bit = one << bit;
        BIND(bit);
        if (index & bit)
            goto deferred;
    }
    if (((const uint8_t *)state)[12] == 8)
        goto deferred;

    bit = 13;
    if (offset) {
        register int advance __asm__("$2") = offset << 3;
        BIND(advance);
        bit = advance + 13;
        BIND(bit);
        advance = -4;
        BIND(advance);
        state &= advance;
    }
    {
        register int index __asm__("$2") = bit >> 5;
        BIND(index);
        bit &= 31;
        BIND(bit);
        index = ((const uint32_t *)state)[index];
        bit = one << bit;
        BIND(bit);
        if (index & bit)
            goto deferred;
    }

    {
        register uintptr_t gp __asm__("$28");
        register uint32_t time __asm__("$2");
        /* An explicit GP offset preserves the retail load delay before the store. */
        __asm__ ("" : "=r"(gp));
        time = ssExecuteTime;
        *(volatile uint32_t *)(gp + XA_TIMESTAMP_GP_OFFSET) = time;
    }
    {
        register int mode __asm__("$5");
        register uint32_t data __asm__("$2") = ssRadioXAData;
        register unsigned sound __asm__("$3");
        register int arg __asm__("$6");
        __asm__ ("" : "=r"(data) : "0"(data) : "memory");
        ssThisXA = xa;
        __asm__ ("" : "=r"(data) : "0"(data) : "memory");
        data <<= 16;
        BIND(data);
        mode = (int32_t)data >> 16;
        BIND(mode);
        data = queued & 0x1000;
        __asm__ ("" : "=r"(queued), "=r"(data) : "0"(queued), "1"(data));
        sound = queued & 255;
        if (data) {
            register const uint16_t *table __asm__("$2") = ssRadioScript->radioArgs;
            __asm__ ("" : "=r"(sound), "=r"(table) : "0"(sound), "1"(table));
            sound <<= 1;
            BIND(sound);
            sound += (uint32_t)table;
            BIND(sound);
            arg = *(const uint16_t *)sound;
            __asm__ ("" : : "r"(arg));
            goto play;
        }
        {
            register int zero __asm__("$0");
            __asm__ ("" : "=r"(zero));
            arg = zero;
        }
        BIND(arg);
    play:
        PlayerRequestRadio(xa, mode, arg);
    }
    ssXAVolume = 80;
    ssRadioXA = -1;
    ssRadioWait = 0;
    return;

deferred:
    ssRadioWait++;
}
