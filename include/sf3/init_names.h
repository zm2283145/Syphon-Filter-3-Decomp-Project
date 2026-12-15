#ifndef SF3_INIT_NAMES_H
#define SF3_INIT_NAMES_H

/* INIT labels include inherited offsets. Use the placement manifest, not
 * the suffix, to locate a routine in a particular build. */
#ifdef SF_PS1_MATCHING
#define InitDisplayCollisionBounds   InitFunction_030A8
#define InitModelsAndCreateObjects   InitFunction_036F8
#define InitMissionBriefing          InitFunction_04198
#define InitLevelSubsystems          InitFunction_0479C
#define InitObjectiveCounts          InitFunction_054AC
#define InitExpandVerticalBounds     InitFunction_05CAC
#define InitObjectActionState        InitFunction_06D28
#define InitLightBlink               InitFunction_07D24
#define InitResetAndMirrorObject     InitFunction_07F8C
#define InitAttachFlashlight         InitFunction_08140
#define InitFlashlightObject         InitFunction_082C4
#define InitObjectTypeBits           InitFunction_08534
#define InitLinkType10Chain          InitFunction_08924
#define InitPathFollowingObject      InitFunction_08CB8
#define InitGenericObjectFlags       InitFunction_09648
#define InitTextureSectorMap         InitFunction_09E38
#define InitPlayerFromSave           InitFunction_0A790
#define InitLookupHogBlock           InitFunction_AB18
#define InitLoadLevelHmd             InitFunction_0A9B0
#define InitSetPlayerCollisionList   InitFunction_0AFCC
#define InitResetPlayerRecords       InitFunction_0B35C
#define InitPlayerAttachment         InitFunction_0B68C
#define InitPlayerObject             InitFunction_0B6E4
#define InitClearCameraVectors       InitFunction_0C478
#define InitCameraScrim              InitFunction_0C4B8
#define InitPlayerHotboxBitsets      InitFunction_0C6B4
#define InitSplitScreenInterface     InitFunction_0CBEC
#define InitDefaultCameraLens        InitFunction_0F034
#define InitCameraView               InitFunction_0F108
#define InitAllocateGameCamera       InitFunction_0F1BC
#define InitGameCamera               InitFunction_0F468
#endif

#endif
