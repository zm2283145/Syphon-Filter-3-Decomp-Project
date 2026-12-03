#include <stdint.h>

/* PlayerClimbDownCAS: SF2 prototype SYPHON.MAP name (SF3 0x8003D4B8 sits between PlayerEdgeGrabCASAnimCB and
 * PlayerOpenDoorCASAnimCB where SF2 has PlayerClimbDownCAS, same 112-byte size; like SF2 it releases the grab
 * mode and requests CAS action 33, SF3 sets CAS flags 0x30 instead of SF2's display callback). Field names
 * are guesses. */
extern uint8_t **gGobjArray;
extern void CollisionGobjReleaseModeGrabCAS(int id);
extern void CASRequestAction(int id, int action);

void PlayerClimbDownCAS(int16_t id)
{
    uint8_t *cas = *(uint8_t **)(*(uint8_t **)(gGobjArray[id] + 12) + 344);

    *(uint32_t *)(cas + 64) |= 0x30;
    CollisionGobjReleaseModeGrabCAS(id);
    CASRequestAction(id, 33);
}
