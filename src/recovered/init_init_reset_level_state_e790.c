/* SF3 retail BIN/INIT.OVL +0xE790. Name is a guess: resets level-start globals and the
 * 12-entry table at 0x80123FC0, then calls two native initialisers. */
#include "sf2/recovered.h"

typedef struct InitTriple12View {
    int32_t first;
    int32_t second;
    int32_t third;
} InitTriple12View;

extern int16_t initHalf_80121944;
extern int16_t initHalf_80122234;
extern int32_t initWord_801219D0;
extern int32_t initWord_8012197C;
extern int32_t initWord_80121964;
extern int32_t initWord_80121968;
extern uint8_t initByte_8012196C;
extern int32_t initWord_80121970;
extern int32_t initWord_80121978;
extern int32_t initWord_801219DC;
extern uint8_t initByte_8012196D;
extern uint8_t initByte_8012196E;
extern int32_t initWord_80121A80;
extern int32_t initWord_80121948;
extern InitTriple12View initTable_80123FC0[12];
extern int32_t initWord_801219C8;
extern int16_t initObjectIndex_801219E2;
extern void InitNative_80019B6C(void);
extern void InitNative_800171D8(void);

void InitResetLevelState_E790(void)
{
    int32_t i;
    initHalf_80121944 = 0;
    initHalf_80122234 = 0;
    initWord_801219D0 = 0;
    initWord_8012197C = 0;
    initWord_80121964 = 0;
    initWord_80121968 = 0;
    initByte_8012196C = 1;
    initWord_80121970 = 0;
    initWord_80121978 = 0;
    initWord_801219DC = 0;
    initByte_8012196D = 0;
    initByte_8012196E = 0;
    initWord_80121A80 = 0;
    initWord_80121948 = 0;
    for (i = 132; i >= 0; i -= 12) {
        *(int32_t *)((uint8_t *)initTable_80123FC0 + i) = 0;
    }
    initWord_801219C8 = 0;
    initObjectIndex_801219E2 = -1;
    InitNative_80019B6C();
    InitNative_800171D8();
}

