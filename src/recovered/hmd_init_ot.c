/* HMDInitOT: name by position from the SF2 prototype SYPHON.MAP (between EGSDisplayGetAnimSector and
 * EGSDisplayInfraredOn); hmdOtbl from the SF2 map. Allocates and clears the 24 HMD ordering tables: 1024-byte tables,
 * except 8-byte ones for every table with index bit 1 set unless the display mode byte (gDisplayLevelType, guessed
 * name) is 11. Returns the number of bytes allocated. */
#include <stdint.h>
typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
extern GsOT hmdOtbl[];
extern uint8_t gDisplayLevelType;
extern uint32_t *EGSMemMalloc(int size);
extern void GsClearOt(unsigned short offset, unsigned short point, GsOT *ot);

int HMDInitOT(void)
{
    int total = 0;
    int i = 0;
    int length = 8;
    int off = 0;
    int size;
    int full = gDisplayLevelType == 11;

loop:
    if (full || !(i & 2))
        size = 1024;
    else
        size = 8;
    *(uint32_t *)((uint8_t *)hmdOtbl + off) = length;
    *(uint32_t **)((uint8_t *)hmdOtbl + off + 4) = EGSMemMalloc(size);
    GsClearOt(0, 0, (GsOT *)((uint8_t *)hmdOtbl + off));
    total += size;
    i++;
    off += 20;
    if (i < 24)
        goto loop;
    return total;
}
