#include "sf3/recovered.h"

// SYM mData=0x8015E5F0
// SYM TitleCallee_80101E50=0x80101E50
// SYM TitleCallee_801522D0=0x801522D0
// SYM TitleCallee_8015236C=0x8015236C
// SYM iQuery=0x80152408
// SYM mQueryData=0x80156DE8
extern uint8_t *mData;
extern uint8_t *mQueryData;
extern int32_t TitleCallee_80101E50(uint8_t *a, uint8_t *b, int32_t c);
extern void TitleCallee_801522D0(void);
extern void TitleCallee_8015236C(void);
extern void iQuery(SfAddress window, int32_t a, int32_t b, int32_t c);

int32_t iCardDoRetry(void)
{
    void (*callback)(int32_t);

    if (!TitleCallee_80101E50(mData + 4, mData + 0x4004, *(int32_t *)(mData + 0x9A84)))
        return 1;
    TitleCallee_801522D0();
    if (++*(int32_t *)(mData + 0x9A80) < 10) {
        callback = *(void (**)(int32_t))(mData + 0x9A8C);
        if (callback) {
            callback(1);
            return 0;
        }
    }
    TitleCallee_8015236C();
    iQuery(*(SfAddress *)(mQueryData + 8), 1, 0, 0);
    return 0;
}
