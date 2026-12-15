#ifndef SF3_MISSION_NAMES_H
#define SF3_MISSION_NAMES_H

/* The level table selects a FOG bank. Entry addresses can overlap across banks. */
#ifdef SF_PS1_MATCHING
#define GenericInit                              SF3FOG_GenericNoOp
#define Africa1Init                              SF3FOG_Africa1GatedCall
#define AFRICA2Init                              SF3FOG_Africa2ClearState
#define Jungle3Init                              SF3FOG_Jungle3Install
#define Arena1Init                               SF3FOG_Arena1ResetState
#define gLevelSpecificInit                       D_8015E9C0
#define FALLINGObjDispatch                       SF3FOG_Africa2BoulderDispatch
#define iCaveinStartCallback                     SF3FOG_Africa2TriggerChain
#define iCaveinStopCallback                      SF3FOG_Africa2Smoke
#define MultiPlayerTrashTalk                     SF3FOG_Arena1PlayPlayerCue
#define MultiPlayerFindSpawnPoint                SF3FOG_Arena1ChooseSpawn
#define MultiPlayerCheckInterfacesOff            SF3FOG_Arena1Done
#define MultiPlayerHandleDeath                   SF3FOG_Arena1ClaimResult
#define jungle3BossToss                          SF3FOG_Jungle3ReactToThreat
#define iJungle3DamageDestroyedCallback          SF3FOG_Jungle3Destroyed
#define iJungle3FinishInit                       SF3FOG_Jungle3ObjectEvent
#endif

#endif
