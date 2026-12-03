#include "sf3/script.h"

/* iScriptEventRun (GUESSED name): this is the counterpart of the SF2 prototype SYPHON.MAP iScriptEvent (540 bytes:
 * PushScriptState, evgobjCheck, evgenCheck, ssBlockExecute, PopScriptState, recursive call). The repositories already
 * use the name iScriptEvent for the 92-byte subtitle helper split out of it in retail (0x800B6838 here), so this one
 * carries a guessed name. Runs a script's event handlers: sets ssData/ssThis from the event argument (packing differs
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
extern void PushScriptState(void);
extern void PopScriptState(void);
extern void iScriptEvent(int32_t id);
extern uint8_t evgobjCheck(int32_t data, int32_t cond);
extern uint8_t evgenCheck(int32_t data, int32_t cond);
extern void ssBlockExecute(uint16_t *block);

void iScriptEventRun(SfScriptRunView *script, uint32_t event_arg, int32_t data)
{
    uint16_t *pc = script->handlers_08;
    int32_t event = event_arg & 0xFFFF;
    uint32_t head;
    uint32_t cond;
    int32_t count;
    int32_t i;
    int32_t type;

    PushScriptState();
    if (event == 5 && script == (SfScriptRunView *)ssLevelScript) {
        iScriptEvent(data);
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
                iScriptEventRun(script, 8, i);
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