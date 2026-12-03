#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_sys_exe_tick_check_timer_queue.c; names from the SF2 SYPHON.MAP. */

void SysExeTickCheckTimerQueue(void)
{
    extern SfAddress exeTickTimerList;
    SfListNode *node = (SfListNode *)exeTickTimerList;
    while (node) {
        int *timer = (int *)node->value;
        SfListNode *next = (SfListNode *)node->next;
        if (--timer[1] == 0) {
            void (*callback)(int) = (void (*)(int))timer[0];
            timer[0] = 0;
            EGSListRemove(&exeTickTimerList, node);
            callback(timer[2]);
        }
        node = next;
    }
}
