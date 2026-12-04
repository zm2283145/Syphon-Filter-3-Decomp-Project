/* EGSFileStreamPause: SYPHON.MAP name (SF2 0x80026534, 336 bytes in both games). Stops a running stream: removes the
 * stream-ready and end-of-stream counter callbacks, clears the streaming flag, runs and clears the end-of-stream
 * callback, then sends the CD drive CdlPause ('pause' 1) or CdlSetmode double speed (up to 10 tries). On success copies
 * three bytes of the local CD location block into the stream file record (+12..+14) and forgets the stream; on failure
 * reports error 37 through fileCallErrorCallback. gCheckEndOfStreamCallbackID is a guess name. The retry loop is "while (ok == 0) { if (++i > 10) break; ... }" (retail keeps i = 0 unfolded). */
#include <stdint.h>
extern void *gStreamFilePointer;
extern uint8_t gIsStreamingFlag;
extern void (*gEndOfStreamCallback)(void);
extern int32_t gCheckEndOfStreamCallbackID;
extern int32_t gCheckStreamReadyCallbackID;
extern int EGSDeviceCounterUnsetPeriodicCallback(int32_t id);
extern int CdControl(uint8_t command, uint8_t *param, uint8_t *result);
extern void fileCallErrorCallback(int32_t error);

int EGSFileStreamPause(uint8_t pause)
{
    uint8_t loc[8];
    uint8_t param[8];
    int ok = 0;
    int i;
    uint8_t cmd;
    uint8_t *arg;

    param[0] = 0x80;
    if (!gIsStreamingFlag)
        return 0;
    if (gCheckStreamReadyCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback(gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    if (gCheckEndOfStreamCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback(gCheckEndOfStreamCallbackID);
    gCheckEndOfStreamCallbackID = 0;
    if (!gIsStreamingFlag)
        return 0;
    gIsStreamingFlag = 0;
    if (gEndOfStreamCallback)
        gEndOfStreamCallback();
    gEndOfStreamCallback = 0;
    i = 0;
    while (ok == 0) {
        if (++i > 10)
            break;
        if (pause == 1) {
            cmd = 9;
            arg = 0;
        } else {
            cmd = 14;
            arg = param;
        }
        ok = CdControl(cmd, arg, 0);
    }
    if (!ok) {
        fileCallErrorCallback(37);
        return 37;
    }
    ((uint8_t *)gStreamFilePointer)[12] = loc[0];
    ((uint8_t *)gStreamFilePointer)[13] = loc[1];
    ((uint8_t *)gStreamFilePointer)[14] = loc[2];
    gStreamFilePointer = 0;
    return 0;
}