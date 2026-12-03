#include "sf3/recovered.h"

/* StringContactMeiXingMsg: name and globals from the SF2 SYPHON.MAP counterpart (same size 184, after StringInitMessages). The button lookup is an inline helper taking the action (1); its parameter copy is what puts 'li a1,1' before 'i = 0'. Compiled with gcc-2.7.2-psx. */
extern char *gButtonStrings[];
extern int32_t gJoyMap[];

static inline char *iStringGetButtonForAction(int32_t action)
{
    uint32_t i;
    for (i = 0; i < 9; i++) {
        if (gJoyMap[i] == action)
            return gButtonStrings[i];
    }
    return 0;
}
int32_t StringContactMeiXingMsg(void)
{
    extern char *gButtonStrings[];
    extern int32_t gJoyMap[];
    extern char mContactLianXingMsg[];
    extern char *gStringTable[];
    extern int32_t gContactLianXingMsgH;
    extern int32_t InterfaceMessage(uint32_t a, char *message, uint32_t c);
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void);
    extern void SysExeTickQueueTimer(void (*callback)(void), uint32_t ticks, uint32_t argument);
    extern void TextStringMakeNoise(int32_t ticket, uint32_t noise);
    char *button = iStringGetButtonForAction(1);
    sprintf(mContactLianXingMsg, (char *)gStringTable[27], button);
    gContactLianXingMsgH = InterfaceMessage(0, mContactLianXingMsg, 100);
    SysExeTickQueueTimer(LevelRemoveContactMeiXingMsgForAddingObjectiveMsg, 99, 0xE0C00000);
    TextStringMakeNoise(gContactLianXingMsgH, 1);
    return gContactLianXingMsgH;
}


