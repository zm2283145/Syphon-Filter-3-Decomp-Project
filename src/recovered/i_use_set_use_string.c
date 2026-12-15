#include <stdint.h>
/* SF3 MAIN 0x800AD484 (532 bytes). iUseSetUseString (name from UseAddUseString's existing call binding): picks the
 * use-prompt string for an action by its kind and type, falls back to the default lookup, then stores the created
 * text handle in the player-1, player-2 or NPC slot table entry arg3. */
typedef struct { uint8_t pad0[0x2A]; uint8_t kind; uint8_t pad2B[0x1D]; int16_t link; int16_t sub; } Ent;
typedef struct { union { int32_t flags; struct { uint8_t fb; uint8_t f1; int16_t ent; } s; } u; uint8_t pad4[0x22]; uint8_t type; } Act;
typedef struct { int16_t f0; int16_t id; } Who;
typedef struct { int32_t n; int32_t slot[8]; } Sub;
enum { PlayerStride = 0x594 };
extern Ent *D_80121BFC;
extern int32_t D_8012201C;
extern uint8_t D_80122374;
extern Who *D_8012D79C;
extern Who *D_8012DD30;
extern int32_t D_8012D88C;
void *func_800AC694(int32_t a, int32_t b, int32_t c);
void *func_800AD1C8(int32_t k, int32_t s);
void *func_800AD3D4(int32_t k, int32_t a, int32_t s);
unsigned int func_800FB5B4(const char *p);
int32_t func_80063900(int32_t h, Act *a, void *p, int32_t m);
void iUseSetUseString(int32_t arg0, Act *act, int32_t arg2, int32_t arg3) {
    void *res;
    int32_t ent;
    int32_t type;
    int32_t kind;
    int16_t link;
    int32_t side;
    Sub *q;

    ent = act->u.s.ent;
    type = act->type;
    kind = D_80121BFC[ent].kind;
    res = 0;
    if (type != 10 || kind == 0x49) {
        if (type != 12 || !((act->u.flags & 0xA) == 0xA)) {
            if (type != 8 || !(act->u.s.fb & 0x10)) {
                res = func_800AD3D4(kind, arg2, D_80121BFC[ent].sub);
            } else {
                res = func_800AD1C8(kind, D_80121BFC[ent].sub);
            }
        } else {
            res = &D_8012201C;
        }
    } else {
        link = D_80121BFC[ent].link;
        if (link != -1 && D_80121BFC[link].kind == 0x49) {
            res = &D_8012201C;
        }
    }
    if (res == 0) {
        res = func_800AC694(arg0, ent, arg2);
    }
    side = 0;
    if (arg0 != D_8012D79C->id) {
        if (D_80122374 != 0) {
            side = -1;
            if (arg0 == D_8012DD30->id) {
                side = 1;
            }
        } else {
            side = -1;
        }
    }
    /* The nonplayer case computes one stride before the player fields.
       Keep the original 32-bit address calculation for side == -1. */
    q = (Sub *)((uintptr_t)&D_8012D79C + 0x3D8u + (uintptr_t)side * PlayerStride);
    q->slot[arg3] = func_800FB5B4(res) != 0
        ? func_80063900(*(int32_t *)((uintptr_t)&D_8012D88C + (uintptr_t)side * PlayerStride),
                        act, res, -1)
        : -1;
}
