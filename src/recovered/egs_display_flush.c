/* EGSDisplayFlush: name by position from the SF2 prototype SYPHON.MAP (EGSDisplaySort .. EGSDisplayFlush .. EGSDisplayDraw).
 * Waits for the GPU, resets it and clears/swaps both display buffers, then clears both ordering tables whose length
 * is 11 (gOtbl, SF2 map name). */
#include <stdint.h>
typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
extern GsOT gOtbl[2];
extern int DrawSync(int mode);
extern int ResetGraph(int mode);
extern void EGSDisplayClear(void);
extern void GsSwapDispBuff(void);
extern void GsClearOt(unsigned short offset, unsigned short point, GsOT *ot);

void EGSDisplayFlush(void)
{
    int i;

    DrawSync(0);
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    for (i = 0; i < 2; i++) {
        if (gOtbl[i].length == 11)
            GsClearOt(0, 0, &gOtbl[i]);
    }
    DrawSync(0);
}
