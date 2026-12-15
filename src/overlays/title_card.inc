#include <stdint.h>
#include <stddef.h>

/* TITLE and TITLE2 have separate entry points. Keep the offset labels used
 * by the retail and PAL link maps while naming their roles in C. */
#ifdef SF_PS1_MATCHING
#define TitleRebuildQueryWindows  TitleFunction_00D10
#define Title2RebuildQueryWindows Title2Function_01C0C
#define TitleEncodeCardTitle      TitleFunction_026E4
#define Title2EncodeCardTitle     Title2Function_036B8
#define TitleBeginCardSave        TitleFunction_02954
#define Title2BeginCardSave       Title2Function_03928
#define TitleRunCardOperation     TitleFunction_02D98
#define Title2RunCardOperation    Title2Function_03D3C
#define TitlePollCard             TitleFunction_0316C
#define Title2PollCard            Title2Function_04124
#define titleQueryRects           D_80150B60
#define title2QueryRects          D_80150E48
#define titleGameIcon             D_80156F38
#define titleSettingsIcon         D_80157138
#define title2GameIcon            D_8015C7E8
#define title2SettingsIcon        D_8015C9E8
#define titleGameNameFormat       D_80150D54
#define title2GameNameFormat      D_8015106C
#define titleSettingsName         D_8015E974
#define titleCardWritePrompt      D_8015E8E0
#define titleCardReadPrompt       D_8015E8DC
#define titleCardDirectoryPrompt  D_8015E8D8
#define titleUsedBlocks           D_80158DC0
#define title2UsedBlocks          D_8015E5F8
#endif

enum {
    TITLE_CARD_DIRECTORY = 1,
    TITLE_CARD_READ = 2,
    TITLE_CARD_WRITE = 3,
    TITLE_CARD_BEGIN_SAVE = 4,
    TITLE_CARD_READ_BACK = 7,
    TITLE_CARD_NO_OPERATION = 8,
    TITLE_CARD_ICON_BYTES = 0x200,
    TITLE_CARD_QUEUE_SIZE = 10,
    TITLE_NO_WINDOW = -1
};

typedef struct TitleOperationQueue {
    int16_t current;
    int16_t end;
    int32_t operations[TITLE_CARD_QUEUE_SIZE];
} TitleOperationQueue;

/* Partial view of mData. The editable name starts 12 bytes into the card
 * filename. iTitleInit clears both query handles independently of windows. */
typedef struct TitleCardData {
    uint8_t unknown0000[4];
    uint8_t saveBuffer[0x4000];
    uint8_t readBackBuffer[0x4000];
    int32_t windows[7];
    uint8_t unknown8020[0x9A38 - 0x8020];
    uint8_t fileName[0x9A50 - 0x9A38];
    TitleOperationQueue queue;
    int32_t cardState;
    int32_t retryCount;
    int32_t transferSize;
    int32_t fileOffset;
    uint8_t unknown9A8C[4];
    int32_t queryWindows[2];
} TitleCardData;

typedef struct TitleQueryRect {
    int32_t x, y, width, height;
} TitleQueryRect;

typedef struct TitleCardIcon {
    uint32_t header;
    /* GCC 2.7 trailing array: the title starts four bytes into the icon block. */
    uint16_t title[0];
} TitleCardIcon;

enum {
    TITLE_NAME_PREFIX = 12,
    TITLE_EDITABLE_NAME = offsetof(TitleCardData, fileName) + TITLE_NAME_PREFIX
};

/* Direct field stores let PSX GCC hoist the next prompt load across the
 * store. Keep the byte-based access for these words, using the same layout. */
#define TITLE_WORD(data, field) (*(int32_t *)((uint8_t *)(data) + offsetof(TitleCardData, field)))
