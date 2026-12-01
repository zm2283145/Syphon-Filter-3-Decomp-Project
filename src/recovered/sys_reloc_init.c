#include "sf3/recovered.h"

void SYSRelocInit(void)
{
    int32_t index;

    for (index = 0; index < 133; index++) {
        SfDispatchWord20View *entry =
            (SfDispatchWord20View *)(uintptr_t)gDispatchFunctions[index];
        if (entry->word_14 == 1)
            entry->word_14 = 0;
    }
}
