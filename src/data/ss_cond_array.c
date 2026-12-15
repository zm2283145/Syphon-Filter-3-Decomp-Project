#ifdef SF_PS1_MATCHING
#define ssCheatIsEnabled                         ssCond25
#define ssGabeIsFalling                          ssCond26
#define ssNpcIsInViewCone                        ssCond27
#define ssBLUE                                   ssCond29
#define ssTankIsReady                            ssScriptFlagIsSet
#endif
/* ssCondArray: script condition table used by ssEvaluateIf (MAIN .data 0x80117DD0), 48 entries of 8 bytes:
 * handler, argument-1 kind, argument-2 kind (255 = none, 254 = literal/variable word, other
 * values select the operand type). See docs/LEVEL_SCRIPTS.md.
 * Name and slot order from the SF2 prototype SYPHON.MAP ssCondArray (0x8010E40C). Handler names:
 * repo = already matched in this repo; SF2 = byte-identical (masked) to the SF2 prototype routine;
 * guess = same SF2 slot and operand kinds, routine not verified; ssCondNN = new/changed in SF3 (guess). */

typedef struct ssCmd {
    void (*function)();
    short arg1Type;
    short arg2Type;
} ssCmd;

extern void ssTankIsReady();
extern void ssBoxIsInUse();
extern void ssCheatIsEnabled();
extern void ssGabeIsFalling();
extern void ssNpcIsInViewCone();
extern void ssCond28();
extern void ssBLUE();
extern void ssDATAIsEqual();
extern void ssGabeIsClimbing();
extern void ssGabeIsCrouching();
extern void ssGabeIsNear();
extern void ssGabeIsRunning();
extern void ssGabeIsWalking();
extern void ssGeneratorIsDead();
extern void ssGeneratorIsEmpty();
extern void ssGeneratorIsInactive();
extern void ssHARD();
extern void ssModelIsLoaded();
extern void ssNpcIsActive();
extern void ssNpcIsAlive();
extern void ssNpcIsDead();
extern void ssNpcIsDown();
extern void ssNpcIsEnabled();
extern void ssNpcIsIncapacitated();
extern void ssNpcTargetIsLOS();
extern void ssObjectiveIsCompleted();
extern void ssObjectiveIsEnabled();
extern void ssObjectiveIsFailed();
extern void ssParameterIsFailed();
extern void ssProbIsPct();
extern void ssTHISIsEqual();
extern void ssTimerIsEqual();
extern void ssVarIsEqual();
extern void ssVarIsGreaterThan();
extern void ssVarIsLessThan();
extern void ssVarIsNonZero();
extern void ssVarIsZero();
extern void ssWeaponIsEqual();
extern void ssXAIsDone();
extern void ssXAIsPlaying();

ssCmd ssCondArray[48] = {
    { ssXAIsPlaying, 11, 255 }, /* 00 repo */
    { ssXAIsDone, 11, 255 }, /* 01 guess */
    { ssNpcIsEnabled, 0, 255 }, /* 02 repo */
    { ssNpcIsAlive, 0, 255 }, /* 03 repo */
    { ssVarIsEqual, 4, 254 }, /* 04 SF2 */
    { ssTimerIsEqual, 10, 254 }, /* 05 repo */
    { ssObjectiveIsCompleted, 13, 255 }, /* 06 SF2 */
    { ssVarIsZero, 4, 255 }, /* 07 repo */
    { ssGeneratorIsEmpty, 1, 255 }, /* 08 SF2 */
    { ssGeneratorIsInactive, 1, 255 }, /* 09 SF2 */
    { ssGeneratorIsDead, 1, 255 }, /* 0A repo */
    { ssVarIsGreaterThan, 4, 254 }, /* 0B repo */
    { ssVarIsLessThan, 4, 254 }, /* 0C repo */
    { ssGabeIsNear, 0, 254 }, /* 0D SF2 */
    { ssObjectiveIsEnabled, 13, 255 }, /* 0E repo */
    { ssObjectiveIsFailed, 13, 255 }, /* 0F SF2 */
    { ssParameterIsFailed, 14, 255 }, /* 10 SF2 */
    { ssNpcIsIncapacitated, 0, 255 }, /* 11 repo */
    { ssVarIsNonZero, 4, 255 }, /* 12 repo */
    { ssBoxIsInUse, 3, 255 }, /* 13 SF2 */
    { ssDATAIsEqual, 26, 255 }, /* 14 repo */
    { ssNpcIsDead, 0, 255 }, /* 15 repo */
    { ssNpcTargetIsLOS, 0, 255 }, /* 16 repo */
    { ssProbIsPct, 254, 255 }, /* 17 repo */
    { ssNpcIsActive, 0, 255 }, /* 18 repo */
    { ssGabeIsRunning, 255, 255 }, /* 19 SF2 */
    { ssGabeIsWalking, 255, 255 }, /* 1A repo */
    { ssGabeIsCrouching, 255, 255 }, /* 1B SF2 */
    { ssDATAIsEqual, 27, 255 }, /* 1C repo */
    { ssTHISIsEqual, 0, 255 }, /* 1D repo */
    { ssHARD, 255, 255 }, /* 1E SF2 */
    { ssNpcIsDown, 0, 255 }, /* 1F repo */
    { ssDATAIsEqual, 18, 255 }, /* 20 repo */
    { ssModelIsLoaded, 28, 255 }, /* 21 repo */
    { ssGabeIsClimbing, 255, 255 }, /* 22 SF2 */
    { ssDATAIsEqual, 254, 255 }, /* 23 repo */
    { ssWeaponIsEqual, 4, 16 }, /* 24 SF2 */
    { ssCheatIsEnabled, 36, 255 }, /* 25 SF3 map */
    { ssGabeIsFalling, 255, 255 }, /* 26 SF3 map */
    { ssNpcIsInViewCone, 0, 255 }, /* 27 SF3 map */
    { ssCond28, 0, 254 }, /* 28 new in SF3 (SF2 slot unused) */
    { ssBLUE, 255, 255 }, /* 29 SF3 map */
    { ssTankIsReady, 255, 255 }, /* 2A SF3 map */
    { 0, 0, 0 }, /* 2B unused */
    { 0, 0, 0 }, /* 2C unused */
    { 0, 0, 0 }, /* 2D unused */
    { 0, 0, 0 }, /* 2E unused */
    { 0, 0, 0 }, /* 2F unused */
};
