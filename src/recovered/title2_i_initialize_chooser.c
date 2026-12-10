/* SF3 retail TITLE2 +0x76FC..+0x772C: complete chooser initializer.
 * The mode table at file +0xC414 uses +0x76FC as its initialize callback.
 * The former +0x7718 match was the guarded routine's store suffix, beginning
 * in its branch delay slot. The full routine writes the mode word only when
 * the state word at mData+0x9A7C is zero.
 * The SF2 initializer supplies the name and common store behavior. */
#include "sf2/recovered.h"

void iInitializeChooser(void)
{
    extern int32_t titleModeWord;
    extern uint8_t *mData;

    if (*(uint32_t *)(mData + 0x9A7C) == 0)
        titleModeWord = 1;
}
