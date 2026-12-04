/* EGSListIsValidMember: name is a GUESS (SF3-only routine between EGSListFind and EGSListAdd, no SF2 map counterpart).
 * Walks a node list (next link at +8) while every node is a valid KSEG0 RAM pointer; returns 1 when
 * target is found. Invalid nodes leave through a bare return, as in retail (v0 keeps the failed test). */
#include <stdint.h>
typedef uint32_t SfAddress;
#define VALID_PTR(p) (((p) >> 24) == 0x80 && ((p) & 0xFFFFFF) > 0xFFFF && (p) <= 0x801FF000 && ((p) & 3) == 0)
int EGSListIsValidMember(SfAddress node, SfAddress target)
{
    if (node != 0) {
        do {
            if (!VALID_PTR(node)) return;
            if (node == target) return 1;
            node = *(SfAddress *)(node + 8);
        } while (node != 0);
    }
    return 0;
}
