#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_post_event_cas.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void PostEventCAS(short id, int event)
{
    SysPostMessage(1, 2, 0xffff, 0xffff, ((id | (event << 9)) & 0xffff) | 0x1d0000, 0, 0, 0);
}
