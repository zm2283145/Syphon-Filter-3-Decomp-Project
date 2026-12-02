#include "sf3/recovered.h"

extern int32_t movieEventSpIOE;
extern int32_t movieEventSpError;
extern int32_t movieEventSpTimeout;
extern int32_t movieEventSpNewcard;
extern int32_t movieEventSpIOEx;
extern int32_t movieEventSpErrorx;
extern int32_t movieEventSpTimeoutx;
extern int32_t movieEventSpNewcardx;

int32_t funcEvSpIOE(void)
{
    movieEventSpIOE = 1;
    return 0;
}

int32_t funcEvSpError(void)
{
    movieEventSpError = 1;
    return 0;
}

int32_t funcEvSpTimeout(void)
{
    movieEventSpTimeout = 1;
    return 0;
}

int32_t funcEvSpNewcard(void)
{
    movieEventSpNewcard = 1;
    return 0;
}

int32_t funcEvSpIOEx(void)
{
    movieEventSpIOEx = 1;
    return 0;
}

int32_t funcEvSpErrorx(void)
{
    movieEventSpErrorx = 1;
    return 0;
}

int32_t funcEvSpTimeoutx(void)
{
    movieEventSpTimeoutx = 1;
    return 0;
}

int32_t funcEvSpNewcardx(void)
{
    movieEventSpNewcardx = 1;
    return 0;
}
