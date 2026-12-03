/* EGSFastInitFaceList: name from the SF1/SF2 prototype maps; the display-info struct layout is a guess. */
#include <stdint.h>
typedef struct { uint8_t pad[0xf4]; uint8_t *faceList; } DisplayInfo;
extern uint8_t *gFaceCache;
void EGSFaceListInit(uint8_t *, int);
void EGSFastInitFaceList(DisplayInfo *d)
{
    gFaceCache = d->faceList;
    EGSFaceListInit(d->faceList, 150);
}
