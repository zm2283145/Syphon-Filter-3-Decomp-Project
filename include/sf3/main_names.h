#ifndef SF3_MAIN_NAMES_H
#define SF3_MAIN_NAMES_H

/* Descriptive names, not prototype symbols. The PAL builds also use the
 * US address labels as keys, even where their placements differ. */
#ifdef SF_PS1_MATCHING
#define DisplayDrawObjectTable       sf_func_80014054
#define DisplayDrawFlashBox          sf_func_800150A0
#define LightingUpdatePointLights    sf_func_80016BD4
#define DisplayTestGmdFaceFacing     sf_func_80018728
#define GameUpdateFrameTasks         sf_func_8002B138
#define CameraStepScriptedKeyframe   sf_func_80039534
#define SniperGetLineOfSightPoint    sf_func_8004AAF0
#define SniperRequestAimActions      sf_func_8004B438
#define InterfaceAnimateState7Ring   sf_func_80060000
#define InterfaceAnimateMode5Reticle sf_func_8006089C
#define InterfaceUpdateMode5Strip    sf_func_80063224
#define ParticleStartImpactSpray     sf_func_80071C64
#define ParticleSetSpriteTexture     sf_func_80076778
#define NPCChooseCoverStance         sf_func_8007DC4C
#define NPCApplyPathModeAction       sf_func_8008022C
#define CollisionUpdatePlaneSegment  sf_func_80094670
#define AnimationClassifyAimStance   sf_func_800A2684
#define TextStepFadeColors           sf_func_800AB3CC
#define ScriptDispatchQueuedRadio    sf_func_800B5AF8
#define CollisionBuildFloorQuad      sf_func_800B9C64
#define snd_StartPanSweep            sf_func_800FD278
#endif

#endif
