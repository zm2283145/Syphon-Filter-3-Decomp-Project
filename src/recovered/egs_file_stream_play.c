/* EGSFileStreamPlay: name from the SF2 prototype SYPHON.MAP (SF3 version is shorter: 164 vs 232 bytes); globals named
 * after the SF2 map entries at the same sdata layout. Starts streaming 'file' (pausing a running stream first) and
 * installs checkStreamReadyCallback as a periodic counter callback. */
#include <stdint.h>
extern void *gStreamFilePointer;
extern uint8_t gIsStreamingFlag;
extern uint8_t gPlaySoundOnlyFlag;
extern void *gEndOfStreamCallback;
extern int32_t gCheckStreamReadyCallbackID;
extern int EGSFileStreamPause(int flag);
extern int EGSDeviceCounterSetPeriodicCallback(void (*cb)(void), int period, int32_t *id);
extern void checkStreamReadyCallback(void);

int EGSFileStreamPlay(void *file, uint8_t soundOnly, void *endCallback)
{
    int status;

    if (file == 0)
        return 1;
    if (gIsStreamingFlag == 1) {
        status = EGSFileStreamPause(0);
        if (status)
            return status;
    }
    gStreamFilePointer = file;
    gEndOfStreamCallback = endCallback;
    gPlaySoundOnlyFlag = soundOnly;
    gIsStreamingFlag = 1;
    status = EGSDeviceCounterSetPeriodicCallback(checkStreamReadyCallback, 1, &gCheckStreamReadyCallbackID);
    if (status)
        return status;
    return 0;
}

