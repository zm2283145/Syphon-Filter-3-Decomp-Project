#include <stdint.h>

typedef struct {
    int16_t index;
    uint8_t reserved[30];
} CasAnimEntry;

typedef struct {
    int16_t key;
    uint8_t reserved[18];
} CasSequenceEntry;

typedef struct {
    int16_t index, sequence;
    uint8_t reserved04[5], count;
    uint8_t reserved0a[38];
} CasActionEntry;

extern CasActionEntry casRetailActions[];
extern CasAnimEntry casRetailAnimations[];
extern CasActionEntry *volatile gCASActionData;
extern CasAnimEntry *volatile gCASAnimData;
extern CasActionEntry *gCASActionList[149];
extern CasAnimEntry *gCASAnimDataList[185];
extern CasSequenceEntry *gCASAnimSeqList[];

/* Preserve the retail GCC register lifetimes without emitting instructions. */
#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))

void InitCasRetailTables(void)
{
    uint8_t frame[32];
    register int32_t i __asm__("$6") = 184;
    register CasAnimEntry **slot __asm__("$3") = gCASAnimDataList + 184;
    register CasAnimEntry *anim __asm__("$5");
    register int32_t firstAnimIndex __asm__("$3");
    register int32_t initialEndMarker __asm__("$2");
    register int32_t terminator __asm__("$6");
    register int32_t offset __asm__("$4");
    register CasAnimEntry **anims __asm__("$7");
    register int32_t actionOffset __asm__("$7");
    register CasActionEntry **actions __asm__("$10");
    register int32_t noSequence __asm__("$9");
    register CasSequenceEntry **sequences __asm__("$8");

    __asm__("" : "=m"(frame), "=r"(i), "=r"(slot) : "1"(i), "2"(slot));
    gCASActionData = casRetailActions;
    gCASAnimData = casRetailAnimations;
    do {
        *slot = 0;
        --i;
        --slot;
    } while (i >= 0);

    anim = gCASAnimData;
    KEEP(anim);
    firstAnimIndex = anim->index;
    KEEP(firstAnimIndex);
    initialEndMarker = -1;
    KEEP(initialEndMarker);
    if (firstAnimIndex != initialEndMarker) {
        terminator = -1;
        KEEP(terminator);
        anims = gCASAnimDataList;
        KEEP(anims);
        offset = 0;
        do {
            register CasAnimEntry *entry __asm__("$3") = (CasAnimEntry *)(offset + (uintptr_t)anim);
            KEEP(entry);
            offset += sizeof(*entry);
            anims[entry->index] = entry;
        } while (((CasAnimEntry *)(offset + (uintptr_t)anim))->index != terminator);
    }

    i = 0;
    KEEP(i);
    actions = gCASActionList;
    KEEP(actions);
    noSequence = -1;
    KEEP(noSequence);
    sequences = gCASAnimSeqList;
    KEEP(sequences);
    actionOffset = 0;
    KEEP(actionOffset);
    do {
        register CasActionEntry *action __asm__("$5");
        register CasActionEntry *entry __asm__("$3") = gCASActionData;
        register int32_t actionIndex __asm__("$2");
        register int32_t count __asm__("$4");
        register int32_t sequence __asm__("$2");
        KEEP(entry);
        entry = (CasActionEntry *)(actionOffset + (uintptr_t)entry);
        KEEP(entry);
        actionIndex = entry->index;
        KEEP(actionIndex);
        action = entry;
        KEEP(action);
        actions[actionIndex] = entry;
        sequence = action->sequence;
        action->count = 0;
        if (sequence == noSequence)
            goto nextAction;
        sequence = sequences[sequence][0].key;
        __asm__("" : "=r"(sequence) : "0"(sequence) : "$4");
        count = 0;
        if (sequence < 0) {
            KEEP(i);
            ++i;
            goto advanceCounter;
        }
        KEEP(count);
        ++count;
        KEEP(count);
        do {
            register int32_t index __asm__("$2") = count << 2;
            register int32_t seqIndex __asm__("$3");
            KEEP(index);
            seqIndex = action->sequence;
            KEEP(seqIndex);
            index += count;
            seqIndex <<= 2;
            seqIndex += (uintptr_t)sequences;
            KEEP(seqIndex);
            seqIndex = *(uintptr_t *)seqIndex;
            index <<= 2;
            seqIndex += index;
            KEEP(seqIndex);
            sequence = *(int16_t *)seqIndex;
            ++count;
        } while (sequence >= 0);
        action->count = count - 1;
nextAction:
        ++i;
advanceCounter:
        __asm__("" : : "r"(i) : "$2");
        actionOffset += sizeof(*action);
    } while (i < 149);
}

#undef KEEP
