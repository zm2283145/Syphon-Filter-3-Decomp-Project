#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_sys_exe_tick_queue_init.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void SysExeTickQueueInit(void)
{
    extern int exeTickTimerList;
    extern struct { int a, b, c; } exeTickTimerArray[];
    int i;
    exeTickTimerList = 0;
    for (i = 0; i < 16; i++) {
        exeTickTimerArray[i].a = 0;
        exeTickTimerArray[i].b = 0;
        exeTickTimerArray[i].c = 0;
    }
}
