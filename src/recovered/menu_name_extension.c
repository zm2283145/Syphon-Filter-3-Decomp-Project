#include "sf3/recovered.h"

extern uint8_t menuNames[];
extern char menuExtension[4];
extern void menuCopyName(char *dest, const char *source);

void MenuFunction_05004(int32_t index, char *name)
{
    char *cursor;
    int32_t marker;
    int32_t count;
    SfAddress source = *(SfAddress *)(menuNames + index * 36);
    menuCopyName(name, (const char *)(uintptr_t)source);
    count = 0;
    if (*name == '.') {
        goto found_extension;
    }
    marker = '.';
    cursor = name;
    do {
        ++cursor;
        ++count;
    } while (*cursor != marker);
found_extension:
    ++count;
    __builtin_memcpy(name + count, menuExtension, 4);
}
