#ifdef SF_PS1_MATCHING
#define ssNpcSetTexture                          ssCmd09
#define ssNpcMakeCopMean                         ssCmd1F
#define ssTankOp                                 ssCmd20
#define ssGabeTeleportReturn                     ssCmd49
#define ssControllerShake                        ssCmd4E
#endif
/* ssCmdArray: script command table used by ssBlockExecute (MAIN .data 0x80117F50), 128 entries of 8 bytes:
 * handler, argument-1 kind, argument-2 kind (255 = none, 254 = literal/variable word, other
 * values select the operand type). See docs/LEVEL_SCRIPTS.md.
 * Name and slot order from the SF2 prototype SYPHON.MAP ssCmdArray (0x8010E58C). Handler names:
 * repo = already matched in this repo; SF2 = byte-identical (masked) to the SF2 prototype routine;
 * guess = same SF2 slot and operand kinds, routine not verified; ssCmdNN = new/changed in SF3 (guess). */

typedef struct ssCmd {
    void (*function)();
    short arg1Type;
    short arg2Type;
} ssCmd;

extern void ssBoxDisable();
extern void ssBoxEnable();
extern void ssCheckpoint();
extern void ssCmd00();
extern void ssCmd08();
extern void ssNpcSetTexture();
extern void ssCmd0A();
extern void ssCmd1D();
extern void ssCmd1E();
extern void ssNpcMakeCopMean();
extern void ssTankOp();
extern void ssCmd41();
extern void ssCmd48();
extern void ssGabeTeleportReturn();
extern void ssCmd4A();
extern void ssCmd4B();
extern void ssCmd4C();
extern void ssCmd4D();
extern void ssControllerShake();
extern void ssDo();
extern void ssFogTerrain();
extern void ssGabeAddAmmo();
extern void ssGabeForceWalk();
extern void ssGabeTeleport();
extern void ssGeneratorBegone();
extern void ssGeneratorDeactivate();
extern void ssGeneratorDisable();
extern void ssGeneratorEnable();
extern void ssGeneratorSetMaxActive();
extern void ssGobjChangeData();
extern void ssGobjClearState();
extern void ssGobjDamage();
extern void ssGobjDisable();
extern void ssGobjDistanceFcn();
extern void ssGobjEnable();
extern void ssGobjForceSorting();
extern void ssGobjHide();
extern void ssGobjLookAt();
extern void ssGobjMessage();
extern void ssGobjRadarBlink();
extern void ssGobjSetActivationDist();
extern void ssGobjSetDisableNever();
extern void ssGobjSetState();
extern void ssGobjShow();
extern void ssGobjUseTerrainModel();
extern void ssHelicopterAttachNpc();
extern void ssHumanSetDirection();
extern void ssLevelDisableGenerators();
extern void ssLevelDisableNPCs();
extern void ssModelOp();
extern void ssMoviePlay();
extern void ssNightVision();
extern void ssNpcActivateImmediate();
extern void ssNpcBeating();
extern void ssNpcBlind();
extern void ssNpcCASAction();
extern void ssNpcChangeWeapon();
extern void ssNpcCrouch();
extern void ssNpcDeath();
extern void ssNpcDestinationPoint();
extern void ssNpcDisable();
extern void ssNpcEnable();
extern void ssNpcFakeChangeWeapon();
extern void ssNpcFakeMakeCop();
extern void ssNpcFakeSetFireMode();
extern void ssNpcFakeSetMissFire();
extern void ssNpcFakeSetTarget();
extern void ssNpcFakeSetTargetNormal();
extern void ssNpcFlashlight();
extern void ssNpcFollowGabe();
extern void ssNpcForcePath();
extern void ssNpcGetAmmoCountFcn();
extern void ssNpcGetHitpointsFcn();
extern void ssNpcInvulnerable();
extern void ssNpcMakeCop();
extern void ssNpcMakeRobber();
extern void ssNpcMoveNormal();
extern void ssNpcRadarBlink();
extern void ssNpcRadarVisible();
extern void ssNpcRadio();
extern void ssNpcReport();
extern void ssNpcRun();
extern void ssNpcSetAggression();
extern void ssNpcSetAwareness();
extern void ssNpcSetCluelessAiming();
extern void ssNpcSetCoverFire();
extern void ssNpcSetFireMode();
extern void ssNpcSetHeadAimingTarget();
extern void ssNpcSetHeadShot();
extern void ssNpcSetHitpoints();
extern void ssNpcSetMissFire();
extern void ssNpcSetOnFire();
extern void ssNpcSetTarget();
extern void ssNpcSetTargetHitProbability();
extern void ssNpcSetTargetModifier();
extern void ssNpcSetTargetNormal();
extern void ssNpcSetVisibilityDistances();
extern void ssNpcStop();
extern void ssNpcSurrender();
extern void ssNpcTeleportToPoint();
extern void ssNpcThrowGrenade();
extern void ssNpcTrackElevator();
extern void ssNpcWalk();
extern void ssOnScreenTimerSetParameterAndDeath();
extern void ssOnScreenTimerStart();
extern void ssOnScreenTimerStop();
extern void ssSceneryOp();
extern void ssScriptDisable();
extern void ssScriptEnable();
extern void ssSectorOp();
extern void ssSndSetReverb();
extern void ssTimerSet();
extern void ssVarAdd();
extern void ssVarDec();
extern void ssVarInc();
extern void ssVarSet();
extern void ssVarSetInfo();
extern void ssVarSetPoint();
extern void ssVarSetRandom();
extern void ssVarSub();
extern void ssXAPlay();
extern void ssXAPlayGobj();
extern void ssXAPlayGobjLow();
extern void ssXAPlayLow();
extern void ssXARadio();
extern void ssXASetTimer();
extern void ssXAStop();

ssCmd ssCmdArray[128] = {
    { ssCmd00, 36, 255 }, /* 00 new in SF3 (SF2 slot unused) */
    { ssVarSet, 4, 254 }, /* 01 SF2 */
    { ssTimerSet, 10, 41 }, /* 02 SF2 */
    { ssNpcSetHeadShot, 0, 254 }, /* 03 repo */
    { ssNpcSetMissFire, 0, 254 }, /* 04 repo */
    { ssNpcSetCoverFire, 0, 254 }, /* 05 repo */
    { ssNpcEnable, 0, 255 }, /* 06 repo */
    { ssNpcDisable, 0, 255 }, /* 07 repo */
    { ssCmd08, 37, 13 }, /* 08 guess, SF2 slot: ssObjectiveCompleted */
    { ssNpcSetTexture, 0, 254 }, /* 09 SF3 map */
    { ssCmd0A, 254, 255 }, /* 0A guess, SF2 slot: ssObjectiveAdd */
    { ssScriptEnable, 9, 255 }, /* 0B SF2 */
    { ssScriptDisable, 9, 255 }, /* 0C SF2 */
    { ssBoxEnable, 3, 255 }, /* 0D SF2 */
    { ssBoxDisable, 3, 255 }, /* 0E SF2 */
    { ssVarInc, 4, 255 }, /* 0F SF2 */
    { ssVarDec, 4, 255 }, /* 10 SF2 */
    { ssGeneratorEnable, 1, 255 }, /* 11 SF2 */
    { ssGeneratorDisable, 1, 255 }, /* 12 SF2 */
    { ssNpcSetTarget, 0, 0 }, /* 13 SF2 */
    { ssNpcSetFireMode, 0, 12 }, /* 14 SF2 */
    { ssNpcSetTargetNormal, 0, 255 }, /* 15 SF2 */
    { ssXAPlayGobj, 11, 0 }, /* 16 guess */
    { ssXAPlay, 11, 255 }, /* 17 guess */
    { ssGobjUseTerrainModel, 0, 23 }, /* 18 guess */
    { ssNpcForcePath, 0, 26 }, /* 19 SF2 */
    { ssNpcDestinationPoint, 0, 26 }, /* 1A SF2 */
    { ssNpcCrouch, 0, 254 }, /* 1B guess */
    { ssNpcMoveNormal, 0, 255 }, /* 1C repo */
    { ssCmd1D, 0, 255 }, /* 1D guess, SF2 slot: ssObjectiveFailedFlag */
    { ssCmd1E, 38, 14 }, /* 1E guess, SF2 slot: ssParameterFailed */
    { ssNpcMakeCopMean, 0, 255 }, /* 1F SF3 map */
    { ssTankOp, 40, 255 }, /* 20 SF3 map */
    { ssNpcStop, 0, 255 }, /* 21 repo */
    { ssNpcSetHitpoints, 0, 254 }, /* 22 repo */
    { ssNpcGetHitpointsFcn, 0, 255 }, /* 23 SF2 */
    { ssGobjEnable, 0, 255 }, /* 24 repo */
    { ssGobjDisable, 0, 255 }, /* 25 repo */
    { ssGobjDamage, 0, 254 }, /* 26 repo */
    { ssGobjMessage, 0, 15 }, /* 27 guess */
    { ssDo, 17, 255 }, /* 28 guess */
    { ssXARadio, 11, 254 }, /* 29 guess */
    { ssNpcThrowGrenade, 0, 26 }, /* 2A repo */
    { ssNpcChangeWeapon, 0, 16 }, /* 2B SF2 */
    { ssGeneratorDeactivate, 1, 255 }, /* 2C SF2 */
    { ssGobjSetDisableNever, 0, 254 }, /* 2D repo */
    { ssNpcFollowGabe, 0, 26 }, /* 2E guess */
    { ssNpcDeath, 0, 18 }, /* 2F repo */
    { ssCheckpoint, 255, 255 }, /* 30 guess */
    { ssNightVision, 254, 255 }, /* 31 SF2 */
    { ssGabeAddAmmo, 16, 254 }, /* 32 guess */
    { ssNpcSurrender, 0, 254 }, /* 33 SF2 */
    { ssNpcInvulnerable, 0, 255 }, /* 34 repo */
    { ssGeneratorBegone, 1, 255 }, /* 35 repo */
    { ssGobjRadarBlink, 0, 254 }, /* 36 guess */
    { ssNpcRadarBlink, 254, 255 }, /* 37 guess */
    { ssGobjSetActivationDist, 0, 255 }, /* 38 repo */
    { ssNpcMakeCop, 0, 255 }, /* 39 guess */
    { ssNpcMakeRobber, 0, 255 }, /* 3A repo */
    { ssNpcFakeChangeWeapon, 0, 16 }, /* 3B SF2 */
    { ssNpcFakeSetTargetNormal, 0, 255 }, /* 3C repo */
    { ssNpcFakeSetTarget, 0, 0 }, /* 3D repo */
    { ssNpcFakeSetFireMode, 0, 12 }, /* 3E SF2 */
    { ssNpcFakeMakeCop, 0, 254 }, /* 3F SF2 */
    { ssFogTerrain, 254, 254 }, /* 40 SF2 */
    { ssCmd41, 0, 0 }, /* 41 guess, SF2 slot: ssFogObjects */
    { ssNpcSetAwareness, 0, 22 }, /* 42 guess */
    { ssNpcWalk, 0, 254 }, /* 43 repo */
    { ssNpcRun, 0, 254 }, /* 44 repo */
    { ssGobjShow, 0, 255 }, /* 45 repo */
    { ssGobjHide, 0, 255 }, /* 46 repo */
    { ssNpcSetOnFire, 0, 255 }, /* 47 SF2 */
    { ssCmd48, 0, 254 }, /* 48 guess, SF2 slot: ssMonitorLink */
    { ssGabeTeleportReturn, 255, 255 }, /* 49 SF3 map */
    { ssCmd4A, 254, 255 }, /* 4A guess, SF2 slot: ssMonitorOff */
    { ssCmd4B, 39, 255 }, /* 4B guess, SF2 slot: ssCameraSector */
    { ssCmd4C, 39, 0 }, /* 4C guess, SF2 slot: ssCameraObjectOn */
    { ssCmd4D, 39, 255 }, /* 4D guess, SF2 slot: ssCameraObjectOff */
    { ssControllerShake, 255, 255 }, /* 4E SF3 map */
    { ssGobjSetState, 0, 24 }, /* 4F repo */
    { ssGobjClearState, 0, 24 }, /* 50 repo */
    { ssSceneryOp, 25, 254 }, /* 51 SF2 */
    { ssNpcSetAggression, 0, 254 }, /* 52 repo */
    { ssNpcSetHeadAimingTarget, 0, 0 }, /* 53 repo */
    { ssGeneratorSetMaxActive, 1, 254 }, /* 54 SF2 */
    { ssGabeForceWalk, 254, 255 }, /* 55 SF2 */
    { ssNpcTeleportToPoint, 0, 26 }, /* 56 SF2 */
    { ssLevelDisableNPCs, 255, 255 }, /* 57 SF2 */
    { ssLevelDisableGenerators, 255, 255 }, /* 58 SF2 */
    { ssNpcSetTargetHitProbability, 0, 254 }, /* 59 repo */
    { ssVarAdd, 4, 254 }, /* 5A SF2 */
    { ssVarSub, 4, 254 }, /* 5B SF2 */
    { ssVarSetPoint, 4, 255 }, /* 5C SF2 */
    { ssVarSetRandom, 4, 254 }, /* 5D SF2 */
    { ssNpcSetVisibilityDistances, 254, 254 }, /* 5E repo */
    { ssNpcFakeSetMissFire, 0, 254 }, /* 5F SF2 */
    { ssGabeTeleport, 0, 23 }, /* 60 repo */
    { ssVarSetPoint, 4, 255 }, /* 61 SF2 */
    { ssNpcRadio, 0, 254 }, /* 62 SF2 */
    { ssGobjDistanceFcn, 0, 0 }, /* 63 repo */
    { ssNpcSetTargetModifier, 0, 254 }, /* 64 SF2 */
    { ssNpcGetAmmoCountFcn, 0, 16 }, /* 65 repo */
    { ssSndSetReverb, 254, 254 }, /* 66 repo */
    { ssNpcBlind, 0, 254 }, /* 67 repo */
    { ssNpcBeating, 0, 255 }, /* 68 repo */
    { ssGobjLookAt, 0, 0 }, /* 69 SF2 */
    { ssXAStop, 255, 255 }, /* 6A SF2 */
    { ssHumanSetDirection, 0, 0 }, /* 6B SF2 */
    { ssHelicopterAttachNpc, 0, 0 }, /* 6C SF2 */
    { ssOnScreenTimerStop, 255, 255 }, /* 6D SF2 */
    { ssOnScreenTimerStart, 254, 255 }, /* 6E SF2 */
    { ssOnScreenTimerSetParameterAndDeath, 254, 254 }, /* 6F SF2 */
    { ssMoviePlay, 31, 255 }, /* 70 SF2 */
    { ssNpcActivateImmediate, 0, 255 }, /* 71 SF2 */
    { ssNpcTrackElevator, 0, 0 }, /* 72 guess */
    { ssNpcRadarVisible, 0, 254 }, /* 73 SF2 */
    { ssNpcFlashlight, 0, 254 }, /* 74 SF2 */
    { ssNpcCASAction, 0, 18 }, /* 75 SF2 */
    { ssNpcReport, 0, 254 }, /* 76 repo */
    { ssXAPlayGobjLow, 11, 0 }, /* 77 guess */
    { ssXAPlayLow, 11, 255 }, /* 78 guess */
    { ssModelOp, 29, 0 }, /* 79 guess */
    { ssNpcSetCluelessAiming, 0, 254 }, /* 7A repo */
    { ssGobjChangeData, 0, 254 }, /* 7B repo */
    { ssSectorOp, 30, 23 }, /* 7C SF2 */
    { ssXASetTimer, 254, 255 }, /* 7D SF2 */
    { ssGobjForceSorting, 0, 34 }, /* 7E SF2 */
    { ssVarSetInfo, 4, 35 }, /* 7F guess */
};
