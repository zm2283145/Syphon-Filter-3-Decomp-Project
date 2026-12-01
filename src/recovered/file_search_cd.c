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
