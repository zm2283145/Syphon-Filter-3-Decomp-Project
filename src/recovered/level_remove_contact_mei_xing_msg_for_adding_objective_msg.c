#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_level_remove_contact_mei_xing_msg_for_adding_objective_msg.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void)
{
    extern unsigned char gAddingObjectiveViaQuip;
    extern int gStringTable[];
    extern void StringReplaceContactMeiXingMsg(int);
    if (gAddingObjectiveViaQuip) {
        gAddingObjectiveViaQuip = 0;
        StringReplaceContactMeiXingMsg(gStringTable[3]);
    }
}
