#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM TitleCallee_80151B64=0x80151B64
extern uint8_t *mData;
extern void TitleCallee_80151B64(void);

void TitleFunction_05598(void)
{
    if (!(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
        TitleCallee_80151B64();
}
