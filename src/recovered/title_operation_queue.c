#include "sf3/recovered.h"

void iOperationPush(int32_t operation)
{
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        uint16_t end;
    } TitleOperationState;
    extern uint8_t *mData;
    TitleOperationState *state = (TitleOperationState *)mData;
    int16_t *current = (int16_t *)((uint8_t *)state + 0x9A50);

    ++state->end;
    if ((int16_t)state->end >= 10)
        state->end = 0;
    ((int32_t *)(current + 2))[(int16_t)state->end] = operation;
}

int32_t iOperationPop(void)
{
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        int16_t end;
    } TitleOperationState;
    extern uint8_t *mData;
    uint8_t *state = mData;
    int16_t *current = (int16_t *)(state + 0x9A50);
    TitleOperationState *operation_state = (TitleOperationState *)state;

    if (*current == operation_state->end)
        return 8;
    ++*current;
    if (*current >= 10)
        *current = 0;
    return ((int32_t *)(current + 2))[*current];
}

void iOperationFlush(void)
{
    typedef struct TitleGameState {
        uint8_t previous[0x9A50];
        int16_t operation_a;
        int16_t operation_b;
    } TitleGameState;
    extern uint8_t *mData;
    extern uint32_t mCardSuccessCallback;
    extern uint32_t mCardFailedCallback;

    mCardSuccessCallback = 0;
    mCardFailedCallback = 0;
    ((TitleGameState *)mData)->operation_a = -1;
    ((TitleGameState *)mData)->operation_b = -1;
}

int32_t iOperationNext(void)
{
    extern uint8_t *mData;
    uint8_t *state = mData;
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        int16_t end;
    } TitleOperationState;
    int16_t *current = (int16_t *)(state + 0x9A50);
    TitleOperationState *operation_state = (TitleOperationState *)state;
    int32_t next;

    if (*current < operation_state->end) {
        next = *current + 1;
        if (next >= 10)
            next = 0;
        return ((int32_t *)(current + 2))[next];
    }
    return 8;
}
