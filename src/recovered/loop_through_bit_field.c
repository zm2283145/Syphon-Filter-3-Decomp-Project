#include <stdint.h>
#include "sf3/gte.h"

/* LoopThroughBitField: name from the SF2 prototype SYPHON.MAP (caller CreateMonitorAnimList). Walks 'count' words
 * of a bit field, each from its highest set bit down (GTE leading-zero count), and adds the object that belongs
 * to each set bit to the list with EGSListAdd: flag != 0 -> gTerrSector[index] (64-byte records) +0, skipped when its
 * header (+16) -> +32 is -1; flag == 0 -> gameObjectsInfo[index] (76-byte records) +52 -> +8.
 * As in retail, the leading-zero count is skipped for words with bit 31 set and 'bit' keeps its previous value.
 * Globals named from the prototype map: gTerrSector (64-byte sector records), gameObjectsInfo. */
extern uint8_t *gTerrSector;
extern uint8_t *gameObjectsInfo;
extern void *EGSListAdd(void *list, void *item);

void LoopThroughBitField(void *list, uint32_t *bits, int count, uint8_t flag)
{
    int base = 0;
    int bit = 0;
    int32_t w;
    uint8_t *item;
    int idx;

    for (; count > 0; count--, base += 32) {
        w = *bits++;
        for (;;) {
            if (w >= 0) {
                bit = 0;
                gte_lzc(bit, w);
            }
#ifdef SF_PS1_MATCHING
            /* empty register barrier (listed in ASM-BARRIER-FUNCTIONS.txt): keeps the "li v0,31" below out of the
             * bltz delay slot, as in retail */
            __asm__ volatile ("" : : : "$2");
#endif
            bit = 31 - bit;
            if (bit < 0) break;
            idx = base + bit;
            if (flag) {
                item = *(uint8_t **)(gTerrSector + idx * 64);
            } else {
                item = *(uint8_t **)(*(uint8_t **)(gameObjectsInfo + idx * 76 + 52) + 8);
            }
            if (!flag || *(int32_t *)(*(uint8_t **)(item + 16) + 32) != -1) {
                EGSListAdd(list, item);
            }
            w &= ~(1 << bit);
        }
    }
}