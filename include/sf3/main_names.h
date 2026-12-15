#ifndef SF3_MAIN_NAMES_H
#define SF3_MAIN_NAMES_H

/* SF3 map counterparts retain the original manifest and relocation names.
 * The final group uses descriptive names where the correspondence is uncertain. */
#ifdef SF_PS1_MATCHING
#define iSubdivideLoop                           sf_func_80014054
#define FinalizePointSources                     sf_func_80016BD4
#define EGSDisplayIsPolyFacingCamera_2           sf_func_80018728
#define iGameCameraScriptedCamUpdatePath         sf_func_80039534
#define iInterfaceDoSniffer                      sf_func_80063224
#define ParticleHitGobj                          sf_func_80071C64
#define ParticleSetSpriteTexture                 sf_func_80076778
#define NPCGetMoveMode                           sf_func_8007DC4C
#define initPointAction                          sf_func_8008022C
#define iCollisionGobjBasicUpdate_PathLegUpdate  sf_func_80094670
#define iAnimateGobjAimPrepare                   sf_func_800A2684
#define iTextAnimateStringColor                  sf_func_800AB3CC
#define iCollisionGobjGetFaceList                sf_func_800B9C64
#define snd_AutoPan                              sf_func_800FD278

#define EGSDisplaySubdividePolys                 EGSDisplayFogSort
#define iAnimFaceCalculateUnitNormal             EGSAnimFaceCalculateUnitNormal
#define EGSDisplayIsPolyFacingCamera_1           iEGSDisplayGMDFind
#define EGSDisplayIsPolyFacingCamera             EGSDisplayGMDFindAndApply
#define EGSDisplayHMDInActiveSector              EGSDisplayGetAnimSector
#define EGSHogClose                              sf3_hog_close
#define LevelSetMidiFlag                         sf3_level_restart_fourth_call_view
#define LevelObjectiveComplete                   LevelObjectiveFail
#define iGameCameraDescendFastWhenTurningInPlace sf_func_80036380
#define iGameCameraScrimUpdateMotion             sf3_rotation_ease_update
#define SolScriptCamDone                         iGameCameraHardModeMessageCB
#define SYSPlayerInit                            PlayerResetActionRecords
#define PlayerMakeFemale                         iPlayerRequestAction90
#define iPlayerFindCloseTarget                   playerWeaponActionUpdate
#define PlayerCheckKnifeTaserLOS                 sf3_player_target_los_update
#define PlayerRecordGrenadeTargetPointUponManualAimRelease PlayerSniperShoot
#define PlayerReleaseTaserCB                     PlayerResetWeaponMode
#define ObjectSetBlinkingRadar                   ObjectSetBlinkingRadarOn
#define SniperWeaponCanReload                    SniperModeHasNoZoomScope
#define iMovementGobj180Flip                     iPlayerClimbDownResetOrientationCallback
#define NPCGobjInit                              NPCResetToPathStart
#define LOSGetOverrideFlag                       LOSGetOverrideValue
#define iClearPeriodicSong                       sf_sound_periodic_reset
#define CollisionGobjGetFaceBelowSortZ           GobjGetInfoField2
#define CollisionGobjLimitSortZByFaceBelow       GobjClampByInfoField2
#define iCollisionGobjCalculateFaceBelowSortZ    iCollisionGobjFaceScreenDepth
#define CollisionGobjSetFaceBelow                CollisionGobjSetFaceDepthInfo
#define LOSInfoCreate                            LOSCopySortedHits
#define SectorPrimInfoToAnimFace                 iLOSSetupAnimFace
#define TerrainDoActionMessages                  iSectorPostObjectMessages
#define TextGetWindowRect                        TextWindowRect
#define iPickupObjectivesCode                    sf_pickup_complete_notify
#define SaveNewGame                              SaveClearData
#define iShadowDetermineSortZ                    GobjDisplaySortDepth
#define iShadowAdd                               iShadowBuildSlot
#define iShadowProcessCamera                     iShadowAddIfSlotAvailable
#define iShadowCalculateGobjScreenZ              GobjGetViewZ
#define iShadowIsInFrontOfAndFacingCamera        iShadowIsInFrontOfCamera
#define ShadowSetColor                           sf_shadow_set_color
#define ssBLUE                                   ssScriptFlag2IsSet
#define ssTankIsReady                            ssScriptFlagIsSet
#define ssTankOp                                 ssLinkedGobjOp
#define ssCheatIsEnabled                         ssLevelFlagIsSet
#define ssGabeIsFalling                          ssGabeIsActionMode10
#define ssNpcIsInViewCone                        ssNpcIsActiveAndFlagged
#define ssGabeTeleportReturn                     ssGabeReturnToSavedPoint
#define ssNpcMakeCopMean                         ssNpcMakeCopAlerted
#define ssControllerShake                        ssControllerVibrate
#define ssNpcSetTexture                          ssNpcSetBrightness
#define SubtitleRemove                           iScriptEventSubtitle
#define iIsMovingVehicle                         iFriendlyGobjEdgeObjectIsMoving
#define iBonesModGetSkeletonType                 GobjGetBit30State
#define PlasmaInitPolys                          InterfaceBuildBorderPackets
#define snd_SetXAPlayPad                         snd_SetXAStreamMode
#define snd_AutoPanHandler                       snd_PanSweepEventProc

#define gWeatherObjID                            D_80122400
#define gTextureAnimations                       D_8012B1E0
#define mCameraFrameInfoPool                     Sf3CameraBuffer0
#define mCameraMovePartPool                      Sf3CameraBuffer1
#define mPMIRect                                 D_8012D360
#define gTeleportReturnDir                       gSavedPointDir
#define gTeleportReturnPos                       gSavedPointPos
#define ssTankReady                              ssScriptFlag
#define ssTankEnabled                            ssLinkedGobjActive
#define ssTurretId                               ssLinkedGobjA
#define ssBarrelId                               ssLinkedGobjB

#define DisplayDrawFlashBox                      sf_func_800150A0
#define GameUpdateFrameTasks                     sf_func_8002B138
#define SniperGetLineOfSightPoint                sf_func_8004AAF0
#define SniperRequestAimActions                  sf_func_8004B438
#define InterfaceAnimateState7Ring               sf_func_80060000
#define InterfaceAnimateMode5Reticle             sf_func_8006089C
#define ScriptDispatchQueuedRadio                sf_func_800B5AF8
#endif

#endif
