/* SF3 unit: script_dispatch_radio | sf_func_800B5AF8 */
#include "sf3/main_names.h"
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

void ScriptDispatchQueuedRadio(void)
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

/* SF3 unit: subtitle_internal | iSubtitle */
/* PAL French/German/Italian/Spanish builds: the same routine as src/recovered/subtitle_internal.c
 * with a 128-byte line buffer (US/PAL-E: 100) for the longer localised subtitles. */
#include "sf3/recovered.h"

/* ssSubtitleString is the SF2 prototype SYPHON.MAP name; ssSubtitlePacket is a guess. */
extern int32_t ssSubtitleString;
extern uint8_t ssSubtitlePacket[];

void Subtitle(void);
void SubtitleContinue(void);
int32_t TextAddString(int32_t window, char *text, uint32_t frames, uint32_t flags);
uint32_t TextIsStringShowing(uint32_t id);
void TextShowStringNow(uint32_t id);
void TextSetStringIntensity(uint32_t id, uint8_t red, uint8_t green, uint8_t blue);

void iSubtitle(uint8_t *text, uint32_t frames)
{
    char line[128];
    char *out;
    int32_t delay;
    int32_t i;
    uint8_t c;
    uint8_t end;
    int32_t window;

    out = line;
    delay = 0;
    if (frames) {
        EGSDisplayQueueInterrupt((SfAddress)Subtitle, 0, 0);
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0);
    }
    for (i = 0; i < 128; i++, text++, out++) {
        c = *text;
        if (c == 0) {
            goto terminate;
        }
        if (c == '/') {
            for (;;) {
                text++;
                c = *text;
                if (c >= '0' && c <= '9') {
                    delay = (c - '0') + delay * 10;
                    continue;
                }
                end = c;
                if (end == 0) {
                    break;
                }
                if (end == '/') {
                    break;
                }
            }
            EGSDisplayQueueInterrupt((SfAddress)Subtitle, 0, 0x7fffffff);
            if (delay != 0 && delay < 666) {
                EGSDisplayQueueInterrupt(line[0] ? (SfAddress)Subtitle : (SfAddress)SubtitleContinue,
                                         delay, end ? (uint32_t)text : 0);
            }
terminate:
            *out = 0;
            break;
        }
        *out = c;
    }    window = TextAddWindow(-100, 42, 200, 32);
    if (TextIsStringShowing(ssSubtitleString)) {
        TextRemoveWindowNow(window);
    }
    if (line[0]) {
        TextSetWindowJustification(window, 0);
        TextSetWindowBackground(window, ssSubtitlePacket);
        EGSDisplayBuildPoly4FTrans(ssSubtitlePacket, 0x281814, 0, 0, 0, 0, 2);
        ssSubtitleString = TextAddString(window, line, frames ? frames : 120, 0);
        TextSetStringIntensity(ssSubtitleString, 255, 255, 0);
        TextShowStringNow(ssSubtitleString);
    } else {
        ssSubtitleString = -1;
    }
}



