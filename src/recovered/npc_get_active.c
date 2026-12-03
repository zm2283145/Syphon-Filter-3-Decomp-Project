#include <stdint.h>
#include <stddef.h>

/* Names from the SF2 prototype SYPHON.MAP; the scan cursor is the
 * function-static "index.399" there (GP-relative). */
extern int npcList[];
extern int npcGetActiveIndex; /* "index.399" in the SF2 prototype MAP */

int npcGetActive(int start, int limit)
{
    int id = -1;
    int i;
    if (start >= 0)
        npcGetActiveIndex = start;
    if (limit < 0)
        return npcGetActiveIndex;
    for (i = npcGetActiveIndex; i < limit; i++) {
        id = npcList[i];
        if (id >= 0) {
            npcGetActiveIndex = i + 1;
            return id;
        }
    }
    return id;
}