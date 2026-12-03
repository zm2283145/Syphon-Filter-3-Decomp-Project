#include "sf3/recovered.h"

/* FriendlyGobjEdgeProcess: name from the SF2 prototype SYPHON.MAP (SF2 0x800B8198, 816 bytes; same callees GetSp and iFriendlyGobjEdgeProcess, follows it in both games). Mode switch uses the jump table at 0x8010E27C (second half of the data agent's jtbl_8010E22C). Scratchpad stack call via the shared sf3/scratchpad.h ENTER/LEAVE sequences (listed in INLINE-ASM-FUNCTIONS.txt). */

/* FriendlyGobjEdgeProcess: name from the SF2 prototype SYPHON.MAP (SF2 0x800B8198, 816 bytes: same
   callees GetSp + iFriendlyGobjEdgeProcess, follows iFriendlyGobjEdgeProcess in both games; SF3 adds
   a call to the guessed iFriendlyGobjEdgeObjectIsMoving at 0x800C0BFC). For player 1 or 2 it runs
   iFriendlyGobjEdgeProcess (on the scratchpad stack unless GetSp() says the stack is already there),
   then, when the edge mode is enabled for the object, picks the matching edge record (switch, jump
   table 0x8010E27C) and optionally copies it into the object's grab-edge state (mode 6 also copies it
   into the camera data). Returns 1 when an edge was found. Work-area layout partial. */
#include "sf3/scratchpad.h"

#ifdef SF_PS1_MATCHING
#define FRIENDLY_SCRATCHPAD_CALL2(fn, a, b)                                  \
    __asm__ volatile (SF_SCRATCHPAD_STACK_ENTER_ASM "\n\t"                   \
                      "move $4, %0\n\tmove $5, %1\n\tjal " #fn "\n\t"        \
                      SF_SCRATCHPAD_STACK_LEAVE_ASM                          \
                      : : "r" (a), "r" (b)                                   \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",     \
                        "$25", "$31", "memory")
#else
#define FRIENDLY_SCRATCHPAD_CALL2(fn, a, b) fn(a, b)
#endif

typedef struct SfFepVec {
    int32_t v[4];
} SfFepVec;

typedef struct SfFepEdge {
    SfFepVec p0;
    uint8_t pad_10[16];
    SfFepVec p1;
    SfFepVec p2;
    uint8_t pad_40[8];
    SfFepVec a;
    int32_t b[3];
    uint8_t pad_64[4];
    int32_t kind_68;
} SfFepEdge;

typedef struct SfFepGrabData {
    SfFepVec p0;
    SfFepVec p1;
    SfFepVec p2;
    SfFepVec a;
    int32_t d[3];
    int32_t pad_e4;
    int32_t kind_e8;
} SfFepGrabData;

typedef struct SfFepGrab {
    uint8_t pad_000[152];
    SfFepGrabData data;
} SfFepGrab;

typedef struct SfFepState {
    uint8_t pad_000[340];
    uint32_t edge_modes;
    uint8_t *grab;
} SfFepState;

extern uint8_t *gPlayerInfo[];
extern uint8_t *mFriendlyPlayer2[] __asm__("gPlayerInfo+0x594");
extern int32_t GetSp(void);
extern void iFriendlyGobjEdgeProcess(uint8_t *gobj, int32_t mode);
extern uint8_t iFriendlyGobjEdgeObjectIsMoving(SfFepEdge *edge);

int32_t FriendlyGobjEdgeProcess(uint8_t *gobj, int32_t mode, uint8_t copy)
{
    SfFepEdge *edge = 0;
    int32_t kind = 0;
    uint8_t *work = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 288) + 12532;
    SfFepState *state;
    SfFepGrab *grab;

    if (gobj != gPlayerInfo[0] && gobj != mFriendlyPlayer2[0]) {
        goto fail;
    }
    if (mode == 14) {
        kind = 1;
        mode = 5;
    } else if (mode == 13) {
        kind = 2;
        mode = 5;
    } else if (mode == 5) {
        kind = 3;
    }
    if (GetSp() > 0) {
        iFriendlyGobjEdgeProcess(gobj, mode);
    } else {
        FRIENDLY_SCRATCHPAD_CALL2(iFriendlyGobjEdgeProcess, gobj, mode);
    }
    state = *(SfFepState **)(gobj + 12);
    if (!(state->edge_modes & (1 << mode))) {
        goto fail;
    }
    if (!gobj) {
        goto fail;
    }
    if (!state) {
        goto fail;
    }
    if (!state->grab) {
        goto fail;
    }
    grab = (SfFepGrab *)state->grab;
    switch (mode) {
    case 2:
        if (work[176]) {
            edge = (SfFepEdge *)(work + 180);
        }
        break;
    case 3:
        if (work[472]) {
            edge = (SfFepEdge *)(work + 476);
        }
        break;
    case 4:
        if (work[768]) {
            edge = (SfFepEdge *)(work + 772);
        }
        break;
    case 5:
        if ((kind == 1 && ((*(SfFepState **)(gobj + 12))->edge_modes & 0x4000))
            || (kind == 2 && ((*(SfFepState **)(gobj + 12))->edge_modes & 0x2000))
            || kind == 3) {
            if (work[1064]) {
                edge = (SfFepEdge *)(work + 1068);
            }
        }
        break;
    case 21:
        if (work[1360]) {
            edge = (SfFepEdge *)(work + 1364);
        }
        break;
    case 6:
        if (work[1656]) {
            edge = (SfFepEdge *)(work + 1660);
        }
        break;
    }
    if (!edge) {
        goto fail;
    }
    if ((mode == 4 || mode == 21) && iFriendlyGobjEdgeObjectIsMoving(edge)) {
        goto fail;
    }
    if (!edge) {
        goto fail;
    }
    if (copy) {
        grab->data.p0 = edge->p0;
        grab->data.p1 = edge->p1;
        grab->data.p2 = edge->p2;
        grab->data.a = edge->a;
        grab->data.d[0] = edge->b[0] - edge->a.v[0];
        grab->data.d[1] = edge->b[1] - edge->a.v[1];
        grab->data.d[2] = edge->b[2] - edge->a.v[2];
        grab->data.kind_e8 = edge->kind_68;
        if (mode == 6) {
            *(SfFepGrabData *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 244) + 616) = grab->data;
        }
    }
    return 1;
fail:
    return 0;
}