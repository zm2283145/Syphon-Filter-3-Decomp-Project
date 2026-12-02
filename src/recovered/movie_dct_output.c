#include "sf3/recovered.h"

/* Callee names are descriptive; addresses are independently decoded. */
extern void movieOutputBackend(void);
extern void movieOutputCallbackBackend(uint32_t channel, uint32_t value);

void DecDCTout(void)
{
    movieOutputBackend();
}

void DecDCToutCallback(uint32_t value)
{
    movieOutputCallbackBackend(1, value);
}
