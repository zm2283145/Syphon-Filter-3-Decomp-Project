/* SF3 unit: stream_init | InitStreamRequests */
#include "sf3/recovered.h"

void InitStreamRequests(void)
{
    int32_t index;
    sf3_stream_texture_cache[0] =
        (SfAddress)(uintptr_t)sf3_stream_texture_cache_base;
    sf3_current_stream_request = 0;
    sf3_stream_run_head = 0;
    sf3_stream_pause_head = 0;
    for (index = 0; index < SF_STREAM_SLOT_COUNT; ++index) {
        sf3_stream_requests[index].request.availability = SF_STREAM_FREE;
        sf3_stream_requests[index].slotIndex = index;
    }
}

/* SF3 unit: stream_request | StreamRequest */
#include "sf3/recovered.h"

SfStreamRequestView *StreamRequest(SfAddress destination, uint32_t sector,
                                   uint32_t sectors, uint32_t kind,
                                   void (*done)(SfStreamRequestView *),
                                   uint32_t context)
{
    SfListNode *node =
        (SfListNode *)(uintptr_t)(sf3_stream_state[0] == 0 ?
            sf3_stream_run_head : sf3_stream_pause_head);
    SfListNode *last = 0;
    SfStreamRequestView *request;
    int32_t index;
    /* Only the active queue participates in duplicate detection. The
     * destination and context identify a request, not the sector range. */
    while (node) {
        SfStreamRequestView *existing =
            (SfStreamRequestView *)(uintptr_t)node->value;
        last = node;
        if (existing->destination == destination && existing->context == context)
            return 0;
        node = (SfListNode *)(uintptr_t)last->next;
    }
    request = 0;
    for (index = 0; index < SF_STREAM_SLOT_COUNT; ++index) {
        if (sf3_stream_requests[index].request.availability != SF_STREAM_BUSY) {
            request = &sf3_stream_requests[index].request;
            request->destination = destination;
            request->sector = sector;
            request->sectors = sectors;
            request->context = context;
            request->dispatch = (SfAddress)(uintptr_t)done;
            request->completion = 0;
            request->availability = SF_STREAM_BUSY;
            request->kind = kind;
            break;
        }
    }
    if (sf3_stream_state[0] == 0)
        EGSListAddToEnd(&sf3_stream_run_head, last, (SfAddress)(uintptr_t)request);
    else
        EGSListAddToEnd(&sf3_stream_pause_head, last, (SfAddress)(uintptr_t)request);
    if (request->kind != 0)
        CheckStreamRequests(0);
    return request;
}

/* SF3 unit: data_stream_callback | DataStreamCallback */
#include "sf3/recovered.h"

void DataStreamCallback(SfStreamRequestView *request)
{
    uint32_t context;
    if (request->completion != 0)
        ((void (*)(uint32_t))(uintptr_t)request->completion)(request->context);
    context = request->context;
    if ((context >> 24) == 255)
        sf3_stream_overlay = (uint8_t)context;
}

/* SF3 unit: data_stream | DataStream */
#include "sf3/recovered.h"

SfStreamRequestView *DataStream(SfAddress destination, uint32_t sector,
                                uint32_t sectors, uint32_t context,
                                SfAddress completion)
{
    SfStreamRequestView *request;
    request = StreamRequest(destination, sector, sectors, 0,
                            DataStreamCallback, context);
    request->completion = completion;
    return request;
}

/* SF3 unit: stream_overlay | StreamOverlay */
#include "sf3/recovered.h"

int32_t StreamOverlay(const char *name, SfAddress destination, uint32_t capacity,
                      uint32_t context, SfAddress completion)
{
    SfCdFileInfo entry;
    uint32_t rounded;
    if (EGSFileSearchCD(&entry, name) == 0)
        return 0;
    rounded = entry.size;
    rounded = ((rounded + 2047u) >> 11) << 11;
    if (capacity < rounded)
        return 0;
    DataStream(destination, (uint32_t)CdPosToInt((const uint8_t *)&entry),
               rounded >> 11, context, completion);
    return 1;
}

/* SF3 unit: stream_lock | StreamLock */
#include "sf3/recovered.h"

int32_t StreamLock(void)
{
    if (!sf3_terrain_stream_pause) {
        if (!(sf3_stream_state[0] == 0 ?
              sf3_stream_run_head : sf3_stream_pause_head)) {
            PauseTerrainStream();
            return 1;
        }
    }
    return 0;
}

/* SF3 unit: stream_synchronous | StreamSynchronous */
#include "sf3/recovered.h"

/* Adapted from the SF2 repository source (src/recovered/streaming_control.c); name from the SF2 SYPHON.MAP.
 * SF3 adds the XA stop (when not paused) and UnpauseTerrainStream before the SF2 wait loop.
 * gSystemState is declared unsized so it keeps absolute (lui) addressing. */
extern int32_t gSystemState[];
extern SfAddress gStreamReqListRun, gStreamReqListPause;
void SysStopXA(void);
void UnpauseTerrainStream(void);

void StreamSynchronous(void)
{
    extern int32_t gSystemStateFirst[] __asm__("gSystemState+0");

    if (gSystemStateFirst[0] == 0) {
        SysStopXA();
    }
    UnpauseTerrainStream();
    while (gSystemState[0] == 0 ? gStreamReqListRun : gStreamReqListPause) {
        CheckStreamRequests(0);
        CheckStreamRequests(0);
    }
}
/* SF3 unit: streaming_hog | OpenHogForStreaming StreamHogBlock */
#include "sf3/recovered.h"

int32_t OpenHogForStreaming(const char *name, SfHogSectorHeaderView *header)
{
    SfCdFileInfo entry;
    register int32_t status __asm__("$2");
    if (EGSFileSearchCD(&entry, name) != 0) {
        sf3_stream_hog_header = (SfAddress)(uintptr_t)header;
        sf3_stream_hog_sector = (uint32_t)CdPosToInt((const uint8_t *)&entry);
        status = 0;
    } else
        status = 5;
    __asm__("" : "=r"(status) : "0"(status));
    return status;
}

int32_t StreamHogBlock(const char *name, SfAddress destination, uint32_t capacity,
                       uint32_t context, SfAddress completion)
{
    uint32_t offset;
    uint32_t size;
    if ((uint8_t)EGSHogGetBlockInfoFromHeader(
            (SfHogSectorHeaderView *)(uintptr_t)sf3_stream_hog_header,
            name, &offset, &size) == 0)
        return 5;
    if (context == 0xcd00cd00u)
        size = capacity;
    else if (capacity < size)
        return 31;
    DataStream(destination, sf3_stream_hog_sector + (offset >> 11), size >> 11,
               context, completion);
    return 0;
}

/* SF3 unit: stream_flush_all | FlushAllStreamRequests FlushStreamReqList iStopCD */
#include "sf3/recovered.h"

void FlushStreamReqList(SfAddress *list)
{
    SfListNode *node = (SfListNode *)(uintptr_t)*list;
    while (node) {
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)node->value;
        EGSListRemove(list, node);
        request->availability = SF_STREAM_FREE;
        node = next;
    }
}

void FlushAllStreamRequests(void)
{
    CdControlF(9, 0);
    FlushStreamReqList(sf3_stream_state[0] == 0 ?
                      &sf3_stream_run_head : &sf3_stream_pause_head);
    sf3_current_stream_request = 0;
    sf3_terrain_stream_pause = 0;
}

void iStopCD(void)
{
    uint8_t parameter = 0;
    CdControlB(14, &parameter, sf3_stream_cd_result);
    CdControlB(8, &parameter, sf3_stream_cd_result);
    CdSync(0, sf3_stream_cd_result);
}

/* SF3 unit: swap_cancel | SwapCancel */
#include "sf3/recovered.h"

/* SwapCancel: name from the SF2 SYPHON.MAP counterpart (iStopCD neighbour, same size 88); gInterface/gSystemState from the same MAP. Declaring gSystemState as a plain scalar lets gcc schedule its load above the gInterface store, as retail does. Compiled with gcc-2.7.2-psx. */

typedef struct SfInterfaceView {
    int32_t word_00[4];
    int32_t swap_window_10;
} SfInterfaceView;

extern SfInterfaceView gInterface;
extern int32_t gSystemState;
void SwapCancel(void)
{
    TextRemoveWindowNow(gInterface.swap_window_10);
    gInterface.swap_window_10 = -1;
    if (gSystemState == 13)
        SysStatePop();
}

/* SF3 unit: swap_exec | SwapExec */
#include "sf3/recovered.h"

/* SwapExec: SYPHON.MAP name by position (SwapCancel, SwapExec, SwapStart order as in SF2). Polls the CD shell during a disc swap: CdSync/CdControl status, 'open the lid' and 'insert disc' messages (gStringTable[32/34/35]), CdGetDiskType check, then iStopCD. The window/else copy reproduces retail's lw a0 + move s0,a0; the 32-byte parameter buffer matches the 64-byte frame; gCurrentDisc is lui-addressed (--absolute-externs). */

typedef struct SfSwapState {
    uint8_t disc : 1;
    uint8_t busy : 1;
    uint8_t started : 1;
    uint8_t opened : 1;
} SfSwapState;

typedef struct SfInterfaceView {
    int32_t word_00[4];
    int32_t swap_window_10;
} SfInterfaceView;

extern SfSwapState mSwapState;
extern int8_t gCurrentDisc;
extern SfInterfaceView gInterface;
extern char *gStringTable[];
extern int32_t CdGetDiskType(void);
extern void SwapCancel(void);
extern void TextAddString(int32_t window, char *text, int32_t time, int32_t flags);

void SwapExec(void)
{
    SfCdLocation param[8];
    uint8_t status;
    int32_t opened;

    param[0].byte[0] = 0;
    if (CdSync(1, 0) != 2) {
        return;
    }
    CdControl(1, param, sf3_stream_cd_result);
    status = sf3_stream_cd_result[0];
    opened = status & 0x10;
    if (opened) {
        if (!mSwapState.opened) {
            mSwapState.busy = 0;
            mSwapState.opened = 1;
            gCurrentDisc = -1;
        }
    } else {
        if (!(status & 2) && !mSwapState.busy) {
            CdControl(7, param, 0);
        }
        if (mSwapState.opened) {
            mSwapState.opened = 0;
            TextAddString(gInterface.swap_window_10, gStringTable[34], 160, 0);
        }
    }
    if (!mSwapState.busy && !opened && (status & 2)) {
        if (CdGetDiskType() == 2) {
            SwapCancel();
        } else {
            int32_t w = gInterface.swap_window_10;
            if (!mSwapState.started) {
                TextAddString(w, gStringTable[35], 80, 0);
            }
            mSwapState.busy = 1;
            iStopCD();
        }
    }
    if (mSwapState.started && (opened || mSwapState.busy)) {
        char *text;
        int32_t cur = gInterface.swap_window_10;
        int32_t window;
        text = gStringTable[32];
        if (cur == -1) {
            window = TextAddWindow(-140, -6, 280, 25);
            gInterface.swap_window_10 = window;
        } else {
            window = cur;
        }
        TextSetWindowJustification(window, 0);
        TextAddString(window, text, -1, 0);
        mSwapState.started = 0;
    }
}

/* SF3 unit: swap_start | SwapStart */
#include "sf3/recovered.h"

/* SwapStart: SYPHON.MAP name by position (between SwapExec and CheckStreamRequests); SF3 body checks the CD shell instead of opening SF2's text window. */

/* SwapStart: SYPHON.MAP name by position (between SwapExec and CheckStreamRequests; SysStatePush reference kept).
 * SF3 rewrote the body: instead of SF2's text window it asks the CD drive (CdSync / CdlNop status) whether the
 * shell was opened and compares the requested disc with the current one. mSwapState is the SF2 MAP name of the gp
 * flag byte; gCurrentDisc (0x80122358) is the SF2 MAP name (iSndRegisterXA references it too); sf3_stream_cd_result is the existing SF3 name. */
typedef struct SfSwapState {
    uint8_t disc : 1;
    uint8_t busy : 1;
    uint8_t started : 1;
    uint8_t opened : 1;
} SfSwapState;

extern SfSwapState mSwapState;
extern int8_t gCurrentDisc;

int32_t SwapStart(int32_t disc, int32_t push)
{
    SfCdLocation param;
    int32_t changed = 0;
    int32_t opened = 0;

    param.byte[0] = 0;
    if (CdSync(0, 0) == 5) {
        changed = 1;
        opened = 1;
    }
    CdControl(1, &param, sf3_stream_cd_result);
    if (sf3_stream_cd_result[0] & 0x10) {
        changed = 1;
        opened = 1;
    }
    if (gCurrentDisc != disc) {
        changed = 1;
    }
    if (changed || push) {
        mSwapState.disc = disc;
        mSwapState.busy = 0;
        mSwapState.started = 1;
        if (opened) {
            gCurrentDisc = -1;
            mSwapState.opened = 1;
        } else {
            mSwapState.opened = 0;
        }
        if (push) {
            SysStatePush(13);
        }
    }
    return changed;
}
/* SF3 unit: check_stream_requests | CheckStreamRequests */
#include "sf3/recovered.h"

void CheckStreamRequests(int32_t mode)
{
    typedef struct {
        uint32_t first;
        int16_t second;
    } ErrorText;
    typedef struct {
        uint32_t first;
        int16_t second;
        int8_t last;
    } LongErrorText;
    extern uint32_t VSync(int32_t);
    extern void SwapStart(int32_t, int32_t);
    extern void SysStopXA(void);
    /* The stop-read command is zero-extended in the full O32 argument slot. */
    extern int32_t cdControlWord(uint32_t, const void *) __asm__("CdControlF");
    extern int32_t gSystemState[];
    extern int32_t stateAtEntry[] __asm__("gSystemState+0");
    extern int32_t stateAfterReset[] __asm__("gSystemState+0+0");
    extern SfAddress gStreamReqListRun, gStreamReqListPause, gCurrentStreamReq;
    extern uint8_t cdResult[8], cdError[];
    extern int8_t streamDisc;
    extern uint8_t streamSuppressErrors[];
    extern uint32_t streamSyncDeadline;
    extern uint32_t streamStartSector;
    extern int32_t streamPauseTicks, streamPreviousState;
    extern const char streamPauseFormat[8];
    extern const ErrorText streamBadPosition, streamBadSync;
    extern const LongErrorText streamStartError;
    extern uint32_t streamCdPosition;
    register int32_t state __asm__("$16");
    register int32_t active __asm__("$18");
    register int32_t requestMode __asm__("$21");
    register uint8_t *error __asm__("$19");
    register uint8_t *sameError __asm__("$20");
    uint8_t cdLocation[4];
    SfStreamRequestView *request;
    register int32_t previous __asm__("$2");

#define SYSTEM_STATE() \
    gSystemState[0]
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
    state = stateAtEntry[0];
    BIND1(state);
    previous = streamPreviousState;
    BIND1(previous);
    requestMode = mode;
    active = 1;
    __asm__ ("" : "=r"(requestMode), "=r"(active) : "0"(requestMode), "1"(active));
    if (state != previous) {
        register int32_t next __asm__("$2");
        CdControlF(9, 0);
        if (state == 0)
            FlushStreamReqList(&gStreamReqListPause);
        gCurrentStreamReq = 0;
            sf3_terrain_stream_pause = 0;
        __asm__ volatile ("" : : : "memory");
        next = stateAfterReset[0];
        BIND1(next);
        streamPreviousState = next;
    }

#define CURRENT_REQUEST ((SfStreamRequestView *)(uintptr_t)((SfListNode *)(uintptr_t)gCurrentStreamReq)->value)
#define SELECT_QUEUE (SYSTEM_STATE() == 0 ? &gStreamReqListRun : &gStreamReqListPause)
#define COPY_ERROR(destination, source) \
    do { register int32_t lo_ __asm__("$2") = (source).first; \
         register int32_t hi_ __asm__("$3") = (source).second; \
         __asm__ ("" : "=r"(lo_), "=r"(hi_) : "0"(lo_), "1"(hi_)); \
         *(uint32_t *)(destination) = lo_; \
         *(uint16_t *)((destination) + 4) = hi_; } while (0)
    if (gCurrentStreamReq && !CURRENT_REQUEST) {
clear:
        gCurrentStreamReq = 0;
        return;
    }
    {
        int32_t paused;
        paused = sf3_terrain_stream_pause;
        if (!paused)
            goto unpaused;
        if (SYSTEM_STATE() == 0) {
            if (!gStreamReqListRun)
                return;
            __asm__ volatile ("" : : : "memory");
        } else if (!gStreamReqListPause)
            return;
        if (streamSuppressErrors[0])
            return;
        sprintf((char *)cdError, streamPauseFormat, (streamPauseTicks >> 3) + 1);
        if (++streamPauseTicks == 61) {
            SysStopXA();
            streamPauseTicks = 0;
        }
        return;
    }
swap:
    SwapStart(streamDisc, 1);
    goto clear;
past_end:
    COPY_ERROR(sameError, streamBadPosition);
    __asm__ volatile ("" : : : "memory");
    SysStopXA();
    goto clear;
start_watchdog:
    {
        register int32_t lo __asm__("$2");
        register int32_t hi __asm__("$3");
        register int32_t last __asm__("$4");
        register uint32_t deadline __asm__("$2") = VSync(-1) + 120;
        BIND1(deadline);
        streamSyncDeadline = deadline;
        __asm__ volatile ("" : : : "memory");
        lo = streamStartError.first;
        hi = streamStartError.second;
        last = streamStartError.last;
        __asm__ ("" : "=r"(lo), "=r"(hi), "=r"(last)
                  : "0"(lo), "1"(hi), "2"(last));
        *(uint32_t *)error = lo;
        *(uint16_t *)(error + 4) = hi;
        error[6] = last;
        __asm__ volatile ("" : : : "memory");
    }
    return;

unpaused:
    streamPauseTicks = 0;
    if (!(uint8_t)active)
        return;
    error = cdError;
    sameError = error;
    do {
        if (gCurrentStreamReq) {
            register int32_t readStatus __asm__("$17") = CdReadSync(1, cdResult);
            register uint32_t position __asm__("$2");
            register uint32_t flags __asm__("$3");
            position = CdPosToInt(CdLastPos());
            flags = cdResult[0];
            __asm__ ("" : "=r"(position), "=r"(flags), "=r"(readStatus)
                      : "0"(position), "1"(flags), "2"(readStatus));
            streamCdPosition = position;
            __asm__ volatile ("" : : : "memory");
            if (flags & 16)
                goto swap;
            request = CURRENT_REQUEST;
            if (!request)
                goto clear;
            if (readStatus == 0) {
                register uint32_t sector __asm__("$3");
                register uint32_t cdPosition __asm__("$2");
                register int32_t stopRead __asm__("$4") = 9;
                __asm__ ("" : "=r"(stopRead) : "0"(stopRead) : "$17");
                sameError[0] = 0;
                cdControlWord(stopRead, 0);
                sector = request->sector;
                BIND1(sector);
                cdPosition = streamCdPosition;
                BIND1(cdPosition);
                if (cdPosition < sector)
                    goto past_end;
                if (sector == streamStartSector) {
                    if (request->dispatch)
                        ((void (*)(SfStreamRequestView *))(uintptr_t)request->dispatch)(request);
                    goto dispatch_complete;
                } else {
                    register int32_t freeSlot __asm__("$2") = SF_STREAM_FREE;
                    register SfAddress *removalQueue __asm__("$4") = &gStreamReqListPause;
                    register int32_t currentState __asm__("$3");
                    BIND1(freeSlot);
                    BIND1(removalQueue);
                    request->kind = 0;
                    currentState = SYSTEM_STATE();
                    BIND1(currentState);
                    request->availability = freeSlot;
                    if (!currentState)
                        removalQueue = &gStreamReqListRun;
                    EGSListRemove(removalQueue, (SfListNode *)(uintptr_t)gCurrentStreamReq);
                    goto clear;
                }
dispatch_complete:
                {
                    EGSListRemove(SELECT_QUEUE, (SfListNode *)(uintptr_t)gCurrentStreamReq);
                    gCurrentStreamReq = 0;
                    request->availability = SF_STREAM_FREE;
                    request->kind = 0;
                }
            } else {
                if (readStatus < 0)
                    goto clear;
                if (request->kind)
                    continue;
                return;
            }
            if (gCurrentStreamReq && !CURRENT_REQUEST->kind)
                return;
        }
        if (SYSTEM_STATE() == 0) {
            if (gStreamReqListRun)
                goto start_next;
            return;
        } else if (!gStreamReqListPause)
            return;
start_next:
        if ((uint8_t)requestMode)
            return;
        {
            register int32_t syncStatus __asm__("$3") = CdSync(1, cdResult);
            BIND1(syncStatus);
            error[0] = 0;
            if (syncStatus == 0) {
                if (!streamSyncDeadline)
                    goto start_watchdog;
                if (VSync(-1) < streamSyncDeadline)
                    return;
                syncStatus = 5;
                BIND1(syncStatus);
            }
            if (syncStatus == 5) {
                COPY_ERROR(cdError, streamBadSync);
                CdControlF(9, 0);
            }
        }
        streamSyncDeadline = 0;
        if (!gCurrentStreamReq) {
            register SfAddress head __asm__("$2");
            if (SYSTEM_STATE() == 0)
                head = gStreamReqListRun;
            else
                head = gStreamReqListPause;
            BIND1(head);
            gCurrentStreamReq = head;
        }
        request = CURRENT_REQUEST;
        CdIntToPos(request->sector, cdLocation);
        CdControl(2, (const SfCdLocation *)cdLocation, 0);
        CdRead(request->sectors, (void *)(uintptr_t)request->destination, 128);
        {
            register uint32_t sector __asm__("$2") = request->sector;
            BIND1(sector);
            streamStartSector = sector;
        }
        if (!request->kind)
            active = 0;
    } while ((uint8_t)active);

#undef COPY_ERROR
#undef SELECT_QUEUE
#undef CURRENT_REQUEST
#undef BIND1
#undef SYSTEM_STATE
}

/* SF3 unit: stream_pause | PauseTerrainStream */
#include "sf3/recovered.h"

void PauseTerrainStream(void)
{
    SfAddress current = sf3_current_stream_request;
    if (!sf3_terrain_stream_pause && current != 0xcacacacau) {
        if (current) {
            do {
                CheckStreamRequests(1);
            } while (sf3_current_stream_request == current);
        }
        sf3_terrain_stream_pause = 1;
    }
}

/* SF3 unit: unpause_terrain | UnpauseTerrainStream */
#include "sf3/recovered.h"

extern uint8_t sf3_terrain_stream_pause;
extern uint8_t sf3_cd_error[];

void UnpauseTerrainStream(void)
{
    sf3_terrain_stream_pause = 0;
    __asm__ volatile ("" : : : "memory");
    sf3_cd_error[0] = 0;
    __asm__ volatile ("" : : : "memory");
}

/* SF3 unit: stream_flush_context | FlushStreamRequests */
#include "sf3/recovered.h"

void FlushStreamRequests(uint32_t context)
{
    SfListNode *node =
        (SfListNode *)(uintptr_t)(sf3_stream_state[0] == 0 ?
            sf3_stream_run_head : sf3_stream_pause_head);
    SfListNode *current =
        (SfListNode *)(uintptr_t)sf3_current_stream_request;
    if (current) {
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)current->value;
        if (request->context == context && request->dispatch !=
            (SfAddress)(uintptr_t)sf3_stream_ack_identity) {
            request->dispatch = (SfAddress)(uintptr_t)FlushedStreamCallback;
            request->availability = SF_STREAM_FREE;
            sf3_current_stream_request = 0;
        }
    }
    while (node) {
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)node->value;
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
        if (request->context == context) {
            EGSListRemove(sf3_stream_state[0] == 0 ?
                          &sf3_stream_run_head : &sf3_stream_pause_head, node);
            request->availability = SF_STREAM_FREE;
        }
        node = next;
    }
}

