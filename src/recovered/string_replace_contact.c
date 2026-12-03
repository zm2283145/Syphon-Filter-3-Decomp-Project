#include "sf3/recovered.h"

/* gContactLianXingMsgH is the SF2 prototype SYPHON.MAP counterpart name. */
extern uint32_t gContactLianXingMsgH;

uint32_t TextIsStringShowing(uint32_t id);
void TextRemoveString(uint32_t id);
uint32_t InterfaceMessage(uint32_t mode, SfAddress message, uint32_t flags);
void TextStringMakeNoise(uint32_t id, uint8_t noise);

void StringReplaceContactMeiXingMsg(SfAddress message)
{
    if (TextIsStringShowing(gContactLianXingMsgH)) {
        TextRemoveString(gContactLianXingMsgH);
    }
    if (message != 0) {
        TextStringMakeNoise(InterfaceMessage(0, message, 0), 1);
    }
    gContactLianXingMsgH = (uint32_t)-1;
}
