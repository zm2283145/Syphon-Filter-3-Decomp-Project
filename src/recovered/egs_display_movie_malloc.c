/* EGSDisplayMovieMalloc: name from the SF2 prototype SYPHON.MAP. Hands the movie player the packet area: with a
 * buffer it moves the packet area behind buffer+size (8-byte aligned), halves what is left, saves the previous area
 * settings and returns the new half size (printing a warning when the area is too small); with NULL it restores
 * the saved settings (returns 1, or 0 when nothing was saved). The saved-copy globals and the message are GUESSES;
 * the other packet-area names follow EGSDisplayPacketAreaMalloc. */
#include <stdint.h>

extern int32_t sf3_packet_area_word0;
extern uint8_t *sf3_packet_area_base;
extern uint8_t *sf3_packet_area_current;
extern uint8_t *sf3_packet_area_saved_base;
extern uint8_t *sf3_packet_area_saved_current;
extern int32_t sf3_packet_area_saved_word0;
extern char sf3_movie_malloc_message[];
extern int printf(const char *fmt, ...);

int32_t EGSDisplayMovieMalloc(uint8_t *buffer, int32_t size)
{
    uint8_t *start = (uint8_t *)(((uint32_t)(buffer + size) + 7) & ~7);
    uint8_t *end = sf3_packet_area_current + sf3_packet_area_word0 + 16376;
    uint32_t half = (uint32_t)(end - start - 8) >> 1;
    uint8_t *oldBase;
    uint8_t *oldCurrent;
    int32_t oldWord0;

    if (buffer == 0) {
        if (sf3_packet_area_saved_word0 == 0) {
            return 0;
        }
        sf3_packet_area_word0 = sf3_packet_area_saved_word0;
        sf3_packet_area_saved_word0 = 0;
        sf3_packet_area_base = sf3_packet_area_saved_base;
        sf3_packet_area_current = sf3_packet_area_saved_current;
        return 1;
    }
    if (end < start) {
        printf(sf3_movie_malloc_message);
    }
    oldBase = sf3_packet_area_base;
    oldWord0 = sf3_packet_area_word0;
    oldCurrent = sf3_packet_area_current;
    sf3_packet_area_word0 = half;
    sf3_packet_area_base = start;
    sf3_packet_area_current = (uint8_t *)((uint32_t)(start + half + 3) & ~3);
    sf3_packet_area_saved_base = oldBase;
    sf3_packet_area_saved_current = oldCurrent;
    sf3_packet_area_saved_word0 = oldWord0;
    return half;
}