/* SF3 unit: title_leave_level | iLeaveLevel */
#include "sf3/recovered.h"

void iLeaveLevel(void)
{
    InterfaceForceOff(0, 0);
}

/* SF3 unit: title2_query_2a58 | iQuery */
/* SF3 retail BIN/TITLE2.OVL +0x2A58: iQuery, the query-window setup, a
 * 432-byte .text. Name from the SF2 title overlay manifest and the existing
 * TITLE2 rows that link it at 0x801533A8; no SF1/SF2 source, written from
 * the retail disassembly. */
#include "sf2/recovered.h"

extern int32_t mTitleMode;
extern int32_t mNewMenu;
extern uint8_t *mData;
extern int32_t D_8015CC08;
extern int32_t D_8015CC18;
extern uint8_t *D_8015CC1C;
extern int32_t mQueryType;
extern void (*mQueryCallback)(int32_t choice);
extern uint32_t D_80150E38[];
extern uint8_t D_8015E72C[];
extern void iTitlePushMode(int32_t mode);
extern void iRemoveWindows(void);

void iQuery(int32_t query, int32_t type, int32_t unused,
                          void (*callback)(int32_t choice))
{
    int32_t mode = mTitleMode;
    SfAddress bits = (SfAddress)(uintptr_t)D_80150E38;
    int32_t bit = mode;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    int32_t window;

    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    if (!(((const uint32_t *)(uintptr_t)bits)[word_index] & mask))
        return;
    if (mode != 1) {
        iTitlePushMode(1);
    } else {
        if (query == D_8015CC08)
            return;
        iRemoveWindows();
        mNewMenu = mode;
    }
    InterfaceSetMode(0, 10);
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mQueryCallback = callback;
    D_8015CC08 = query;
    mQueryType = type;
    *(int32_t *)(mData + 0x8004) = window;
    switch ((uint32_t)type) {
    case 0:
        break;
    case 1:
        D_8015CC18 = 0;
        D_8015CC1C = D_8015E72C;
        break;
    case 4:
        D_8015CC18 = 0;
        D_8015CC1C = 0;
        break;
    case 2:
        D_8015CC18 = 1;
        D_8015CC1C = 0;
        break;
    }
}
/* SF3 unit: title_remove_windows | iRemoveWindows */
#include "sf3/recovered.h"
#include "title_card.inc"

extern TitleCardData *mData;

void iRemoveWindows(void)
{
    int32_t index;

    for (index = 0; index < 7; index++) {
        int32_t window = mData->windows[index];
        if (window != TITLE_NO_WINDOW)
            TextRemoveWindowNow((uint32_t)window);
        /* Slot zero keeps its handle even after removal. */
        if (index != 0)
            mData->windows[index] = TITLE_NO_WINDOW;
    }
}

/* SF3 unit: title_init_data | iTitleInit */
#include "sf3/recovered.h"
#include "title_card.inc"

void iTitleInit(TitleCardData *data)
{
    int32_t index;

    EGSMiscMemset((uint32_t *)data, 0, 0x1D524);
    for (index = 0; index < 7; index++)
        data->windows[index] = TITLE_NO_WINDOW;
    data->queryWindows[0] = TITLE_NO_WINDOW;
    data->queryWindows[1] = TITLE_NO_WINDOW;
    data->cardState = 6;
}

/* SF3 unit: title_operation_queue | iOperationFlush iOperationNext iOperationPop iOperationPush */
#include "sf3/recovered.h"
#include "title_card.inc"

extern uint32_t mCardFailedCallback;
extern uint32_t mCardSuccessCallback;
extern TitleCardData *mData;

/* Retail addresses the tail from mData but indexes entries from the queue. */
void iOperationPush(int32_t operation)
{
    TitleCardData *state = mData;
    TitleOperationQueue *queue = &state->queue;

    ++state->queue.end;
    if (state->queue.end >= TITLE_CARD_QUEUE_SIZE)
        state->queue.end = 0;
    queue->operations[state->queue.end] = operation;
}

int32_t iOperationPop(void)
{
    TitleCardData *state = mData;
    TitleOperationQueue *queue = &state->queue;

    if (queue->current == state->queue.end)
        return TITLE_CARD_NO_OPERATION;
    ++queue->current;
    if (queue->current >= TITLE_CARD_QUEUE_SIZE)
        queue->current = 0;
    return queue->operations[queue->current];
}

void iOperationFlush(void)
{
    mCardSuccessCallback = 0;
    mCardFailedCallback = 0;
    mData->queue.current = -1;
    mData->queue.end = -1;
}

int32_t iOperationNext(void)
{
    TitleCardData *state = mData;
    TitleOperationQueue *queue = &state->queue;
    int32_t next;

    /* Unlike Pop, the retail peek does not see pending entries across a wrap. */
    if (queue->current < state->queue.end) {
        next = queue->current + 1;
        if (next >= TITLE_CARD_QUEUE_SIZE)
            next = 0;
        return queue->operations[next];
    }
    return TITLE_CARD_NO_OPERATION;
}

/* SF3 unit: title_restart | iTitleRestart */
#include "sf3/recovered.h"

extern uint8_t mUsesMemCard[];
extern int32_t mTitleMode;
extern uint32_t mCardSuccessCallback;
extern uint32_t mCardFailedCallback;
extern void iOperationFlush(void);
extern void iTitlePopMode(void);

void iTitleRestart(void)
{
    int32_t bit;
    uint32_t address;
    uint32_t alignment;
    uint32_t mask;
    uint32_t align_mask;
    uint32_t word;
    uint32_t bit_index;
    int32_t word_index;

    iOperationFlush();
    align_mask = ~3u;
    mask = 1;
    while (1) {
        address = (uint32_t)mUsesMemCard;
        bit = mTitleMode;
        alignment = address & 3;
        if (alignment != 0) {
            bit += alignment * 8;
            address &= align_mask;
        }
        word_index = bit >> 5;
        bit_index = bit & 31;
        word = ((uint32_t *)address)[word_index];
        if (!(word & (mask << bit_index)))
            break;
        iTitlePopMode();
    }
    mCardSuccessCallback = 0;
    mCardFailedCallback = 0;
}

/* SF3 unit: title_card_wait | iCardWaitForCompletion */
#include "sf3/recovered.h"

extern int32_t MemCardSync(int32_t mode, int32_t *command, int32_t *result);
extern void iCardCheckError(int32_t result);

int32_t iCardWaitForCompletion(void)
{
    int32_t command;
    int32_t result;

    if (MemCardSync(0, &command, &result) > 0) {
        iCardCheckError(result);
        return result == 0;
    }
    return 1;
}

/* SF3 unit: title_card_write_file | iCardWriteFile */
#ifdef SF_PS1_MATCHING
#define iSaveFailed iTitleOpenWindowB
#endif
#include "sf3/recovered.h"

extern int32_t iCardWaitForCompletion(void);
extern void iTitlePushMode(int);
extern void iOperationPush(int);
extern void iSaveFailed(void);
extern void (*mCardFailedCallback)(void);
extern void iTitleRestart(void);

void iCardWriteFile(int ready)
{
    if (ready) {
        iCardWaitForCompletion();
        iTitlePushMode(5);
        iOperationPush(3);
        iOperationPush(7);
        mCardFailedCallback = iSaveFailed;
    } else {
        iTitleRestart();
    }
}

/* SF3 unit: title_execute_namer | iExecuteNamer */
#include "sf2/recovered.h"
#include "title_card.inc"

/* SF3 retail BIN/TITLE.OVL +0x3EC0 and BIN/TITLE2.OVL +0x4AE4: iExecuteNamer, 296 bytes each.
 * Ported unchanged from SF2 src/recovered/title_overlay_execnamer.c (SF2 TITLE.OVL +0x4BA8);
 * each manifest row links the names at its own overlay addresses. */

void iExecuteNamer(void)
{
    extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);
    extern void iQuery(void *, int, int, int);
    extern void iTitlePopMode(void);
    extern int32_t iCardFileExist(void);
    extern void iCardCheckError(int32_t error);
    extern void titleBeginLevel(int32_t level);
    extern uint8_t mFilenameLetters[][4];
    extern uint8_t *mData;
    extern SfAddress mStrings;
    int32_t last = -1;
    int32_t i;

    SysPlaySong(5, 1, 0, 0);
    for (i = 0; i < 8; i++) {
        uint8_t c = mFilenameLetters[i][1];

        if (c == '_') {
            mData[i + TITLE_EDITABLE_NAME] = ' ';
        } else {
            mData[i + TITLE_EDITABLE_NAME] = c;
            last = i;
        }
    }
    if (last >= 0) {
        last++;
        if (last < 8)
            mData[last + TITLE_EDITABLE_NAME] = 0;
        iTitlePopMode();
        if (iCardFileExist())
            iCardCheckError(6);
        else
            titleBeginLevel(5);
    } else {
        iQuery((void *)(uintptr_t)(&mStrings)[105], 1, 0, 0);
    }
}

/* SF3 unit: title_execute_level | iExecuteLevel */
#include "sf3/recovered.h"

extern int32_t titleModeWord;
extern int32_t titleLevelStartState;
extern int32_t titleSelectedLevel;
extern void titleBeginLevel(int32_t level);
extern void titleFinishLevelSelection(int32_t mode);

void iExecuteLevel(void)
{
    titleLevelStartState = 0;
    titleSelectedLevel = titleModeWord;
    titleBeginLevel(11);
    titleFinishLevelSelection(0);
}

/* SF3 unit: title_i_update_level | iUpdateLevel */
/* TITLE +0x5590 and TITLE2 +0x7D54: mode 9 update callbacks, referenced
 * by table fields +0x6C1C and +0xC4CC respectively. Both independent
 * native entries are empty, as is SF2 iUpdateLevel (SYPHON.MAP and
 * committed title_overlay_round12.c). Return values are ignored. */
void iUpdateLevel(void)
{
}

/* SF3 unit: title_setup_namer | iSetupNamer */
#include "sf3/recovered.h"

typedef struct FilenameLetter {
    uint8_t bytes[4];
} FilenameLetter;

extern const FilenameLetter mFilenameLettersDefault[1];
extern FilenameLetter mFilenameLetters[8];
extern int32_t mTitleModeStackDepth;

void iSetupNamer(void)
{
    int i = 0;
    const FilenameLetter *source = mFilenameLettersDefault;
    FilenameLetter *target = mFilenameLetters;

    for (; i < 8; i++)
        *target++ = *source;
    mTitleModeStackDepth = 0;
}

/* SF3 unit: title_i_leave_query | iLeaveQuery */
/* TITLE +0x55E8 and TITLE2 +0x7DAC: mode 1 leave callbacks, referenced
 * by table fields +0x6B20 and +0xC3D0 respectively. Both independent
 * native entries are empty, as is SF2 iLeaveQuery (SYPHON.MAP and
 * committed title_overlay_round12.c). Return values are ignored. */
void iLeaveQuery(void)
{
}

/* SF3 unit: title_initialize_save | iInitializeSave */
#include "sf3/recovered.h"

extern int32_t titleModeWord;
extern void titleContinueSaveInitialization(void);

void iInitializeSave(void)
{
    titleModeWord = 1;
    titleContinueSaveInitialization();
}

