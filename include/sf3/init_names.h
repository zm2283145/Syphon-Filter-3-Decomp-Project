#ifndef SF3_INIT_NAMES_H
#define SF3_INIT_NAMES_H

/* INIT labels include inherited offsets. Use the placement manifest, not
 * the suffix, to locate a routine in a particular build. */
#ifdef SF_PS1_MATCHING
#define iLevelInitCollideXYZ                     InitFunction_030A8
#define SetupGameObjects                         InitFunction_036F8
#define LevelSetUpLoadingScreen                  InitFunction_04198
#define ENTEROverlay                             InitFunction_0479C
#define RestoreSubobjectives                     InitFunction_054AC
#define ObjectRaiseTopOfBoxIfTooShort            InitFunction_05CAC
#define EFFECTSObjInit                           InitFunction_06D28
#define iLightBlinkSetup                         InitFunction_07D24
#define LIGHTIRBRIGHTObjInit                     InitFunction_07F8C
#define iFinishLightPoliceInit                   InitFunction_08140
#define LIGHTROTATINGObjInit                     InitFunction_082C4
#define iPickupGetData                           InitFunction_08534
#define iFinishPickupMultiInit                   InitFunction_08924
#define SECURITYObjInit                          InitFunction_08CB8
#define WHEELObjInit                             InitFunction_09648
#define InitStreaming                            InitFunction_09E38
#define GameSysInit                              InitFunction_0A790
#define LevelGetHMDModel                         InitFunction_AB18
#define LoadPlayerAnimations                     InitFunction_0A9B0
#define CollisionGobjSetPushDetectorList         InitFunction_0AFCC
#define PlayerStructInit                         InitFunction_0B35C
#define iPlayerInitGrenadeShootInfo              InitFunction_0B68C
#define PlayerInit                               InitFunction_0B6E4
#define GameCameraScrimInitMotion                InitFunction_0C478
#define GameCameraScrimInit                      InitFunction_0C4B8
#define HotboxGobjInit                           InitFunction_0C6B4
#define iInterfaceCreateMultiplayer              InitFunction_0CBEC
#define InitDefaultCameraLens                    InitFunction_0F034
#define InitCameraView                           InitFunction_0F108
#define GameCameraCreate                         InitFunction_0F1BC
#define GameCameraInit                           InitFunction_0F468

#define iLevelGetCollideY_Hack                   InitFunction_02FAC
#define ShadowInit                               InitFunction_0F6EC
#define iLevelTextureAnimationInit               InitCreateRecords_5340
#define iCreateAutoPickupGobj                    sf_func_80160F74
#define CASInitOnceOnly                          InitCasRetailTables
#define SpriteCreateMap                          InitSetTextureInfo_D84C
#define EGSDisplayReinitCameras                  InitResetLevelState_E790
#endif

#endif
