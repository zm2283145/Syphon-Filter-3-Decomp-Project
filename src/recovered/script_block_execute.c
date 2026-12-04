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
