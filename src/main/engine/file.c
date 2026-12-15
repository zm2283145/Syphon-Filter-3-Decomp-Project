/* SF3 unit: file_search_cd | EGSFileSearchCD */
#include "sf3/recovered.h"

extern SfAddress sf3_fog_header;
extern char *strrchr(const char *string, int character);
extern char *strcpy(char *destination, const char *source);
extern char *strchr(const char *string, int character);
extern int strcmp(const char *left, const char *right);
extern SfCdFileInfo *CdSearchFile(SfCdFileInfo *entry, const char *name);

SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name)
{
    char buffer[40];
    char *separator;
    const uint8_t *item;
    int32_t index;
    uint32_t offset;
    uint32_t sectors;
    if (sf3_fog_header) {
        separator = strrchr(name, '\\');
        /* The original leaves the buffer unchanged without a separator. */
        if (separator)
            strcpy(buffer, separator + 1);
        separator = strchr(buffer, ';');
        if (separator)
            *separator = 0;
        for (index = 0, offset = 16; index < 20; ++index, offset += 28) {
            item = (const uint8_t *)(uintptr_t)sf3_fog_header + offset;
            if (!strcmp((const char *)item, buffer)) {
                CdIntToPos((int32_t)(
                    ((const uint32_t *)(uintptr_t)sf3_fog_header)[2] +
                    *(const uint32_t *)(item + 20)), entry->location.byte);
                sectors = *(const uint32_t *)(item + 24);
                if (!sectors)
                    return 0;
                entry->size = sectors << 11;
                return entry;
            }
        }
    }
    return CdSearchFile(entry, name);
}

/* SF3 unit: file_close_fog | FileCloseFog */
#include "sf3/recovered.h"

extern SfAddress sf3_fog_file_pointer;
extern SfAddress sf3_fog_header;

void FileCloseFog(void)
{
    if (sf3_fog_header) {
        EGSFileClose(&sf3_fog_file_pointer);
        sf3_fog_header = 0;
    }
}

/* SF3 unit: egs_file_open_fog | EGSFileOpenFog */
#include <stdint.h>

/* EGSFileOpenFog: SF2 prototype SYPHON.MAP name (positional between FileCloseFog and FindFreeFile).
 * Opens the level fog file, copies its 576-byte header into a static buffer and records the CD
 * position of its data. Returns 1 on success (recovered.h declares it void; callers ignore the
 * result, so this file carries its own declarations). Buffer/global names are guesses. */
typedef uint32_t SfAddress;
extern void FileCloseFog(void);
extern int32_t EGSFileOpen(const char *name, SfAddress *file);
extern int32_t EGSFileRead(void *file, void *buffer, uint32_t size, uint32_t *read);
extern void EGSMiscMemcpy(void *destination, const void *source, uint32_t words);
extern int32_t CdPosToInt(const uint8_t *position);
extern SfAddress sf3_fog_file_pointer;
extern uint8_t *sf3_fog_header;
extern uint8_t sf3_fog_header_buffer[]; /* guess: 0x80129220 */

int EGSFileOpenFog(const char *name)
{
    uint8_t buffer[2048];
    uint32_t read;

    FileCloseFog();
    if (EGSFileOpen(name, &sf3_fog_file_pointer) == 0) {
        EGSFileRead((void *)sf3_fog_file_pointer, buffer, 2048, &read);
        EGSMiscMemcpy(sf3_fog_header_buffer, buffer, 144);
        sf3_fog_header = sf3_fog_header_buffer;
        *(int32_t *)(sf3_fog_header + 8) = CdPosToInt((const uint8_t *)sf3_fog_file_pointer);
        return 1;
    }
    return 0;
}

/* SF3 unit: file_find_free | FindFreeFile */
#include "sf3/recovered.h"

extern SfFileSlot sf3_file_slots[5];
extern uint8_t sf3_files_initialized;

SfAddress FindFreeFile(void)
{
    int32_t i;
    int32_t offset;
    uint32_t marker;
    if (!sf3_files_initialized) {
        sf3_files_initialized = 1;
        marker = 0xcacacacau;
        __asm__("" : "=r"(marker) : "0"(marker));
        for (offset = 80; offset >= 0; offset -= 20)
            *(uint32_t *)((uint8_t *)sf3_file_slots + offset + 4) = marker;
    }
    for (i = 0; i < 5; ++i) {
        if (sf3_file_slots[i].word[1] == 0xcacacacau) {
            sf3_file_slots[i].word[1] = 0;
            return (SfAddress)(uintptr_t)&sf3_file_slots[i];
        }
    }
    return 0;
}

/* SF3 unit: file_cd_location | fileSetCdLocation */
#include "sf3/recovered.h"

int32_t fileSetCdLocation(SfFileSlot *file)
{
    int32_t attempt = 0;
    int32_t status = 0;
    while (!status && attempt++ < 10) {
        status = CdControl(2, (const SfCdLocation *)((const uint8_t *)file + 12), 0);
        if (status == 1)
            status = CdControl(21, 0, 0);
    }
    if (!status) {
        fileCallErrorCallback(37);
        return 37;
    }
    return 0;
}

/* SF3 unit: file_open | EGSFileOpen */
#include "sf3/recovered.h"

extern uint8_t sf3_is_streaming;

int32_t EGSFileOpen(const char *name, SfAddress *file)
{
    SfCdFileInfo entry;
    SfCdFileInfo *found;
    int32_t attempt;
    int32_t pause_status;
    uint32_t sector;
    int32_t result;

    if (!name || !file)
        return 1;
    if (sf3_is_streaming == 1) {
        pause_status = EGSFileStreamPause(0);
        if (pause_status)
            return pause_status;
    }
    *file = FindFreeFile();
    if (!*file)
        return 3;
    attempt = 0;
    found = 0;
    while (!found && attempt++ < 5)
        found = EGSFileSearchCD(&entry, name);
    if (!found) {
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
        *file = 0;
        fileCallErrorCallback(5);
        return 5;
    }
    if (entry.size) {
        sector = (uint32_t)CdPosToInt(entry.location.byte);
        *(SfCdLocation *)(uintptr_t)*file = entry.location;
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = entry.size;
        ((SfFileSlot *)(uintptr_t)*file)->word[2] =
            sector + ((entry.size + 2047u) >> 11) - 1u;
        *(SfCdLocation *)((uint8_t *)(uintptr_t)*file + 12) = entry.location;
        ((SfFileSlot *)(uintptr_t)*file)->word[4] = entry.size;
        result = fileSetCdLocation((SfFileSlot *)(uintptr_t)*file);
    } else {
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
        *file = 0;
        fileCallErrorCallback(4);
        result = 4;
    }
    return result;
}

/* SF3 unit: file_get_buffer_size | EGSFileGetBufferSize */
#include "sf3/recovered.h"

uint32_t EGSFileGetBufferSize(const uint8_t *file, uint32_t *size)
{
    if (!file || !size)
        return 1;
    if (*(const int32_t *)(file + 8) < 0)
        *size = *(const uint32_t *)(file + 4);
    else
        *size = ((*(const uint32_t *)(file + 4) + 2047u) >> 11) << 11;
    return 0;
}

/* SF3 unit: file_read | EGSFileRead */
#include "sf3/recovered.h"

extern uint8_t sf3_is_streaming;

int32_t EGSFileRead(SfFileSlot *file, void *buffer, uint32_t size, uint32_t *read)
{
    uint32_t sectors;
    uint32_t requested;
    uint32_t rounded;
    int32_t attempt;
    int32_t status;
    int32_t pause_status;
    register int32_t result __asm__("$2");

    if (!file || !buffer || ((int32_t)file->word[2] >= 0 && size < 2048) || !read) {
        /* Preserve the original guest-memory write, even for a null output. */
        *read = 0;
        return 1;
    }
    if (!file->word[4]) {
        *read = 0;
        return 0;
    }
    if (sf3_is_streaming == 1) {
        pause_status = EGSFileStreamPause(0);
        if (pause_status) {
            *read = 0;
            return pause_status;
        }
    }
    requested = size >> 11;
    rounded = requested << 11;
    if (file->word[4] >= rounded) {
        sectors = requested;
        *read = rounded;
    } else {
        sectors = (file->word[4] + 2047u) >> 11;
        *read = file->word[4];
    }
    attempt = 0;
    status = 0;
    while (!status && attempt++ < 10) {
        status = CdControl(2, (const SfCdLocation *)((const uint8_t *)file + 12), 0);
        if (status) {
            CdRead(sectors, buffer, 128);
            status = CdReadSync(0, 0) != -1;
        }
    }
    if (status) {
        CdIntToPos((int32_t)((uint32_t)CdPosToInt(
            (const uint8_t *)file + 12) + sectors),
            (uint8_t *)file + 12);
        file->word[4] -= *read;
        result = 0;
    } else {
        *read = 0;
        fileCallErrorCallback(36);
        result = 36;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

/* SF3 unit: file_rewind | EGSFileRewind */
#include "sf3/recovered.h"

extern uint8_t sf3_is_streaming;

int32_t EGSFileRewind(SfFileSlot *file)
{
    if (!file)
        return 1;
    if ((int32_t)file->word[2] < 0)
        return 4;
    if (sf3_is_streaming == 1)
        EGSFileStreamPause(0);
    *(SfCdLocation *)((uint8_t *)file + 12) = *(const SfCdLocation *)file;
    file->word[4] = file->word[1];
    return fileSetCdLocation(file);
}

/* SF3 unit: file_close | EGSFileClose */
#include "sf3/recovered.h"

extern uint8_t sf3_is_streaming;
extern SfAddress sf3_stream_file_pointer;

int32_t EGSFileClose(SfAddress *file)
{
    if (!file || !*file)
        return 1;
    if (sf3_is_streaming == 1 && *file == sf3_stream_file_pointer)
        EGSFileStreamPause(1);
    ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
    *file = 0;
    return 0;
}

/* SF3 unit: file_error_callback | fileCallErrorCallback */
#include "sf3/recovered.h"

extern void (*sf3_file_error_callback)(int32_t error);

void fileCallErrorCallback(int32_t error)
{
    if (sf3_file_error_callback)
        sf3_file_error_callback(error);
}

/* SF3 unit: check_stream_ready_callback | checkStreamReadyCallback */
#include "sf3/recovered.h"

/* checkStreamReadyCallback: SYPHON.MAP name. Periodic counter callback registered by EGSFileStreamPlay: once the CD
 * reports ready (CdSync status 2) it unregisters itself, seeks to the stream start (stream file +12, CdlSetloc) and
 * starts CdRead2 (mode 0xC0 for sound-only streams, else 0x1C0), retrying up to 10 times; on failure it raises
 * file error 37 and pauses the stream, otherwise sound-only streams get checkEndOfStreamCallback every 3 ticks. */
void checkStreamReadyCallback(void)
{
    extern uint8_t *gStreamFilePointer;
    extern uint8_t gPlaySoundOnlyFlag;
    extern uint32_t gCheckEndOfStreamCallbackID;
    extern uint32_t gCheckStreamReadyCallbackID;
    extern int32_t EGSDeviceCounterUnsetPeriodicCallback(uint32_t id);
    extern int32_t CdRead2(int32_t mode);
    extern void checkEndOfStreamCallback(void);
    uint8_t result[8];
    int32_t status = 0;
    int32_t tries = 0;

    CdSync(1, result);
    if (result[0] != 2)
        return;
    if (gCheckStreamReadyCallbackID != 0)
        EGSDeviceCounterUnsetPeriodicCallback(gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    while (status == 0) {
        if (++tries > 10)
            break;
        status = CdControl(2, (SfCdLocation *)(gStreamFilePointer + 12), 0);
        if (status == 1)
            status = CdRead2(gPlaySoundOnlyFlag == 1 ? 192 : 448);
    }
    if (status == 0) {
        fileCallErrorCallback(37);
        EGSFileStreamPause(1);
        return;
    }
    if (gPlaySoundOnlyFlag == 1 && gCheckEndOfStreamCallbackID == 0)
        EGSDeviceCounterSetPeriodicCallback((SfAddress)checkEndOfStreamCallback, 3, &gCheckEndOfStreamCallbackID);
}

/* SF3 unit: check_end_of_stream_callback | checkEndOfStreamCallback */
#include <stdint.h>
#include <stddef.h>

/* Ported from SF2 src/recovered/sf2_check_end_of_stream_callback.c; names
 * from the SF2 SYPHON.MAP and PsyQ libcd. */
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern int CdPosToInt(unsigned char *position);
extern char *gStreamFilePointer;
extern void EGSFileStreamPause(int pause);

void checkEndOfStreamCallback(void)
{
    uint8_t result[8];
    uint8_t position[4];
    if (CdControl(16, 0, result) == 1) {
        position[0] = result[0];
        position[1] = result[1];
        position[2] = result[2];
        if (CdPosToInt(position) > *(int *)(gStreamFilePointer + 8) - 12)
            EGSFileStreamPause(1);
    }
}
/* SF3 unit: egs_file_stream_play | EGSFileStreamPlay */
/* EGSFileStreamPlay: name from the SF2 prototype SYPHON.MAP (SF3 version is shorter: 164 vs 232 bytes); globals named
 * after the SF2 map entries at the same sdata layout. Starts streaming 'file' (pausing a running stream first) and
 * installs checkStreamReadyCallback as a periodic counter callback. */
#include <stdint.h>
extern void *gStreamFilePointer;
extern uint8_t gIsStreamingFlag;
extern uint8_t gPlaySoundOnlyFlag;
extern void *gEndOfStreamCallback;
extern int32_t gCheckStreamReadyCallbackID;
extern int EGSFileStreamPause(int flag);
extern int EGSDeviceCounterSetPeriodicCallback(void (*cb)(void), int period, int32_t *id);
extern void checkStreamReadyCallback(void);

int EGSFileStreamPlay(void *file, uint8_t soundOnly, void *endCallback)
{
    int status;

    if (file == 0)
        return 1;
    if (gIsStreamingFlag == 1) {
        status = EGSFileStreamPause(0);
        if (status)
            return status;
    }
    gStreamFilePointer = file;
    gEndOfStreamCallback = endCallback;
    gPlaySoundOnlyFlag = soundOnly;
    gIsStreamingFlag = 1;
    status = EGSDeviceCounterSetPeriodicCallback(checkStreamReadyCallback, 1, &gCheckStreamReadyCallbackID);
    if (status)
        return status;
    return 0;
}


/* SF3 unit: egs_file_stream_pause | EGSFileStreamPause */
/* EGSFileStreamPause: SYPHON.MAP name (SF2 0x80026534, 336 bytes in both games). Stops a running stream: removes the
 * stream-ready and end-of-stream counter callbacks, clears the streaming flag, runs and clears the end-of-stream
 * callback, then sends the CD drive CdlPause ('pause' 1) or CdlSetmode double speed (up to 10 tries). On success copies
 * three bytes of the local CD location block into the stream file record (+12..+14) and forgets the stream; on failure
 * reports error 37 through fileCallErrorCallback. gCheckEndOfStreamCallbackID is a guess name. The retry loop is "while (ok == 0) { if (++i > 10) break; ... }" (retail keeps i = 0 unfolded). */
#include <stdint.h>
extern void *gStreamFilePointer;
extern uint8_t gIsStreamingFlag;
extern void (*gEndOfStreamCallback)(void);
extern int32_t gCheckEndOfStreamCallbackID;
extern int32_t gCheckStreamReadyCallbackID;
extern int EGSDeviceCounterUnsetPeriodicCallback(int32_t id);
extern int CdControl(uint8_t command, uint8_t *param, uint8_t *result);
extern void fileCallErrorCallback(int32_t error);

int EGSFileStreamPause(uint8_t pause)
{
    uint8_t loc[8];
    uint8_t param[8];
    int ok = 0;
    int i;
    uint8_t cmd;
    uint8_t *arg;

    param[0] = 0x80;
    if (!gIsStreamingFlag)
        return 0;
    if (gCheckStreamReadyCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback(gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    if (gCheckEndOfStreamCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback(gCheckEndOfStreamCallbackID);
    gCheckEndOfStreamCallbackID = 0;
    if (!gIsStreamingFlag)
        return 0;
    gIsStreamingFlag = 0;
    if (gEndOfStreamCallback)
        gEndOfStreamCallback();
    gEndOfStreamCallback = 0;
    i = 0;
    while (ok == 0) {
        if (++i > 10)
            break;
        if (pause == 1) {
            cmd = 9;
            arg = 0;
        } else {
            cmd = 14;
            arg = param;
        }
        ok = CdControl(cmd, arg, 0);
    }
    if (!ok) {
        fileCallErrorCallback(37);
        return 37;
    }
    ((uint8_t *)gStreamFilePointer)[12] = loc[0];
    ((uint8_t *)gStreamFilePointer)[13] = loc[1];
    ((uint8_t *)gStreamFilePointer)[14] = loc[2];
    gStreamFilePointer = 0;
    return 0;
}
/* SF3 unit: hog_open_common | EGSHogOpen_Common */
#include "sf3/recovered.h"

int32_t EGSHogOpen_Common(SfAddress file, uint32_t parameter, SfAddress *hog,
                         uint8_t *buffer, uint32_t reserved)
{
    uint32_t size;
    uint32_t read;
    int32_t status;
    int32_t sector = CdPosToInt((const uint8_t *)(uintptr_t)file);
    uint32_t file_size = ((SfFileSlot *)(uintptr_t)file)->word[1];
    status = EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &size);
    if (status != 0) {
        EGSFileClose(&file);
        return status;
    }
    if (buffer == 0) {
        buffer = (uint8_t *)(uintptr_t)EGSMemMalloc((int32_t)size);
        if (buffer == 0)
            return 3;
    }
    status = EGSFileRead((SfFileSlot *)(uintptr_t)file, buffer, size, &read);
    if (status != 0) {
        EGSFileClose(&file);
        goto failed;
    }
    status = EGSFileClose(&file);
    if (status != 0) {
failed:
        EGSMemFree((SfAddress)(uintptr_t)buffer);
        return status;
    }
    if (hog != 0) {
        if (*hog == 0) {
            *hog = EGSMemMalloc(8);
            if (*hog == 0) {
                EGSMemFree((SfAddress)(uintptr_t)buffer);
                return 3;
            }
        }
        ((SfHog *)(uintptr_t)*hog)->header = (SfAddress)(uintptr_t)buffer;
        if (sf3_hog_store_cd_footer != 0 &&
            ((SfHogHeader *)buffer)->data_offset == 2048) {
            ((SfHogSectorHeaderView *)buffer)->cd_start_sector = sector;
            ((SfHogSectorHeaderView *)buffer)->tail_size_word = file_size;
        }
    }
    return 0;
}

/* SF3 unit: hog_open_directory | EGSHogOpenDirectoryOnly */
#include "sf3/recovered.h"

int32_t EGSHogOpenDirectoryOnly(const char *name, uint32_t parameter,
                               SfAddress *header)
{
    SfAddress file;
    uint32_t read;
    uint8_t *buffer = (uint8_t *)(uintptr_t)EGSMemMalloc(2048);
    int32_t size;
    if (name == 0)
        return 1;
    if (EGSFileOpen(name, &file) != 0)
        return 4;
    if (EGSFileRead((SfFileSlot *)(uintptr_t)file, buffer, 2048, &read) != 0)
        goto failed;
    size = 2048;
    if (size < (int32_t)((SfHogHeader *)buffer)->data_offset)
        size = (int32_t)((SfHogHeader *)buffer)->data_offset;
    if (size <= 2048)
        goto ready;
    EGSMemFree((SfAddress)(uintptr_t)buffer);
    buffer = (uint8_t *)(uintptr_t)EGSMemMalloc(size);
    if (EGSFileRewind((SfFileSlot *)(uintptr_t)file) != 0)
        goto failed;
    if (EGSFileRead((SfFileSlot *)(uintptr_t)file, buffer,
                    (uint32_t)size, &read) == 0)
        goto ready;
failed:
    EGSFileClose(&file);
    return 4;
ready:
    *header = (SfAddress)(uintptr_t)buffer;
    EGSFileClose(&file);
    return 0;
}

/* SF3 unit: hog_open | EGSHogOpen */
#include "sf3/recovered.h"

int32_t EGSHogOpen(const char *name, uint32_t parameter, SfAddress *hog)
{
    SfAddress file;
    int32_t status;
    if (name == 0 || name == &sf3_hog_name_sentinel || hog == 0)
        return 1;
    *hog = 0;
    status = EGSFileOpen(name, &file);
    if (status == 0)
        status = EGSHogOpen_Common(file, parameter, hog, 0, 0);
    return status;
}

/* SF3 unit: file | EGSHogGetBlockCount */
#include "sf3/recovered.h"

uint32_t EGSHogGetBlockCount(const SfHog *hog)
{
    const SfHogHeader *header;
    if (hog == NULL)
        return 1;
    header = (const SfHogHeader *)(uintptr_t)hog->header;
    if (header == NULL)
        return 1;
    return header->block_count;
}

/* SF3 unit: hog_blocks | EGSHogGetBlock EGSHogGetBlockSize */
#include "sf3/recovered.h"

int32_t EGSHogGetBlock(const SfHog *hog, int32_t index, SfAddress *block)
{
    const SfHogHeader *header;
    const uint32_t *offsets;
    SfAddress address;
    if (hog == NULL)
        return 1;
    address = hog->header;
    header = (const SfHogHeader *)(uintptr_t)address;
    if (header == NULL || block == NULL)
        return 1;
    if (index < 0 || index >= (int32_t)header->block_count)
        return 14;
    offsets = (const uint32_t *)(uintptr_t)(address + header->offsets_offset);
    *block = address + header->data_offset + offsets[index];
    return 0;
}

int32_t EGSHogGetBlockSize(const SfHog *hog, int32_t index, uint32_t *size)
{
    const SfHogHeader *header;
    const uint32_t *offsets;
    register SfAddress entry __asm__("$3");
    SfAddress address;
    uint32_t current;
    uint32_t next;
    if (hog == NULL)
        return 1;
    address = hog->header;
    header = (const SfHogHeader *)(uintptr_t)address;
    if (header == NULL)
        return 1;
    if (index < 0 || index >= (int32_t)header->block_count)
        return 14;
    entry = (uint32_t)index * 4u;
    __asm__("" : "=r"(entry) : "0"(entry));
    entry += address + header->offsets_offset;
    __asm__("" : "=r"(entry) : "0"(entry));
    offsets = (const uint32_t *)(uintptr_t)entry;
    current = offsets[0];
    next = offsets[1];
    /* The original does not check the output pointer. */
    *size = next - current;
    return 0;
}

/* SF3 unit: hog_get_block_by_name | EGSHogGetBlockByName */
#include "sf3/recovered.h"

struct SfHogHandleView4 { uint32_t image; };
typedef struct {
    uint32_t opaque00;
    int32_t count;
    uint32_t entries, names, payload;
} SfHogHeaderView20;

extern int32_t strcmp(const char *left, const char *right);

#define SF_HOG_HANDLE(p) (p)
#define SF_HOG_HEADER(a) ((SfHogHeaderView20 *)(uintptr_t)(a))
#define SF_HOG_WORD(a) ((uint32_t *)(uintptr_t)(a))
#define SF_HOG_BYTE(a) ((uint8_t *)(uintptr_t)(a))
#define SF_HOG_OUTPUT(p) (p)

uint32_t EGSHogGetBlockByName(SfHogHandleView4 *handle, const char *name,
                              uint32_t *output)
{
#ifdef SF_PS1_MATCHING
    /* Observed target stack frame area; its original declaration is unknown. */
    uint8_t observed_frame_area_10[8];
#endif
    uint32_t offset, names;
    int32_t index;
    uint8_t byte;
    if (handle == 0 || SF_HOG_HANDLE(handle)->image == 0 || name == 0)
        return 1;
    offset = 0;
    if (output == 0)
        return 1;
    index = 0;
    if (SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count <= 0)
        return 5;
    do {
        if (strcmp(name, (const char *)(uintptr_t)
                   (SF_HOG_HANDLE(handle)->image
                    + SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->names + offset)) == 0)
            break;
        names = SF_HOG_HANDLE(handle)->image
            + SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->names;
        if (SF_HOG_BYTE(names + offset++)[0] != 0) {
            uint32_t cursor = offset + names;
            do {
                byte = SF_HOG_BYTE(cursor++)[0];
                ++offset;
            } while (byte != 0);
        }
        ++index;
    } while (index < SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count);
    if (index >= SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count)
        return 5;
    *SF_HOG_OUTPUT(output) = SF_HOG_HANDLE(handle)->image
        + SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->payload
        + SF_HOG_WORD(SF_HOG_HANDLE(handle)->image
                      + SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->entries)[index];
    return 0;
}

/* SF3 unit: hog_id_by_name | EGSHogGetIdByName */
#include "sf3/recovered.h"

extern int strcmp(const char *left, const char *right);

int32_t EGSHogGetIdByName(SfHog *hog, const char *name)
{
    SfHogHeader *header;
    const uint8_t *names;
    uint32_t offset;
    int32_t index;
    register int32_t result __asm__("$2");
    for (index = 0, offset = 0;
         index < (int32_t)((SfHogHeader *)(uintptr_t)hog->header)->block_count;
         ++index) {
        if (!strcmp(name, (const char *)(uintptr_t)(
                hog->header +
                ((SfHogHeader *)(uintptr_t)hog->header)->names_offset) + offset))
            break;
        names = (const uint8_t *)(uintptr_t)(
            hog->header + ((SfHogHeader *)(uintptr_t)hog->header)->names_offset);
        while (names[offset++]) {
        }
    }
    header = (SfHogHeader *)(uintptr_t)hog->header;
    result = index < (int32_t)header->block_count ? index : -1;
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

/* SF3 unit: hog_block_name | EGSHogGetBlockName */
#include "sf3/recovered.h"

int32_t EGSHogGetBlockName(SfHog *hog, int32_t index, SfAddress *name)
{
    uint32_t offset;
    int32_t current;
    if (hog == 0 || hog->header == 0 || name == 0)
        return 1;
    if (index < 0 || index >= (int32_t)(
            (SfHogHeader *)(uintptr_t)hog->header)->block_count)
        return 14;
    for (current = 0, offset = 0; current < index; ++current) {
        while (((const uint8_t *)(uintptr_t)(
                hog->header +
                ((SfHogHeader *)(uintptr_t)hog->header)->names_offset))[offset++]) {
        }
    }
    *name = hog->header +
        ((SfHogHeader *)(uintptr_t)hog->header)->names_offset + offset;
    return 0;
}

/* SF3 unit: hog_header_info | EGSHogGetBlockInfoFromHeader */
#include "sf3/recovered.h"

extern int strcmp(const char *left, const char *right);

int32_t EGSHogGetBlockInfoFromHeader(SfHogSectorHeaderView *header,
                                    const char *name, uint32_t *offset,
                                    uint32_t *size)
{
    const uint8_t *current = (const uint8_t *)header + header->prefix.names_offset;
    uint32_t *offsets = (uint32_t *)(
        (const uint8_t *)header + header->prefix.offsets_offset);
    uint32_t index;
    for (index = 0; index < header->prefix.block_count; ++index) {
        if (!strcmp(name, (const char *)current))
            break;
        while (*current++) {
        }
    }
    if (index >= header->prefix.block_count)
        return 0;
    /* Outputs can alias the header or offset table. */
    *offset = header->prefix.data_offset + offsets[index];
    if (index == header->prefix.block_count - 1)
        *size = header->tail_size_word - offsets[index] - 2048;
    else
        *size = offsets[index + 1] - offsets[index];
    return 1;
}

/* SF3 unit: file_read_hog_directory | EGSFileReadHogDirectory */
#include "sf3/recovered.h"

int32_t EGSFileReadHogDirectory(SfFileSlot *file, SfHogSectorHeaderView *header)
{
    uint32_t read;
    if (EGSFileRead(file, header, 2048, &read) != 0)
        return 0;
    header->cd_start_sector = CdPosToInt((const uint8_t *)file);
    header->tail_size_word = file->word[1];
    return 1;
}

