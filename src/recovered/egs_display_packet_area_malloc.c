/* EGSDisplayPacketAreaMalloc: name by position from the SF2 prototype SYPHON.MAP (precedes EGSDisplayPacketAreaFree);
 * packet-area globals keep the existing SF3 guessed names. Returns a cleared block carved from the area. */
#include <stdint.h>
extern int32_t sf3_packet_area_word0;
extern int32_t sf3_packet_area_word1;
extern int32_t sf3_packet_area_reserved;
extern uint8_t *sf3_packet_area_base;
extern uint8_t *sf3_packet_area_current;
extern int DrawSync(int mode);

void *EGSDisplayPacketAreaMalloc(int32_t size)
{
    int32_t half;
    int32_t *p;
    int32_t *q;
    int32_t i;

    DrawSync(0);
    size = (size + 8) & ~7;
    half = size >> 1;
    sf3_packet_area_reserved = half;
    sf3_packet_area_word0 -= half;
    sf3_packet_area_word1 -= half;
    sf3_packet_area_current = sf3_packet_area_base + sf3_packet_area_word0;
    p = (int32_t *)(sf3_packet_area_current + sf3_packet_area_word0);
    q = p;
    for (i = 0; i < size >> 2; i++)
        *q++ = 0;
    return p;
}


