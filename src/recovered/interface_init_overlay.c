#include "sf3/recovered.h"

/* Name and complete boundary from the SF2 December 1999 INIT map;
 * reconstructed and compiled against SF3 retail native code. */
void InterfaceInit(void)
{
    extern void Sf3InterfaceClearRole(void *buffer, int32_t value, int32_t size);
    extern uint8_t Sf3InterfaceBuffer;
    extern int32_t Sf3InterfaceGlobal0;
    extern int32_t Sf3InterfaceGlobal1;
    Sf3InterfaceClearRole(&Sf3InterfaceBuffer, 0, 0x374);
    Sf3InterfaceGlobal0 = -1;
    Sf3InterfaceGlobal1 = -1;
}
