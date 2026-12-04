#include "sf3/recovered.h"

/* SysSoundStartSystem: SYPHON.MAP name by position (before iSndRegisterXA) with the same SF2 references; SF3 also calls snd_SetXAStreamMode (0x800FC2CC) and clears mStereoModeFlag. */

/* SysSoundStartSystem: SYPHON.MAP name by position (between DamageGasCloud's module and iSndRegisterXA) with the same
 * SF2 references (snd_StartSoundSystem, snd_MIDIFunctionsNeeded, snd_AMEFunctionsNeeded, snd_XAFunctionsNeeded,
 * mXAScenesCDLoc, mXADisc, mXAScenes, mXATrash); SF3 also calls snd_SetXAStreamMode (0x800FC2CC, GUESSED name) and
 * clears mStereoModeFlag. */
extern int32_t mXAScenesCDLoc;
extern int32_t mXADisc;
extern int32_t mXAScenes;
extern uint8_t *mXATrash;
extern uint8_t mStereoModeFlag;
extern void snd_StartSoundSystem(int32_t mode);
extern void snd_MIDIFunctionsNeeded(void);
extern void snd_AMEFunctionsNeeded(void);
extern void snd_XAFunctionsNeeded(void);
extern void snd_SetXAStreamMode(int32_t mode);

void SysSoundStartSystem(void)
{
    snd_StartSoundSystem(0);
    snd_MIDIFunctionsNeeded();
    snd_AMEFunctionsNeeded();
    snd_XAFunctionsNeeded();
    snd_SetXAStreamMode(4);
    mXAScenesCDLoc = -1;
    mXADisc = -1;
    mXAScenes = 0;
    mXATrash = 0;
    mStereoModeFlag = 0;
}