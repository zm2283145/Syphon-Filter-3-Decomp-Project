/* SF3 retail BIN/INIT.OVL +0x9648..+0x96BC: InitFunction_09648 (116 bytes); the assembler pads its .text to 128 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* InitFunction_09648 (offset placeholder): generic object init prologue (target, alert and flag setup). */
typedef struct {
    uint8_t flags;
    uint8_t pad01;
    int16_t id;
    uint32_t state;
    uint8_t pad08[8];
    int32_t f10;
    void *target;
    uint8_t pad18[12];
    uint8_t flags24;
    uint8_t alert;
} InitGobj;

void InitFunction_09648(InitGobj *rt)
{
    extern void InitFunction_031F8();
    extern void TargetInitGobj();

    InitFunction_031F8(rt->id, 0);
    rt->alert = 170;
    TargetInitGobj(rt, rt->target, 3);
    rt->f10 = 0;
    rt->flags &= 0x95;
    rt->state &= ~0xF00;
    rt->flags24 |= 0x80;
}
