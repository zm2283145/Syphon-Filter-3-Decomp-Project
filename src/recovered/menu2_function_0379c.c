#include "sf3/recovered.h"

extern int8_t menuByte_80122358;

void MenuFunction_0379C(void)
{
    if (menuByte_80122358 == -1)
        menuByte_80122358 = 0;
}
