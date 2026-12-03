#include "sf3/recovered.h"

/* StringInteractObjectsRemaining: SYPHON.MAP name (SF2 counterpart by position, size 264 and references sprintf, mStringSubObjectiveInfo, TextIsStringShowing, TextRemoveString, InterfaceMessage). */

void StringInteractObjectsRemaining(char *buffer, char *plural, char *singular, int32_t count)
{
    typedef struct SfSubObjectiveInfo {
        int32_t text;
        char *key;
    } SfSubObjectiveInfo;
    extern SfSubObjectiveInfo mStringSubObjectiveInfo[2];
    extern int sprintf(char *buffer, const char *format, ...);
    extern int32_t TextIsStringShowing(int32_t text);
    extern void TextRemoveString(int32_t text);
    extern int32_t InterfaceMessage(char *iface, char *text, int32_t width);
    int32_t i;
    int32_t slot = 2;

    sprintf(buffer, count < 2 ? singular : plural, count);
    for (i = 0; i < 2; i++) {
        if (!TextIsStringShowing(mStringSubObjectiveInfo[i].text))
            slot = i;
        else if (mStringSubObjectiveInfo[i].key == plural)
            TextRemoveString(mStringSubObjectiveInfo[i].text);
    }
    if (slot != 2) {
        mStringSubObjectiveInfo[slot].key = plural;
        mStringSubObjectiveInfo[slot].text = InterfaceMessage(0, buffer, 0);
    }
}
