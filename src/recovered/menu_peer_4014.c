#include "sf3/recovered.h"

extern uint8_t menuByteTable_4014[];
extern uint32_t mainWordTable_4014[];

int32_t MenuFunction_04014(void)
{
    int32_t index;
    for (index = 0; index < 9; ++index) {
        if (menuByteTable_4014[index] != mainWordTable_4014[index])
            return 1;
    }
    return 0;
}
