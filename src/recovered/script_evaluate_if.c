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
