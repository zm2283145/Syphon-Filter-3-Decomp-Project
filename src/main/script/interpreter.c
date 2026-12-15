/* SF3 unit: script_dispatch_radio | sf_func_800B5AF8 */
#include "sf3/main_names.h"
#include <stdint.h>

typedef struct {
    uint8_t reserved[16];
    uintptr_t state;
} Actor;

typedef struct {
    uint8_t reserved[12];
    const uint16_t *radioArgs;
} Script;

enum { XA_TIMESTAMP_GP_OFFSET = 0x718 };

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

/* SF3 unit: script_push_state | PushScriptState */
#include "sf3/script.h"

extern int32_t ssScriptStackDepth;
extern uint16_t ssCurrentEvent;
extern uint16_t ssEventStack[];
extern SfScriptView *ssScriptStack[];

void PushScriptState(SfScriptView *script, uint32_t event)
{
    int32_t depth = ssScriptStackDepth;
    SfScriptView *previous = ssCurrentScript;
    uint16_t previousEvent = ssCurrentEvent;
#ifdef SF_PS1_MATCHING
    register uint32_t scriptOffset __asm__("$4");
    register uint32_t eventOffset __asm__("$5");
#endif

    ssCurrentScript = script;
#ifdef SF_PS1_MATCHING
    scriptOffset = depth * sizeof(*ssScriptStack);
    eventOffset = depth * sizeof(*ssEventStack);
    /* Preserve the native stack-index registers without emitting instructions. */
    __asm__("" : : "r"(scriptOffset), "r"(eventOffset));
    *(uint16_t *)((uint8_t *)ssEventStack + eventOffset) = previousEvent;
    ssScriptStackDepth = depth + 1;
    *(SfScriptView **)((uint8_t *)ssScriptStack + scriptOffset) = previous;
#else
    ssEventStack[depth] = previousEvent;
    ssScriptStackDepth = depth + 1;
    ssScriptStack[depth] = previous;
#endif
    if ((uint16_t)event != 11)
        ssCurrentEvent = event;
}

/* SF3 unit: script_pop_state | PopScriptState */
#include "sf3/script.h"

/* Global names from the SF2 prototype SYPHON.MAP counterparts. */
extern int32_t ssScriptStackDepth;
extern uint16_t ssCurrentEvent;
extern uint16_t ssEventStack[];
extern SfScriptView *ssScriptStack[];
void PopScriptState(void)
{
 int32_t d = ssScriptStackDepth - 1; *(volatile int32_t*)&ssScriptStackDepth = d; *(volatile int32_t*)&ssScriptStackDepth = d;
 ssCurrentScript = ssScriptStack[d];
 ssCurrentEvent = ssEventStack[d];
}


/* SF3 unit: script_evaluate_if | ssEvaluateIf */
#include "sf3/script.h"

/* SF2 SYPHON.MAP names ssEvaluateIf between PopScriptState and SubtitleContinue. */

typedef struct SfCondEntry {
    uint8_t (*func_00)(uint32_t arg, uint32_t param);
    int16_t pad_04;
    int16_t param_06;
} SfCondEntry;

extern SfCondEntry ssCondArray[];

#define SS_RESOLVE_VAR(v) \
    if ((v) & 0x2000) { \
        SfScriptView *script_; \
        if ((v) & 0x8000) { \
            script_ = ssLevelScript; \
        } else { \
            script_ = ssCurrentScript; \
        } \
        (v) = script_->vars_0c[(v) & 0xff]; \
    }

/* A statement macro preserves the retail compiler's saved registers at both calls. */
#define SS_EVAL_ARG(value) do { result = cond->func_00((value), param); } while (0)

uint8_t ssEvaluateIf(uint16_t *pc)
{
    uint8_t result = 0;
    uint32_t param;

    for (;;) {
        uint32_t arg;
        uint32_t op;
        uint32_t flags;
        uint8_t isAnd;
        uint8_t isOr;
        uint32_t cmd;
        SfCondEntry *cond;

        param = 0;
        arg = pc[1];
        op = pc[0];
        pc += 2;
        flags = op << 16;
        isAnd = (flags >> 22) & 1;
        isOr = (flags >> 21) & 1;
        cmd = op >> 8;
        if (isOr && result)
            return 1;
        if (isAnd && !result)
            return 0;
        if (!(cmd & 0x80) || cmd >= 249)
            break;
        cond = &ssCondArray[cmd & 0x3f];
        if (cond->param_06 != 255)
            param = *pc++;
        SS_RESOLVE_VAR(param);
        if (flags & 0xC0000) {
            uint32_t any = flags & 0x40000;
            uint32_t base;
            uint32_t count;
            uint32_t i;

            SS_RESOLVE_VAR(arg);
            base = arg & 0xff;
            result = 0;
            count = (arg >> 8) & 0x7f;
            for (i = 0; i < count; i++) {
                SS_EVAL_ARG(ssCurrentScript->vars_0c[base++]);
                if (result) {
                    if (any)
                        break;
                } else if (!any) {
                    break;
                }
            }
        } else {
            SS_RESOLVE_VAR(arg);
            SS_EVAL_ARG(arg);
        }
        if (flags & 0x800000)
            result = !result;
    }
    return result;
}

/* SF3 unit: subtitle_continue | SubtitleContinue */
#include "sf3/recovered.h"

/* ssSubtitleXAPlaying, ssSubtitleText, ssSubtitleFrames and ssThisXA are SF2
 * prototype SYPHON.MAP counterpart names; ssSubtitleBuffer is a guess. */
extern int32_t ssSubtitleXAPlaying;
extern char *ssSubtitleText;
extern uint32_t ssSubtitleFrames;
extern uint32_t ssThisXA;
extern char ssSubtitleBuffer[];

void iSubtitle(char *text, uint32_t frames);
char *strcpy(char *dest, const char *src);
void SubtitleContinue(char *text)
{
    if (ssSubtitleXAPlaying != -1 && text != NULL) {
        iSubtitle(text + 1, 80);
    }
}

/* SF3 unit: subtitle | Subtitle */
#include "sf3/recovered.h"

/* ssSubtitleXAPlaying, ssSubtitleText, ssSubtitleFrames and ssThisXA are SF2
 * prototype SYPHON.MAP counterpart names; ssSubtitleBuffer is a guess. */
extern int32_t ssSubtitleXAPlaying;
extern char *ssSubtitleText;
extern uint32_t ssSubtitleFrames;
extern uint32_t ssThisXA;
extern char ssSubtitleBuffer[];

void iSubtitle(char *text, uint32_t frames);
char *strcpy(char *dest, const char *src);
void Subtitle(char *text)
{
    if (ssSubtitleXAPlaying != -1) {
        if (text != NULL && text[1] != 0) {
            iSubtitle(text + 1, 0);
        } else if (ssSubtitleXAPlaying == -2) {
            ssSubtitleXAPlaying = -1;
        }
    }
}

/* SF3 unit: subtitle_internal | iSubtitle */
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
    char line[100];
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
    for (i = 0; i < 100; i++, text++, out++) {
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



/* SF3 unit: subtitle_xa_start | SubtitleXAStart */
#include "sf3/recovered.h"

/* ssSubtitleXAPlaying, ssSubtitleText, ssSubtitleFrames and ssThisXA are SF2
 * prototype SYPHON.MAP counterpart names; ssSubtitleBuffer is a guess. */
extern int32_t ssSubtitleXAPlaying;
extern char *ssSubtitleText;
extern uint32_t ssSubtitleFrames;
extern uint32_t ssThisXA;
extern char ssSubtitleBuffer[];

void iSubtitle(char *text, uint32_t frames);
char *strcpy(char *dest, const char *src);
void SubtitleXAStart(int16_t xa)
{
    ssSubtitleXAPlaying = xa;
    if (ssSubtitleText != NULL && xa == ssThisXA) {
        strcpy(ssSubtitleBuffer, ssSubtitleText);
        ssSubtitleText = NULL;
        iSubtitle(ssSubtitleBuffer, ssSubtitleFrames);
    }
}

/* SF3 unit: script_block_execute | ssBlockExecute */
#include "sf3/script.h"

/* ssBlockExecute dispatches script commands and expands multi-object targets.
 * The function and command-table names follow the SF2 prototype SYPHON.MAP. */
typedef struct SfCmdEntry {
    void (*func_00)(uint32_t target, uint16_t arg);
    int16_t target_04;
    int16_t arg_06;
} SfCmdEntry;

extern SfCmdEntry ssCmdArray[];
extern int32_t ssThis;
extern uint32_t ssExecuteTime;
extern int32_t gLevelGameObjCount_far[] __asm__("gLevelGameObjCount");
extern SfAddress *gGobjArray_far[] __asm__("gGobjArray");
extern uint32_t InterfaceMessage(uint32_t a, SfAddress message, uint32_t c);
extern void SubtitleRequest(char *text, uint32_t frames, uint8_t withXA);
extern uint8_t ssEvaluateIf(uint16_t *pc);
extern void ssDo(void);
struct SfScriptRunView;
extern void iScriptEvent(struct SfScriptRunView *script, uint32_t event, int32_t arg);
extern int32_t npcGetActive(int32_t start, int32_t kind);
extern int32_t NPCGetGeneratorIndex(int32_t npc);

#define SS_RESOLVE_VAR(v) \
    if ((v) & 0x2000) { \
        SfScriptView *script_; \
        if ((v) & 0x8000) { \
            script_ = ssLevelScript; \
        } else { \
            script_ = ssCurrentScript; \
        } \
        (v) = script_->vars_0c[(v) & 0xff]; \
    }

void ssBlockExecute(uint16_t *pc)
{
    for (;;) {
        uint16_t op = *pc;
        uint32_t kind;
        uint32_t cmd;

        kind = ((uint32_t)op << 16) & 0xFF000000;
        cmd = op >> 8;
        if (((uint32_t)op << 16) == 0xFF000000)
            return;
        if (kind == 0xFD000000) {
            pc += op & 0xff;
        } else if (kind == 0xFC000000) {
            InterfaceMessage(0, (SfAddress)(uintptr_t)(pc + 1), 0);
            pc += op & 0xff;
        } else if (kind == 0xF9000000) {
            SubtitleRequest((char *)(pc + 1), 80, 1);
            pc += op & 0xff;
        } else if (kind == 0xFA000000) {
            SubtitleRequest((char *)(pc + 1), 80, 0);
            pc += op & 0xff;
        } else if (kind == 0xFE000000) {
            if (ssEvaluateIf(pc + 2))
                pc += pc[1];
            else
                pc += op & 0xff;
        } else {
            SfCmdEntry *entry = &ssCmdArray[cmd & 0x7f];
            uint8_t multi = entry->target_04 == 0;
            int32_t argType = entry->arg_06;
            uint8_t imm = 0;
            int32_t target;
            uint16_t arg;

            if (op & 0x80) {
                target = op & 0x7f;
                imm = 1;
            } else {
                target = pc[1];
                pc++;
            }
            if (argType == 255) {
                arg = 0;
            } else {
                if (imm || !(op & 0x40)) {
                    arg = pc[1];
                    pc++;
                } else {
                    arg = op & 0x3f;
                }
                if (argType == 254 || argType == 0) {
                    if (arg & 0x2000) {
                        SS_RESOLVE_VAR(arg);
                    } else if (arg == 0x1FFF) {
                        arg = ssThis;
                    }
                }
            }
            if (entry->target_04 == 254 || multi) {
                SS_RESOLVE_VAR(target);
            }
            if ((void (*)(void))entry->func_00 == ssDo) {
                iScriptEvent((struct SfScriptRunView *)ssCurrentScript, 11, target);
            } else if (multi) {
                if (target == 0x1FFF) {
                    entry->func_00((uint16_t)ssThis, arg);
                } else if (target == 0x1FFE) {
                    int32_t i;

                    for (i = 0; i < gLevelGameObjCount_far[0]; i++) {
                        if (*(uint8_t *)(uintptr_t)(gGobjArray_far[0][i] + 38) == 2)
                            entry->func_00((uint16_t)i, arg);
                    }
                } else if (target & 0x4000) {
                    int32_t npc;

                    target &= 0xff;
                    for (npc = npcGetActive(0, 5); npc >= 0; npc = npcGetActive(-1, 5)) {
                        if ((**(uint32_t **)(uintptr_t)(gGobjArray_far[0][npc] + 28) & 4)
                            && NPCGetGeneratorIndex(npc) == target)
                            entry->func_00((uint16_t)npc, arg);
                    }
                } else if (target & 0x8000) {
                    int32_t base = target & 0xff;
                    uint32_t count = (target >> 8) & 0x7f;
                    uint32_t i;

                    for (i = 0; i < count; i++)
                        entry->func_00(ssCurrentScript->vars_0c[base++], arg);
                } else {
                    goto plain;
                }
            } else {
            plain:
                entry->func_00(target, arg);
            }
            pc++;
        }
        ssExecuteTime++;
    }
}

/* SF3 unit: script_evgobj_check | evgobjCheck */
#include "sf3/script.h"

uint32_t evgobjCheck(uint32_t gobj, int32_t data)
{
    int32_t unused[2];
    uint32_t first = data & 0xff;
    int32_t count = (data >> 8) & 0x7f;
    uint32_t i = 0;
    uint16_t *list;

    if (count != 0) {
        list = (uint16_t *)(first * 2 + (uint32_t)ssCurrentScript->vars_0c);
        do {
            if (gobj == *list++) {
                return 1;
            }
            i++;
        } while (i < count);
    }
    return 0;
}
/* SF3 unit: script_evgen_check | evgenCheck */
#include "sf3/recovered.h"

/* Script event check evgenCheck: name from the SF2 SYPHON.MAP counterpart (follows evgobjCheck; SF2 copy still unmatched). NPCGetGeneratorIndex is passed the gobj INDEX, not the object pointer. Compiled with gcc-2.7.2-psx. */

int32_t evgenCheck(int32_t index, uint32_t generator)
{
    extern int32_t NPCGetGeneratorIndex(int32_t index);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    generator &= 0xFF;
    if (object[0x26] == 2) {
        if ((**(uint32_t **)(object + 0x1C) & 4) && NPCGetGeneratorIndex(index) == generator)
            return 1;
        return 0;
    }
    return 0;
}
/* SF3 unit: script_event_run | iScriptEvent */
#include "sf3/script.h"

/* iScriptEvent (SYPHON.MAP name; SF2 prototype iScriptEvent, 540 bytes: PushScriptState, evgobjCheck, evgenCheck,
 * ssBlockExecute, PopScriptState, recursive call). Retail split the subtitle-stop code into the 92-byte helper at
 * 0x800B6838 (iScriptEventSubtitle, guessed name). Runs a script's event handlers: sets ssData/ssThis from the event argument (packing differs
 * per event), ticks the script timers for event 0 (firing event 8 for each timer reaching zero), then walks the
 * handler list (type byte, condition word, block) and executes the first block whose type matches and whose
 * condition (optionally a script variable) equals the argument or passes evgobjCheck/evgenCheck. */
typedef struct SfScriptRunView {
    uint8_t pad_00[3];
    uint8_t timer_count_03;
    uint8_t pad_04[4];
    uint16_t *handlers_08;
    uint8_t pad_0c[4];
    int16_t *timers_10;
} SfScriptRunView;

extern int32_t ssData;
extern int32_t ssThis;
extern void PopScriptState(void);
extern void iScriptEventSubtitle(int32_t id);
extern uint8_t evgobjCheck(int32_t data, int32_t cond);
extern uint8_t evgenCheck(int32_t data, int32_t cond);
extern void ssBlockExecute(uint16_t *block);

void iScriptEvent(SfScriptRunView *script, uint32_t event_arg, int32_t data)
{
    uint16_t *pc = script->handlers_08;
    int32_t event = event_arg & 0xFFFF;
    uint32_t head;
    uint32_t cond;
    int32_t count;
    int32_t i;
    int32_t type;

    PushScriptState((SfScriptView *)script, event_arg);
    if (event == 5 && script == (SfScriptRunView *)ssLevelScript) {
        iScriptEventSubtitle(data);
    } else if (event == 36) {
        ssData = data;
    } else if (event == 6) {
        ssThis = (uint32_t)data >> 7;
        data &= 0x7F;
        ssData = data;
    } else if (event == 9 || event == 25 || event == 29) {
        ssData = (uint32_t)data >> 9;
        data &= 0x1FF;
        ssThis = data;
    } else {
        ssThis = data;
        ssData = 0;
    }
    if (event == 0) {
        count = script->timer_count_03;
        for (i = 0; i < count; i++) {
            int16_t *timer = (int16_t *)(i * 2 + (uint32_t)script->timers_10);
            int32_t t = *timer - 1;
            if (t >= -1) {
                *timer = t;
            }
            if (t == 0) {
                iScriptEvent(script, 8, i);
            }
        }
    }
    for (;;) {
        head = pc[0];
        cond = pc[1];
        type = head >> 8;
        if (cond == 0x3FFF) {
            cond = data;
        } else if (event == 5) {
            cond &= 0xFFF;
            data &= 0xFFF;
        }
        if (cond & 0x2000) {
            SfScriptView *vars;
            if (cond & 0x8000) {
                vars = ssLevelScript;
            } else {
                vars = ssCurrentScript;
            }
            cond = vars->vars_0c[(uint8_t)cond];
        }
        if (type == 255) {
            break;
        }
        if ((type & 0x3F) == event) {
            if (cond == data || ((cond & 0x8000) && evgobjCheck(data, cond))
                || ((cond & 0x4000) && evgenCheck(data, cond))) {
                ssBlockExecute(pc + 2);
                break;
            }
        }
        pc += head & 0xFF;
    }
    PopScriptState();
}
/* SF3 unit: script_event | ScriptEvent */
#include "sf3/recovered.h"

/* ssScriptList and ssScriptListChanged are SF2 prototype SYPHON.MAP counterpart names. */
extern SfAddress ssScriptList;
extern uint8_t ssScriptListChanged;

void iScriptEvent(uint32_t script, uint32_t event, uint32_t data);

void ScriptEvent(uint32_t event, uint32_t data)
{
    SfListNode *node = (SfListNode *)(uintptr_t)ssScriptList;

    ssScriptListChanged = 0;
    while (node != NULL) {
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;

        iScriptEvent(node->value, event, data);
        if (ssScriptListChanged) {
            break;
        }
        node = next;
    }
}

/* SF3 unit: script_find_by_name | FindScriptByName */
#include "sf3/recovered.h"

/* ssScriptCount and ssScriptArray are SF2 prototype SYPHON.MAP counterpart names. */
extern int16_t ssScriptCount;
extern SfAddress ssScriptArray[];

int strcmp(const char *left, const char *right);

SfAddress FindScriptByName(const char *name)
{
    int32_t i;

    for (i = 0; i < ssScriptCount; i++) {
        SfAddress script = ssScriptArray[i];

        if (strcmp(*(const char **)(uintptr_t)(script + 0x14u), name) == 0) {
            return script;
        }
    }
    return 0;
}

/* SF3 unit: script_find_entry | FindScriptEntry */
#include "sf3/recovered.h"

/* ssScriptList is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress ssScriptList;

SfListNode *FindScriptEntry(uint32_t script)
{
    SfListNode *node;

    for (node = (SfListNode *)(uintptr_t)ssScriptList; node != NULL;
         node = (SfListNode *)(uintptr_t)node->next) {
        if (node->value == script) {
            return node;
        }
    }
    return NULL;
}

/* SF3 unit: script_enable | ScriptEnable */
#include "sf3/recovered.h"

/* ssScriptList is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress ssScriptList;

SfListNode *FindScriptEntry(uint32_t script);
void iScriptEvent(uint32_t script, uint32_t event, uint32_t data);

void ScriptEnable(uint32_t script)
{
    if (FindScriptEntry(script) == NULL) {
        EGSListAdd(&ssScriptList, script);
        iScriptEvent(script, 1, 0);
    }
}

/* SF3 unit: script_disable | ScriptDisable */
#include "sf3/recovered.h"

/* ssScriptList and ssScriptListChanged are SF2 prototype SYPHON.MAP counterpart names. */
extern SfAddress ssScriptList;
extern uint8_t ssScriptListChanged;

SfListNode *FindScriptEntry(uint32_t script);
void iScriptEvent(uint32_t script, uint32_t event, uint32_t data);

void ScriptDisable(uint32_t script)
{
    SfListNode *node = FindScriptEntry(script);

    if (node != NULL) {
        EGSListRemove(&ssScriptList, node);
        ssScriptListChanged = 1;
        iScriptEvent(script, 2, 0);
    }
}

/* SF3 unit: script_flush | ScriptFlush */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_subtitle.c, SF2 retail 0x800B3A84); names from the SF2 SYPHON.MAP. */

void ScriptFlush(void)
{
    extern SfAddress ssScriptList;
    extern int32_t ssCurrentScript;
    SfListNode *node = (SfListNode *)ssScriptList;
    SfListNode *next;
    ssCurrentScript = 0;
    while (node != 0) {
        next = *(SfListNode **)((uint8_t *)node + 8);
        EGSListRemove(&ssScriptList, node);
        node = next;
    }
}

/* SF3 unit: script_save | ScriptSave */
#include "sf3/recovered.h"

/* ScriptSave: SYPHON.MAP name by position (between ScriptFlush and ScriptRestore) with the same SF2 references; SF3 drops SF2's EGSDebugAssert. */

/* ScriptSave: SYPHON.MAP name by position (between ScriptFlush and ScriptRestore) with the same SF2 references
 * (ssScriptCount, ssScriptArray, FindScriptEntry); SF3 drops SF2's EGSDebugAssert. Writes, per script, a header word
 * (0x8000 | index << 8, +1 when the script is active) followed by (0x4000 + n, variable) pairs for the variables
 * and (0x2000 + n, local) pairs for the locals, then a -1 terminator; returns the byte size written. */
int16_t ScriptSave(int32_t *buffer)
{
    extern int16_t ssScriptCount;
    extern uint8_t *ssScriptArray[];
    extern int32_t FindScriptEntry(uint8_t *script);

    int32_t *out = buffer;
    uint8_t *script;
    int32_t *head;
    int32_t header;
    int32_t i, j;

    for (i = 0; i < ssScriptCount; i++) {
        head = out++;
        script = ssScriptArray[i];
        header = (i << 8) + 0x8000;
        *head = FindScriptEntry(script) ? header + 1 : header;
        for (j = script[2]; j < script[1]; j++) {
            *out++ = j + 0x4000;
            *out++ = (*(uint16_t **)(script + 0x0c))[j];
        }
        for (j = 0; j < script[3]; j++) {
            *out++ = j + 0x2000;
            *out++ = (*(int16_t **)(script + 0x10))[j];
        }
    }
    *out++ = -1;
    return (uint8_t *)out - (uint8_t *)buffer;
}
/* SF3 unit: script_restore | ScriptRestore */
#include "sf3/recovered.h"

/* ScriptRestore: name from the SF2 prototype SYPHON.MAP (neighbour after ScriptFlush, same 264-byte size and same references as SF2 0x800AE830); rebuilds the active script list and script variables from a saved -1 terminated record stream, then sends event 16 to every active script. */

typedef struct SfScriptNode {
    uint8_t *data_00;
    uint32_t opaque_04;
    struct SfScriptNode *next_08;
} SfScriptNode;

extern uint8_t *ssScriptArray[];
extern SfAddress ssScriptList;
extern void ScriptFlush(void);
extern void iScriptEvent(uint8_t *script, int32_t event, int32_t arg);

void ScriptRestore(int32_t *data)
{
    uint8_t *script = 0;
    uint32_t w;
    SfScriptNode *node;

    ScriptFlush();
    while ((w = *data) != -1) {
        data++;
        if (w & 0x8000) {
            script = ssScriptArray[(w >> 8) & 0x7F];
            if (w & 1)
                EGSListAdd(&ssScriptList, (uint32_t)script);
        } else if (w & 0x4000) {
            (*(int16_t **)(script + 0x0c))[w & 0xFF] = *data++;
        } else if (w & 0x2000) {
            (*(int16_t **)(script + 0x10))[w & 0xFF] = *data++;
        }
    }
    for (node = (SfScriptNode *)ssScriptList; node; node = node->next_08)
        iScriptEvent(node->data_00, 16, 0);
}
/* SF3 unit: script_reset | ScriptReset */
#include "sf3/recovered.h"

/* ScriptReset: SYPHON.MAP name (ported from SF2 main-b). */

/* ScriptReset: SYPHON.MAP name; clears every script variable and local and re-enables the LEVEL script. ssLevelScriptName (gp 0x8011F34C, the string LEVEL) is an authored name. gcc-2.7.2-psx. */
void ScriptReset(void)
{
    extern int16_t ssScriptCount;
    extern uint8_t *ssScriptArray[];
    extern uint8_t *ssLevelScript;
    extern char ssLevelScriptName[8];
    extern void ScriptFlush(void);
    extern uint8_t *FindScriptByName(char *name);
    extern void ScriptEnable(uint8_t *script);

    uint8_t *script;
    int32_t i, j;

    ScriptFlush();
    for (i = 0; i < ssScriptCount; i++) {
        script = ssScriptArray[i];
        for (j = script[2]; j < script[1]; j++)
            (*(int16_t **)(script + 0x0c))[j] = 0;
        for (j = 0; j < script[3]; j++)
            (*(int16_t **)(script + 0x10))[j] = 0;
    }
    script = FindScriptByName(ssLevelScriptName);
    ssLevelScript = script;
    if (script)
        ScriptEnable(script);
}

