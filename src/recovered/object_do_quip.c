#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_object_do_quip.c; names from the SF2 SYPHON.MAP. */

void ObjectDoQuip(int id)
{
    extern void SysSoundQueueXA(int, int);
    extern void StringContactMeiXingMsg(void);
    SysSoundQueueXA(*(short *)(gameObjectsInfo + id * 76 + 0x4a), 0);
    StringContactMeiXingMsg();
}
