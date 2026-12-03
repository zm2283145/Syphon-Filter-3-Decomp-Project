#include "sf3/recovered.h"

/* iFaceListCollectGameObjectPolys / iFaceListPrepare / iFaceListRevert: names from the SF2 SYPHON.MAP counterparts (same order and sizes 148/236/236; callees GetSp, iFaceListNegateY, iFacelistTransformEmdGameObjectFaces, GobjCollideLoop named from the same MAP). The calls run on the scratchpad stack unless GetSp() says the stack is already there; the switch uses the shared sequences of sf3/scratchpad.h with the call inside the asm block (arguments evaluated into registers first). Compiled with gcc-2.7.2-psx. */
#include "sf3/scratchpad.h"

extern int32_t GetSp(void);
extern void iFaceListNegateY(uint8_t *list, int32_t mode);
extern void iFacelistTransformEmdGameObjectFaces(uint8_t *gobj);
extern void GobjCollideLoop(uint8_t *gobj);

/* Two-argument call on the scratchpad stack, built from the shared ENTER/LEAVE sequences in
   sf3/scratchpad.h: the arguments are evaluated into registers before the stack switch. */
#ifdef SF_PS1_MATCHING
#define FACE_SCRATCHPAD_CALL2(fn, a, b)                                      \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tmove $5, %1\n\tjal " #fn "\n\t"        \
                      SF_SCRATCHPAD_STACK_LEAVE_ASM                 \
                      : : "r" (a), "r" (b)                                   \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define FACE_SCRATCHPAD_CALL2(fn, a, b) fn(a, b)
#endif

#ifdef SF_PS1_MATCHING
#define FACE_SCRATCHPAD_CALL1(fn, a)                                         \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tjal " #fn "\n\t"                       \
                      SF_SCRATCHPAD_STACK_LEAVE_ASM                          \
                      : : "r" (a)                                            \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define FACE_SCRATCHPAD_CALL1(fn, a) fn(a)
#endif

void iFaceListCollectGameObjectPolys(uint8_t *gobj)
{
    if (gobj) {
        if (GetSp() > 0) {
            iFacelistTransformEmdGameObjectFaces(gobj);
        } else {
            FACE_SCRATCHPAD_CALL1(iFacelistTransformEmdGameObjectFaces, gobj);
        }
        FACE_SCRATCHPAD_CALL1(GobjCollideLoop, gobj);
    }
    SF_LOAD_DELAY_NOP();
}
void iFaceListPrepare(uint8_t *gobj)
{
    uint8_t *camera;
    if (gobj) {
        camera = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xf8)) + 0x1a8;
        if (GetSp() > 0) {
            iFaceListNegateY(*(uint8_t **)(gobj + 8), 1);
        } else {
            gobj = *(uint8_t **)(gobj + 8);
            FACE_SCRATCHPAD_CALL2(iFaceListNegateY, gobj, 1);
        }
        if (GetSp() > 0) {
            iFaceListNegateY(camera, 1);
        } else {
                FACE_SCRATCHPAD_CALL2(iFaceListNegateY, camera, 1);
        }
    }
    SF_LOAD_DELAY_NOP();
}
void iFaceListRevert(uint8_t *gobj)
{
    uint8_t *camera;
    if (gobj) {
        camera = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xf8)) + 0x1a8;
        if (GetSp() > 0) {
            iFaceListNegateY(*(uint8_t **)(gobj + 8), 0);
        } else {
            gobj = *(uint8_t **)(gobj + 8);
            FACE_SCRATCHPAD_CALL2(iFaceListNegateY, gobj, 0);
        }
        if (GetSp() > 0) {
            iFaceListNegateY(camera, 0);
        } else {
                FACE_SCRATCHPAD_CALL2(iFaceListNegateY, camera, 0);
        }
    }
    SF_LOAD_DELAY_NOP();
}