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
