/* GameSysLevelStop: name by position from the SF2 prototype SYPHON.MAP (between GameSysUpdate and GameSysFrameInit);
 * EGSDisplayStopMonitors (0x80016F80) is a GUESSED callee name. */
#include <stdint.h>
#include <stddef.h>
extern int32_t gContinueLevel;
extern uint8_t gPlayerInfo[];
extern uint8_t *gInterface[];
extern uint8_t gStreamReqListRun[];
extern void InterfaceForceOff(void *iface, int flag);
extern void SysStopAllSongs(void);
extern void SysStopSound(void);
extern void EGSDisplayStopMonitors(void);
extern void EGSDisplayClear(void);
extern void FlushStreamReqList(void *list);
extern void *memset(void *, int, unsigned int);

void GameSysLevelStop(void)
{
    gContinueLevel = 0;
    InterfaceForceOff(NULL, 0);
    SysStopAllSongs();
    SysStopSound();
    EGSDisplayStopMonitors();
    EGSDisplayClear();
    FlushStreamReqList(gStreamReqListRun);
    memset(gPlayerInfo, 0, 2856);
    if (gInterface[0] != NULL) {
        *(int32_t *)(gInterface[0] + 32) = 0;
    }
    gInterface[1] = NULL;
}

