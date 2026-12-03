#include "sf3/recovered.h"

// SYM titleMode_8015741C=0x8015741C
// SYM TitleCallee_80150EB0=0x80150EB0
// SYM TitleCallee_80151098=0x80151098
extern int32_t titleMode_8015741C;
extern uint8_t TitleCallee_80150EB0(uint8_t value);
extern uint8_t TitleCallee_80151098(uint8_t value);

uint8_t TitleFunction_00944(uint8_t value)
{
    switch (titleMode_8015741C) {
    case 9:
        return TitleCallee_80151098(value);
    default:
        return TitleCallee_80150EB0(value);
    }
}
