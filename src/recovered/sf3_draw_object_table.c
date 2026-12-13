/* SF3 MAIN 0x80014054 (516 bytes). Walks the active object table, culls each nearby object against the view (skipping it
 * and clearing its model draw bits when it fails), submits the rest for drawing and returns the number of 40-byte
 * packets emitted. mode selects type-3 objects only, or everything except them. */
typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned int uint32_t; typedef unsigned char uint8_t;
typedef struct { uint32_t flags; uint8_t p4[3]; uint8_t b7; } Model;
typedef struct { Model *m; uint8_t type; uint8_t p5; int16_t dist; uint8_t p8[8]; int32_t arg; uint32_t *p14; int32_t p18; uint32_t flags; } Obj;
typedef struct { int32_t a, b, c, d; } Pair;
typedef struct { int32_t a, b; int32_t *p; int32_t c, d, e; int32_t rest[4]; } Out;
extern uint8_t *GsOUT_PACKET_P;
extern uint32_t D_80122224;
extern uint32_t D_8012199C;
extern uint8_t D_80122374;
extern Obj D_801240A0[];
void func_800F3B10(void);
void func_800F3BB4(void);
void func_80013AF0(int32_t a);
void func_8009B56C(Pair *in, Out *out);
uint8_t func_8001896C(Out *out, int32_t a, int32_t b);
void func_8001FD38(Obj *o, int32_t a);
uint16_t sf_func_80014054(uint8_t mode, int32_t arg) {
    uint8_t *start = GsOUT_PACKET_P;
    Pair in;
    Out out;
    Obj *o;
    int32_t type;
    uint32_t i;
    int32_t f;

    out.p = &out.c;
    func_800F3B10();
    func_80013AF0(arg);
    for (i = 0; i < D_80122224; i++) {
        o = &D_801240A0[i];
        type = o->type;
        if (D_8012199C) break;
        if (type != 3 && (mode % 2)) continue;
        if ((mode == 0) & (type == 3)) continue;
        if (o->dist < 200 && !(o->flags & 0x80)) {
            f = 0;
            in.a = (int32_t)o->p14;
            in.b = o->p18;
            func_8009B56C(&in, &out);
            if (!(o->m->b7 & 8)) out.e = 3;
            if (*o->p14 & 0x200000) f = 1;
            if (!D_80122374 && !func_8001896C(&out, arg, f)) {
                o->m->flags &= 0xFFFFFF;
                continue;
            }
        }
        func_8001FD38(o, o->arg);
    }
    func_800F3BB4();
    return (uint32_t)(GsOUT_PACKET_P - start) / 40;
}