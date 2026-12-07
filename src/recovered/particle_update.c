typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t; typedef unsigned int uint32_t; typedef signed char int8_t;
#include "sf3/scratchpad.h"

/* SF3 MAIN 0x800791AC (1648 bytes). ParticleUpdate: SF2 prototype SYPHON.MAP name (0x80073A68). Own SF3
 * reconstruction from the retail disassembly; no SF1/SF2 source exists. Per-frame particle system update:
 * camera/target object caching, hit-reaction sound gate, retirement of finished mode-6 particles (sound stop,
 * impact effect), the aim-vector block written to D_80133250, the ambient loop-sound fade, HUD message
 * counters, and the scratchpad-stack call of func_80078E94 through the established sf3/scratchpad.h macro
 * (inline asm, allowed by user decision). The two small helpers are GNU nested inline functions, the form
 * that reproduces gcc 2.7.2's inlining of file-local helpers. Byte-exact. */
void ParticleUpdate(void)
{
    typedef struct { int32_t x, y, z; } SfVec;
    extern uint8_t *D_8012D79C;
    extern uint8_t *D_8012DD30;
    extern uint8_t D_80122374;
    extern int32_t D_80122354;
    extern uint8_t D_80122548;
    extern uint8_t **D_801224C0;
    extern uint8_t *D_801224C4;
    extern int32_t D_801224B8;
    extern int32_t D_801224BC;
    extern int16_t D_8012258C;
    extern uint8_t *D_80122554;
    extern int16_t D_8012253C;
    extern uint8_t D_80122538;
    extern uint8_t *D_80122540;
    extern uint8_t *D_8012255C;
    extern int16_t D_80122514;
    extern int16_t D_80122520;
    extern uint8_t D_80122530;
    extern uint8_t D_80122588;
    extern int32_t D_80122524;
    extern SfVec D_80133250;
    extern int32_t D_80133260[];
    extern struct { int32_t on; int32_t snd[9]; } D_80136970;
    extern int32_t D_80136998;
    extern int32_t D_801369A0;
    extern void func_8002B608(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void func_8008A1D0(void);
    extern void func_80078FD0(void);
    extern void func_80072680(void);
    extern void func_8006EFBC(uint8_t *p, int32_t a, int32_t b);
    extern void func_80017A38(int32_t *s);
    extern void func_8008EBFC(int32_t id, SfVec *pos, int32_t mode);
    extern void func_80073250(int32_t id);
    extern void func_8006F28C(uint8_t *p);
    extern void func_8008F114(int32_t id, SfVec *pos, int32_t a, int32_t b);
    extern void func_80073B74(uint8_t *p);
    extern void func_80065980(uint8_t *obj, SfVec *pos);
    extern void func_800258D4(int32_t a, int32_t b, int32_t *c);
    extern void func_800179D4(int32_t *s, int32_t a, int32_t c);
    extern void func_80013AF0(uint8_t **cam);
    extern void func_80078E94(void);
    extern void func_8008FA58(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void func_80077D7C(void);
    auto inline uint8_t isHit(int32_t e);
    auto inline void getPos(uint8_t *o, SfVec *v);
    uint8_t *player = D_8012D79C;
    uint8_t *p;
    int32_t i;
    int32_t e;
    int32_t h;
    int32_t id;
    int32_t kind;
    int32_t vol;
    SfVec pos;
    SfVec a;
    SfVec b;
    auto inline void getPos(uint8_t *o, SfVec *v)
    {
        v->x = *(int32_t *)(o + 0x14);
        v->y = *(int32_t *)(o + 0x18);
        v->z = *(int32_t *)(o + 0x1C);
        v->y = -v->y;
    }
    auto inline uint8_t isHit(int32_t e)
    {
        int32_t r = 0;
        if (e == 22 || e == 20 || e == 21 || e == 11 || e == 38)
            r = 1;
        return r;
    }

    D_801224C0 = **(uint8_t ****)(*(uint8_t **)(player + 0x20) + 0xF8);
    D_80122548 = 0;
    if (D_80122374)
        D_801224C4 = **(uint8_t ***)(*(uint8_t **)(D_8012DD30 + 0x20) + 0xF8);
    D_801224B8 = 0;
    D_801224BC = 0;
    if (D_8012258C && D_80122554 && *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) > 0) {
        if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x21C)) {
            if (isHit(*(int32_t *)(*(uint8_t **)(player + 0x20) + 0xE4)))
                goto skip;
        }
        func_8002B608(0x18, 4, *(int16_t *)(player + 2), *(int16_t *)(D_80122554 + 0x28), 0, 0, 0, 0);
    }
skip:
    func_8008A1D0();
    func_80078FD0();
    if (D_8012253C > 0) {
        if (!D_80122538)
            func_80072680();
        for (i = 0; D_80122540[i] != 0xFF; i++) {
            p = D_8012255C + D_80122540[i] * 0x3C;
            if (*(int32_t *)p != 0) {
                if (p[0x2F] == 0) {
                    if (*(int16_t *)(p + 0x20) != 0) {
                        if (*(int32_t *)(p + 0x34) == 6) {
                            id = *(int16_t *)(p + 0x22);
                            kind = *(int16_t *)(p + 0x28);
                            pos.x = *(int16_t *)(p + 0xC);
                            pos.y = *(int16_t *)(p + 0xE);
                            pos.z = *(int16_t *)(p + 0x10);
                            func_8006EFBC(p, *(int32_t *)p, 0);
                            i--;
                            if (D_80136970.snd[0]) {
                                func_80017A38(D_80136970.snd);
                            }
                            if (kind) {
                                e = 1;
                                if (D_80122374)
                                    e = 3;
                                func_8008EBFC(id, &pos, e);
                            } else {
                                func_80073250(*(int16_t *)(p + 0x1E));
                                func_8006F28C(p);
                                func_8008F114(id, &pos, 0, 0x1B);
                            }
                        }
                        *(int16_t *)(p + 0x20) = 0;
                    }
                } else if (*(int32_t *)(p + 0x34) == 6) {
                    func_80073B74(p);
                }
            }
        }
        if (D_80122514) {
            if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x21C) == 0) {
                func_80065980(player, &D_80133250);
            } else {
                getPos(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x2C), &D_80133250);
                getPos(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x14), &a);
                D_80133250.x += D_80133250.x - a.x;
                D_80133250.y -= 64;
                D_80133250.z += D_80133250.z - a.z;
                getPos(*D_801224C0, &b);
                getPos(**(uint8_t ***)(*(uint8_t **)(player + 8) + 0x18), &a);
                D_80133250.x += b.x - a.x;
                D_80133250.z += b.z - a.z;
            }
            func_800258D4(D_801369A0, 0, D_80133260);
        } else if (D_80136970.on && D_80136970.snd[0]) {
            vol = D_80136998 - (D_80136998 >> 3);
            func_800179D4(D_80136970.snd, 300, (vol << 16) + ((vol >> 1) << 8) + (vol >> 1));
            D_80136998 = vol;
            if (vol < 16)
                func_80017A38(D_80136970.snd);
        }
        h = *(int16_t *)(*(uint8_t **)(player + 0xC) + 0x10A);
        if (h >= -31999)
            D_80122520 = h;
        func_80013AF0(D_801224C0);
        SF_SCRATCHPAD_CALL(func_80078E94());
        if (D_801224B8)
            func_8008FA58(2, 0x17, 0, D_801224B8);
        if (D_801224BC && !(D_80122354 & 1) && D_80122530 < 2) {
            if (D_80122588 >= 9)
                func_8008FA58(0, 0xF, 0, D_801224BC);
            else
                func_8008FA58(0, 0xE, 0, D_801224BC);
            D_80122530++;
            D_80122524 = D_80122354;
        }
        if (D_80122530 && (uint32_t)(D_80122354 - D_80122524) > 20)
            D_80122530 = 0;
        if (D_80122374)
            func_80077D7C();
    }
    func_8002B608(0xE, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
