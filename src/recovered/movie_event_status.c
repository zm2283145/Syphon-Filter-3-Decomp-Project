#include "sf3/recovered.h"

extern int32_t movieEventSpIOE;
extern int32_t movieEventSpError;
extern int32_t movieEventSpTimeout;
extern int32_t movieEventSpNewcard;
extern int32_t movieEventSpIOEx;
extern int32_t movieEventSpErrorx;
extern int32_t movieEventSpTimeoutx;
extern int32_t movieEventSpNewcardx;

int32_t MemCardEventStatusPrimary(void)
{
    return movieEventSpIOE + (movieEventSpError << 1) +
           (movieEventSpTimeout << 2) + (movieEventSpNewcard << 3);
}

int32_t MemCardEventStatusSecondary(void)
{
    return movieEventSpIOEx + (movieEventSpErrorx << 1) +
           (movieEventSpTimeoutx << 2) + (movieEventSpNewcardx << 3);
}
