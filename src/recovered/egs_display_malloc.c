#include <stdint.h>

/* EGSDisplayMalloc: SF2 prototype SYPHON.MAP name (SF3 0x80015B88 precedes EGSDisplayPacketAreaMalloc
 * as in SF2, 312 vs 308 bytes). Allocates the display heap: the sort-info block (36 bytes per HMD
 * vertex triplet slot), each camera's OT/packet areas (plus the HMD OT for the last camera unless
 * split), then splits what is left of total into the two packet buffers and derives gMaxPackets.
 * Global names are the SF2 MAP names at the same gp/text slots (gSortInfo lives in .text). */
extern int16_t gHMDVertTriplets;
extern int32_t gInitHeap;
extern uint16_t gCameraID;
extern int32_t gPacketAreaSize;
extern int32_t gPacketAreaSafeSize;
extern int32_t sf3_packet_area_reserved;
extern uint8_t *gOutPacket[2];
extern int16_t gMaxPackets;
extern void *gSortInfo[];
extern uint8_t gCameraArray[];
extern void *EGSMemMalloc(int size);
extern int HMDInitOT(void);
extern int EGSDisplayCameraMalloc(uint8_t *camera, int packetSize);

int EGSDisplayMalloc(int total, uint8_t split)
{
    int size;
    int i;
    int n;
    int rem;

    gInitHeap = 0;
    size = (gHMDVertTriplets + 4) * 36;
    gSortInfo[0] = EGSMemMalloc(size);
    for (i = 0; i < gCameraID; i++) {
        if (!split && i == gCameraID - 1)
            size += HMDInitOT();
        size += EGSDisplayCameraMalloc(gCameraArray + i * 480, -(split != 0));
    }
    rem = total - size - 2048;
    n = (rem >> 1) / 40;
    gPacketAreaSize = (rem >> 1) & ~7;
    gPacketAreaSafeSize = gPacketAreaSize;
    sf3_packet_area_reserved = 0;
    gOutPacket[1] = EGSMemMalloc(-gPacketAreaSize);
    gOutPacket[0] = EGSMemMalloc(-gPacketAreaSize);
    gMaxPackets = n;
    return n;
}
