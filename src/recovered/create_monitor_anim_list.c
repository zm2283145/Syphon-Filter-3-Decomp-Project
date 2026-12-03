#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_create_monitor_anim_list.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int CreateMonitorAnimList(char *monitor)
{
    extern void LoopThroughBitField(int *, char *, int, int);
    int list = 0;
    LoopThroughBitField(&list, monitor + 12, 4, 1);
    LoopThroughBitField(&list, monitor + 28, 16, 0);
    return list;
}
