/* CAS animation callback lists: MAIN data 0x80110A54-0x801110F8 (1,700 bytes).
 * Each list is {frame, callback} pairs ended by {-1, 0}; gCASAnimCBList (0x80115F34) points at them.
 * Names from the SF2 prototype SYPHON.MAP: SF3 keeps the prototype's definition order (0x80107478-
 * 0x80107A60) with the same frame numbers, so each SF3 list is identified by position and contents.
 * iCallback_80110A54 (new in SF3, inserted before iCallbackBEAT) has no prototype counterpart: name is
 * a placeholder. iCallbackHANDTASER gained a frame-1 entry in SF3; gCASAnimCBList points one entry
 * into it (0x80110F64). Callback functions are named after the prototype callback in the same slot
 * where the frames agree (counterpart names, not yet matched as code); others keep func_ names.
 * D_801110BC (60 bytes, new in SF3, before seq_auto_target) is an animation-sequence-like table
 * kept as storage words; placeholder name. */

extern void GameCamDeathViewCASAnimCB();
extern void MovementLongJumpCASAnimCB();
extern void PlayerBeatCASAnimCB();
extern void PlayerEdgeGrabCASAnimCB();
extern void PlayerFootCASAnimCB();
extern void PlayerGogglesCASAnimCB();
extern void PlayerGrenadeContinueCASAnimCB();
extern void PlayerGrenadeReleaseCASAnimCB();
extern void PlayerGrenadeStartCASAnimCB();
extern void PlayerJumpCASAnimCB();
extern void PlayerKnifeCASAnimCB();
extern void PlayerLandCASAnimCB();
extern void PlayerLeftFootCASAnimCB();
extern void PlayerOpenDoorCASAnimCB();
extern void PlayerRightFootCASAnimCB();
extern void PlayerRollSndCASAnimCB();
extern void PlayerShootCASAnimCB();
extern void WeaponPlayReloadSndCASAnimCB();
extern void func_8003CB8C();
extern void func_80042354();

typedef struct {
    int frame;
    void (*callback)();
} CASAnimCB;

CASAnimCB iCallback_80110A54[11] = {
    { 1, func_80042354 }, { 2, func_80042354 }, { 3, func_80042354 }, { 4, func_80042354 },
    { 5, func_80042354 }, { 6, func_80042354 }, { 7, func_80042354 }, { 8, func_80042354 },
    { 9, func_80042354 }, { 10, func_80042354 }, { -1, 0 },
};

/* SF2 prototype 0x80107478 */
CASAnimCB iCallbackBEAT[2] = {
    { 25, PlayerBeatCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107488 */
CASAnimCB iCallbackAIM[2] = {
    { 1, PlayerShootCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107498 */
CASAnimCB iCallbackJP1[16] = {
    { 1, PlayerFootCASAnimCB }, { 2, PlayerFootCASAnimCB }, { 3, PlayerFootCASAnimCB }, { 4, PlayerFootCASAnimCB },
    { 5, PlayerFootCASAnimCB }, { 6, PlayerFootCASAnimCB }, { 7, PlayerFootCASAnimCB }, { 8, PlayerFootCASAnimCB },
    { 9, PlayerFootCASAnimCB }, { 10, PlayerJumpCASAnimCB }, { 11, func_8003CB8C }, { 12, func_8003CB8C },
    { 13, func_8003CB8C }, { 14, func_8003CB8C }, { 15, func_8003CB8C }, { -1, 0 },
};

/* SF2 prototype 0x80107518 */
CASAnimCB iCallbackPUL4[3] = {
    { 1, PlayerEdgeGrabCASAnimCB }, { 8, PlayerEdgeGrabCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107530 */
CASAnimCB iCallbackPUL8[2] = {
    { 1, PlayerEdgeGrabCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107540 */
CASAnimCB iCallbackCLIMBA[5] = {
    { 1, PlayerEdgeGrabCASAnimCB }, { 9, PlayerEdgeGrabCASAnimCB }, { 20, PlayerEdgeGrabCASAnimCB }, { 26, PlayerEdgeGrabCASAnimCB },
    { -1, 0 },
};

/* SF2 prototype 0x80107568 */
CASAnimCB iCallbackSHIML[3] = {
    { 1, PlayerEdgeGrabCASAnimCB }, { 7, PlayerEdgeGrabCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107580 */
CASAnimCB iCallbackSHIMR[3] = {
    { 1, PlayerEdgeGrabCASAnimCB }, { 7, PlayerEdgeGrabCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107598 */
CASAnimCB iCallbackIDLE13[2] = {
    { 1, PlayerEdgeGrabCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801075A8 */
CASAnimCB iCallbackSTLOB[20] = {
    { 1, PlayerGrenadeStartCASAnimCB }, { 2, PlayerGrenadeContinueCASAnimCB }, { 3, PlayerGrenadeContinueCASAnimCB }, { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB }, { 6, PlayerGrenadeContinueCASAnimCB }, { 7, PlayerGrenadeContinueCASAnimCB }, { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB }, { 10, PlayerGrenadeContinueCASAnimCB }, { 11, PlayerGrenadeContinueCASAnimCB }, { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB }, { 14, PlayerGrenadeContinueCASAnimCB }, { 15, PlayerGrenadeContinueCASAnimCB }, { 16, PlayerGrenadeContinueCASAnimCB },
    { 17, PlayerGrenadeContinueCASAnimCB }, { 18, PlayerGrenadeContinueCASAnimCB }, { 19, PlayerGrenadeReleaseCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107650 */
CASAnimCB iCallbackWKLOB[15] = {
    { 1, PlayerGrenadeStartCASAnimCB }, { 2, PlayerGrenadeContinueCASAnimCB }, { 3, PlayerGrenadeContinueCASAnimCB }, { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB }, { 6, PlayerGrenadeContinueCASAnimCB }, { 7, PlayerGrenadeContinueCASAnimCB }, { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB }, { 10, PlayerGrenadeContinueCASAnimCB }, { 11, PlayerGrenadeContinueCASAnimCB }, { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB }, { 14, PlayerGrenadeReleaseCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801076C0 */
CASAnimCB iCallbackRNLOB[15] = {
    { 1, PlayerGrenadeStartCASAnimCB }, { 2, PlayerGrenadeContinueCASAnimCB }, { 3, PlayerGrenadeContinueCASAnimCB }, { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB }, { 6, PlayerGrenadeContinueCASAnimCB }, { 7, PlayerGrenadeContinueCASAnimCB }, { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB }, { 10, PlayerGrenadeContinueCASAnimCB }, { 11, PlayerGrenadeContinueCASAnimCB }, { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB }, { 14, PlayerGrenadeReleaseCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107738 */
CASAnimCB iCallbackKNLOB[28] = {
    { 1, PlayerGrenadeStartCASAnimCB }, { 2, PlayerGrenadeContinueCASAnimCB }, { 3, PlayerGrenadeContinueCASAnimCB }, { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB }, { 6, PlayerGrenadeContinueCASAnimCB }, { 7, PlayerGrenadeContinueCASAnimCB }, { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB }, { 10, PlayerGrenadeContinueCASAnimCB }, { 11, PlayerGrenadeContinueCASAnimCB }, { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB }, { 14, PlayerGrenadeContinueCASAnimCB }, { 15, PlayerGrenadeContinueCASAnimCB }, { 16, PlayerGrenadeContinueCASAnimCB },
    { 17, PlayerGrenadeContinueCASAnimCB }, { 18, PlayerGrenadeContinueCASAnimCB }, { 19, PlayerGrenadeContinueCASAnimCB }, { 20, PlayerGrenadeContinueCASAnimCB },
    { 21, PlayerGrenadeContinueCASAnimCB }, { 22, PlayerGrenadeContinueCASAnimCB }, { 23, PlayerGrenadeContinueCASAnimCB }, { 24, PlayerGrenadeContinueCASAnimCB },
    { 25, PlayerGrenadeContinueCASAnimCB }, { 26, PlayerGrenadeContinueCASAnimCB }, { 27, PlayerGrenadeReleaseCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107810 */
CASAnimCB iCallbackCWLOB[17] = {
    { 1, PlayerGrenadeStartCASAnimCB }, { 2, PlayerGrenadeContinueCASAnimCB }, { 3, PlayerGrenadeContinueCASAnimCB }, { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB }, { 6, PlayerGrenadeContinueCASAnimCB }, { 7, PlayerGrenadeContinueCASAnimCB }, { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB }, { 10, PlayerGrenadeContinueCASAnimCB }, { 11, PlayerGrenadeContinueCASAnimCB }, { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB }, { 14, PlayerGrenadeContinueCASAnimCB }, { 15, PlayerGrenadeContinueCASAnimCB }, { 16, PlayerGrenadeReleaseCASAnimCB },
    { -1, 0 },
};

/* SF2 prototype 0x80107890 */
CASAnimCB iCallbackWK[3] = {
    { 11, PlayerLeftFootCASAnimCB }, { 23, PlayerRightFootCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801078A8 */
CASAnimCB iCallbackCW[3] = {
    { 3, PlayerLeftFootCASAnimCB }, { 13, PlayerRightFootCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801078C0 */
CASAnimCB iCallbackRN[3] = {
    { 7, PlayerLeftFootCASAnimCB }, { 14, PlayerRightFootCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801078D8 */
CASAnimCB iCallbackLAND[2] = {
    { 1, PlayerLandCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801078E8 */
CASAnimCB iCallbackKIKDR[2] = {
    { 21, PlayerOpenDoorCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801078F8 */
CASAnimCB iCallbackDEATHCAM[2] = {
    { 1, GameCamDeathViewCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107908 */
CASAnimCB iCallbackLONGJUMP[2] = {
    { 3, MovementLongJumpCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107918 */
CASAnimCB iCallbackHANDTASER[3] = {
    { 1, PlayerKnifeCASAnimCB }, { 9, PlayerKnifeCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107928 */
CASAnimCB iCallbackSLASH_STAND[5] = {
    { 1, PlayerKnifeCASAnimCB }, { 9, PlayerKnifeCASAnimCB }, { 12, PlayerKnifeCASAnimCB }, { 15, PlayerKnifeCASAnimCB },
    { -1, 0 },
};

/* SF2 prototype 0x80107948 */
CASAnimCB iCallbackSLASH_KNEEL[5] = {
    { 1, PlayerKnifeCASAnimCB }, { 12, PlayerKnifeCASAnimCB }, { 15, PlayerKnifeCASAnimCB }, { 18, PlayerKnifeCASAnimCB },
    { -1, 0 },
};

/* SF2 prototype 0x80107968 */
CASAnimCB iCallbackSLIT[2] = {
    { 15, PlayerKnifeCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107978 */
CASAnimCB iCallbackGOGGLES_ON[2] = {
    { 13, PlayerGogglesCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107988 */
CASAnimCB iCallbackGOGGLES_OFF[2] = {
    { 9, PlayerGogglesCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107998 */
CASAnimCB iCallbackSNDSTRLD1B[3] = {
    { 6, WeaponPlayReloadSndCASAnimCB }, { 19, WeaponPlayReloadSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801079B0 */
CASAnimCB iCallbackSNDRN1RLD[3] = {
    { 5, WeaponPlayReloadSndCASAnimCB }, { 9, WeaponPlayReloadSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801079C8 */
CASAnimCB iCallbackSNDST2RLD_RN2RLD_KN2RLD[3] = {
    { 4, WeaponPlayReloadSndCASAnimCB }, { 11, WeaponPlayReloadSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801079E0 */
CASAnimCB iCallbackSNDWK1RLD_WK2RLD[3] = {
    { 6, WeaponPlayReloadSndCASAnimCB }, { 18, WeaponPlayReloadSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x801079F8 */
CASAnimCB iCallbackSNDCW2RLD[3] = {
    { 6, WeaponPlayReloadSndCASAnimCB }, { 15, WeaponPlayReloadSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107A10 */
CASAnimCB iCallbackSNDRNLUN0[2] = {
    { 16, PlayerRollSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107A20 */
CASAnimCB iCallbackSNDRNLUN2[2] = {
    { 14, PlayerRollSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107A30 */
CASAnimCB iCallbackSNDSTROL0[2] = {
    { 10, PlayerRollSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107A40 */
CASAnimCB iCallbackSNDSTROL2[2] = {
    { 12, PlayerRollSndCASAnimCB }, { -1, 0 },
};

/* SF2 prototype 0x80107A50 */
CASAnimCB iCallbackSNDKNROL[2] = {
    { 9, PlayerRollSndCASAnimCB }, { -1, 0 },
};

unsigned int D_801110BC[15] = {
    0x00180001, 0xFFFF0000, 0x000000FF, 0x00000001, 0x0000000E, 0x00000001, 0xFFFF0000, 0x000000FF,
    0x00000002, 0x0000000F, 0x00000002, 0xFFFF0000, 0x000000FF, 0x2A0000FF, 0x0000000E,
};
