#include "sf3/recovered.h"

/* The SF2 maps name this word; the SF3 address comes from the native GP load/store. */
extern uint32_t gNextTickAllowMsgLongText;

void SetNextTickAllowMsgLongText(uint32_t value)
{
    if (gNextTickAllowMsgLongText < value) {
        gNextTickAllowMsgLongText = value;
    }
}
