/* EGSDisplayAddChar: name from the SF2 prototype SYPHON.MAP. SF3 first checks the node is not already linked
 * (EGSListIsValidMember, guessed name). */
#include <stdint.h>
typedef uint32_t SfAddress;
extern uint8_t EGSListIsValidMember(SfAddress list, SfAddress node);
extern SfAddress EGSListAdd(SfAddress *list, SfAddress node);
int32_t EGSDisplayAddChar(uint8_t *display, SfAddress *object)
{
    uint8_t found;

    if (*object != 0 && (found = EGSListIsValidMember(*(SfAddress *)(display + 0x94), *object)) != 0) {
        return found;
    }
    *object = EGSListAdd((SfAddress *)(display + 0x94), (SfAddress)(uintptr_t)object);
    return 0;
}
