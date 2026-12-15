#include <stdint.h>
#include <stddef.h>

/* TargetInitGobj: SF2 prototype SYPHON.MAP name (same 432-byte routine before TargetAcquireNext in
 * both games). Allocates and clears the 512-byte target record of a game object when none is given,
 * clears its 15 probability slots, points it at its mProbTable row and installs the probability
 * callback list for the mode (1/2: distance, crouch, LOS, motion, aiming; 3: no crouch; 0: none),
 * then resets the target state and stamps the current tick. iTargetProbLos/Motion/Aiming are the SF2
 * names of the callbacks in SF2 order; field names are guesses. */
typedef int (*TargetProbFn)(void);
typedef struct { uint8_t data[54]; } ProbRow;

typedef struct {
    int32_t id : 16;
    uint32_t active : 1;
    uint32_t f17 : 1;
    uint32_t f18 : 1;
    uint32_t f19 : 1;
    uint32_t f20 : 1;
    uint32_t rest : 11;
    TargetProbFn probFn[6];
    ProbRow *prob;
    int16_t probValue[15];
    uint8_t pad62[2];
    int16_t target0;
    int16_t target1;
    int16_t target2;
    uint8_t pad70[2];
    int16_t count;
    uint8_t pad74[146];
    int32_t timer0;
    int32_t timer1;
    int32_t tick;
    int32_t timer2;
    uint8_t pad236[276];
} TargetInfo;

extern uint32_t mProbTable[41];
extern int32_t gExeTick;
extern void *EGSMemMalloc(int size);
extern void *memset(void *dst, int c, unsigned int n);
extern int iTargetProbDistance(void);
extern int iTargetProbCrouch(void);
extern int iTargetProbLos(void);
extern int iTargetProbMotion(void);
extern int iTargetProbAiming(void);

void TargetInitGobj(uint8_t *gobj, TargetInfo *t, int mode)
{
    int i;

    if (t == NULL) {
        t = EGSMemMalloc(512);
        memset(t, 0, 512);
    }
    *(TargetInfo **)(gobj + 20) = t;
    for (i = 14; i >= 0; i--)
        t->probValue[i] = 0;
    /* Mode zero disables the probability callbacks. It still stores the
     * native address one row before the table, without indexing that row. */
    t->prob = (ProbRow *)((uintptr_t)mProbTable - sizeof(ProbRow) + (uint32_t)mode * sizeof(ProbRow));
    if (mode == 1)
        goto all;
    if (mode == 2) {
    all:
        t->probFn[0] = iTargetProbDistance;
        t->probFn[1] = iTargetProbCrouch;
        t->probFn[2] = iTargetProbLos;
        t->probFn[3] = iTargetProbMotion;
        t->probFn[4] = iTargetProbAiming;
        t->probFn[5] = NULL;
    } else if (mode == 3) {
        t->probFn[0] = iTargetProbDistance;
        t->probFn[1] = iTargetProbLos;
        t->probFn[2] = iTargetProbMotion;
        t->probFn[3] = iTargetProbAiming;
        t->probFn[4] = NULL;
    } else if (mode == 0) {
        t->probFn[0] = NULL;
    }
    t->timer1 = 0x80000000;
    t->timer0 = 0;
    t->count = 0;
    t->timer2 = 0;
    t->target0 = -1;
    t->target2 = -1;
    t->target1 = -1;
    t->f19 = 0;
    t->f17 = 0;
    t->f20 = 0;
    t->id = -1;
    t->active = 1;
    t->tick = gExeTick;
}
