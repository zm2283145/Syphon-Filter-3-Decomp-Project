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
