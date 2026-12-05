/* iFinishElevatorDoorsInit and ELEVATORObjInit: ported from SF2 src/recovered/overlay_sweep_round8.c (SF2 INIT
 * +0x6E74/+0x6F4C, 216 + 368 bytes; SF2 main 7e9def8) onto SF3 INIT +0x6EB0/+0x6F88; bodies unchanged. They share
 * one .text, since the 216-byte routine is followed directly by ELEVATORObjInit. */
#include "sf2/recovered.h"

/* iFinishElevatorDoorsInit: January SYPHON.MAP name. Walks the chained door objects of an elevator and marks each
 * linked door as closed and hidden. */
void iFinishElevatorDoorsInit(uint8_t *obj) {
    typedef struct { uint8_t b0 : 1; uint8_t r0 : 7; uint8_t count : 7; uint8_t flag : 1; } ElevatorDoorBits;
    int32_t i;
    uint8_t *o, *p;
    i = *(int16_t *)(obj + 2);
    for (i = *(int32_t *)(gameObjectsInfo + i * 0x4C + 0x30); i != -1; i = *(int32_t *)(gameObjectsInfo + i * 0x4C + 0x30)) {
        o = (uint8_t *)gGobjArray[i];
        if (o[0x26] != 8 || !(o[1] & 0x80)) break;
        ((ElevatorDoorBits *)o)->b0 = 1;
        ((ElevatorDoorBits *)o)->count = 0;
        (*(uint8_t **)(o + 8))[0xA] |= 0x40;
    }
}

/* ELEVATORObjInit: January SYPHON.MAP name. Sets object type 0xC, initialises the model and path when present, and
 * records the path point count in byte +1. */
void ELEVATORObjInit(uint8_t *obj) {
    extern uint8_t *gameObjectsModelInfo;
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(uint8_t *, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern int32_t PathGetNumPoints(uint8_t *);
    
    obj[0x26] = 0xC;
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C) * 0x14 + 4) != 0) {
        InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        (*(uint8_t **)(obj + 8))[0xB] &= 0xFE;
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(obj + 8) + 0x10) + 0x14) = 0xA6;
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(uint8_t **)(obj + 8) + 0xC, 0);
        PathSetupEX(obj, 1);
        if (*(int32_t *)(obj + 0xC) != 0) {
            obj[1] |= 0x80;
            PathSetPositionToPoint(obj, 0);
            obj[1] &= 0x80;
            obj[1] |= (obj[1] & 0x80) ? (PathGetNumPoints(obj) & 0x7F) : 1;
            goto store;
        }
    }
    obj[1] &= 0x7F;
store:
    *(int32_t *)(obj + 4) = 0;
    obj[0] &= 0x45;
    obj[0x27] |= 4;
}
