#include <stdint.h>
#include <stddef.h>

/* MovementGobjInitCAS: SF2 prototype SYPHON.MAP name (SF3 0x8006BF30 sits after MovementGobjResetCAS
 * where SF2 has MovementGobjInitCAS, same 276-byte size). Allocates the 416-byte CAS state of a
 * movement game object on first use, resets it through MovementGobjResetCAS and clears its five
 * request bytes. Returns 0 when the object has no movement info or the allocation fails.
 * MovementGobjResetCAS (0x8006BC74) is the SF2 counterpart name; field names are guesses. */
typedef struct {
    uint8_t pad0[408];
    uint8_t request[5];
} CasState;

typedef struct {
    uint8_t pad0[344];
    CasState *cas;
} MoveInfo;

typedef struct {
    uint8_t pad0[12];
    MoveInfo *info;
} MoveGobj;

extern void *EGSMemMalloc(int size);
extern void MovementGobjResetCAS(MoveGobj *gobj, int a, int b, int c, int d, int e, uint8_t f);

int MovementGobjInitCAS(MoveGobj *gobj, int a, int b, int c, int d, int e, uint8_t f)
{
    MoveInfo *mi;
    CasState **cas;

    if (gobj == NULL)
        return 0;
    mi = gobj->info;
    if (mi == NULL)
        return 0;
    cas = &mi->cas;
    if (*cas == NULL) {
        *cas = EGSMemMalloc(416);
        if (*cas == NULL)
            return 0;
    }
    MovementGobjResetCAS(gobj, a, b, c, d, e, f);
    (*cas)->request[0] = 0;
    (*cas)->request[1] = 0;
    (*cas)->request[2] = 0;
    (*cas)->request[3] = 0;
    (*cas)->request[4] = 0;
    return 1;
}
