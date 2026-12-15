"""Build closed, fixed-address US links from the original relocatable build outputs."""
from collections import defaultdict
from dataclasses import dataclass
import hashlib
import json
import os
from pathlib import Path
import struct

import source_units
from bootstrap_matching import ROOT, linux_run
from elf32 import read_elf, write_text_elf
import arena1_bindings
import cas_link
import main_roles
import message_link
import pickup_link
import init_player_bindings
import level_entry_link
import match_data
import match_overlay_data
import match_overlay_sdk
import match_sdk
import match_shared
import main_sdk_private
import jungle3_bindings
import movie_card_events
import movie_card_tables
import movie_press_link
import overlay_literals
import standalone_link_bindings
import title2_names
import title_card_start
import title_leave
import standalone_rodata
import title_save_fields
import psyq_lib
import sdk_tags

BUILD = ROOT / "local/build/combined"
GP = 0x80121938
TEXT_STORAGE = {
    "_patch1Array": (0x800112FC, 12 * 4),
    "gSortInfo": (0x8001CD9C, 4),
    "D_8001D7A8": (0x8001D7A8, 8),
    "gLOSFace": (0x8009BDEC, 4),
    "gTestHit": (0x8009BF68, 8),
}
# Startup clears [0x801221D8,0x80146950). Only allocate supported views.
# The two player records have stride 0x594 (cas_process, collision_gobj2_hot_boxes).
RUNTIME = {
    **TEXT_STORAGE,
    "sf_hog_entry_80122288": (0x80122288, 4),
    "D_801222A0": (0x801222A0, 4),
    "D_801222C8": (0x801222C8, 1),
    "D_801222D4": (0x801222D4, 4),
    "D_80122300": (0x80122300, 4),
    "D_801223E0": (0x801223E0, 4),
    "D_80122380": (0x80122380, 4),
    "snSavedReturn": (0x8012278C, 4),
    # MainLoop state 7 sets this byte. INIT and PlayerClearNoFallFlag clear
    # it before the next action.
    "sf3_player_no_fall_flag": (0x801223A8, 1),
    # EGSDisplayFlashlightInit writes words 0..7 and 19 down through 16.
    "gFogFlashlight": (0x80123510, 20 * 4),
    **init_player_bindings.RUNTIME,
    "sf_level_objective_tick_801222BC": (0x801222BC, 4),
    # US objective strings contain one %d. Longest is 36 bytes, so allow
    # a full signed decimal including sign and NUL. Reserve only that view.
    "D_80127BA0": (0x8012AD68, 36 - 2 + 11 + 1),
    "contactScratchBase": (0x80139D20, 32),
    # GLOBAL.DAT string 31 has one %s, the longest button name is 3 bytes.
    "mContactLianXingMsg": (0x8013C038, 42 - 2 + 3 + 1),
    # Indexed face pointers end at the edge workspace (0x80140FE8).
    "negatedList": (0x801409A8, 400 * 4),
    # iEdgeValidate uses four sets of five vectors, a 16-byte validity
    # array, an input matrix and one face with four vertices and a normal.
    "D_8013C7E8": (0x80140FE8, 4 * 5 * 16 + 16),
    "D_8013C938": (0x80141138, 32),
    "D_8013C958": (0x80141158, 4 + 5 * 16),
    # sf_func_800B9C64 constructs exactly one floor quad and returns
    # its Face. Its flag and four SVECTORs have independent stores.
    "D_80122780": (0x80122780, 1),
    "D_80140958": (0x80140958, 48),
    "D_80140988": (0x80140988, 4 * 8),
    # Static move record lies between lensFlareLimitY and gSceneryAnims.
    "dummyMoveInfo": (0x801411E0, 400),
    "D_801222AC": (0x801222AC, 4),
    "mNextTickAllowMsgIncompleteObjectives": (0x801222C4, 4),
    "D_8011F580": (0x801222D0, 4),
    "generatorActivationList": (0x801222DC, 4),
    "D_80122314": (0x80122314, 1),
    "gScriptedCamObjID": (0x80122334, 4),
    "gScriptedCamActive": (0x80122338, 1),
    "gScriptedCamPoint": (0x8012233C, 4),
    "D_80122344": (0x80122344, 4),
    "playerWeaponActionPending": (0x80122348, 4),
    "D_8012234C": (0x8012234C, 4),
    "D_80122350": (0x80122350, 4),
    "D_80122360": (0x80122360, 4),
    "gScriptedCamEndCallback": (0x80122368, 4),
    "D_801223AC": (0x801223AC, 1),
    "D_801223D4": (0x801223D4, 1),
    # iCmnFileStringTable retains only the first common string and the count.
    "D_801223C4": (0x801223C4, 4),
    "D_801223D8": (0x801223D8, 4),
    "D_8012241C": (0x8012241C, 1),
    "D_80122434": (0x80122434, 1),
    # OBJ_EFX increments and clears the camera scroll count. OBJ_ROT
    # sets the adjacent pitch to 128 and decrements it on updates.
    "activeScrollEffects": (0x8012245C, 4),
    "gRotationPitch": (0x80122460, 4),
    # OBJ_LDET's dispatch and trigger share a word, a halfword and a byte.
    "ldetThreshold": (0x801223BC, 4),
    "ldetObjectID": (0x801223C8, 2),
    "ldetArmed": (0x801223F8, 1),
    "gNotKilledByMovingObject": (0x80122464, 1),
    "D_80122474": (0x80122474, 1),
    "D_80122596": (0x80122596, 2),
    "playAllClearID": (0x80122628, 2),
    "mXAScenes": (0x80122644, 4),
    "mXADisc": (0x80122648, 4),
    "mXAScenesCDLoc": (0x80122650, 4),
    "mXAStallTicks": (0x80122664, 4),
    "mXALastPos": (0x8012266C, 4),
    "sf3_stream_hog_sector": (0x80122700, 4),
    "sf3_stream_hog_header": (0x80122704, 4),
    "gStreamingHog": (0x8012273C, 4),
    "D_80122744": (0x80122744, 4),
    "gStreamingModelSlot": (0x8012274C, 2),
    "gStreamingModelName": (0x80122750, 4),
    "gModelHogs": (0x80122754, 8),
    "gStreamingModel": (0x8012275C, 4),
    "gStreamingModelGobjID": (0x80122778, 2),
    "mObjectTargetableList": (0x8012F9B8, 4 + 3 * 4),
    "mHStringObjectInfo": (0x8012F9C8, 36),
    "gObjectStringTable": (0x8012F9EC, 164),
    "D_801369E8": (0x801369E8, 16),
    "D_801369F8": (0x801369F8, 3 * 4),
    "D_80136A08": (0x80136A08, 3 * 4),
    # StringInitMessages clears two (message, key) pairs, ending at gStringTable.
    "mStringSubObjectiveInfo": (0x8013C318, 2 * 8),
    "gModelHeaders": (0x80140494, 80),
    "ssSubtitlePacket": (0x801406E4, 32),
    "D_80140704": (0x80140704, 40),
    "ssSubtitleBuffer": (0x80140730, 256),
    "gSceneryAnims": (0x80141370, 48),
    "gSceneryMasterAnims": (0x801413A0, 48),
    "mScenerySlotModels": (0x801413D0, 16),
    # EGSDisplaySortSector caps the count at 95 and indexes by 32 bytes.
    "D_80122224": (0x80122224, 4),
    "D_801240A0": (0x801240A0, 95 * 32),
    # Render's three GP loads use +4, the tick word updated by ServiceCallbacks.
    "gSystemClock": (0x80122264, 8),
    "gNumSectors": (0x801222F8, 4),
    "gInEOLState": (0x801222FC, 1),
    "gPointSourceHMD": (0x801221E8, 4),
    "gOutPacket": (0x801221EC, 2 * 4),
    "masterAnimTMDs": (0x80122204, 4),
    "lastMessage": (0x80122218, 8),
    "masterAnims": (0x80122220, 4),
    "gHMDVertTriplets": (0x80122234, 2),
    "gMaxPackets": (0x8012223C, 2),
    "gInfraredColor": (0x80122240, 4),
    "gImageSize": (0x8012224C, 4),
    "gGabeInCamera": (0x80122250, 1),
    "gControllerSendBuf": (0x80122254, 2 * 2),
    "gControllerSendFlag": (0x80122258, 2),
    "gScreenWidth": (0x8012225A, 2),
    "gScreenHeight": (0x8012225C, 2),
    "gCounterCallbackList": (0x8012226C, 4),
    "gIsCounterCallbackCodeInProgress": (0x80122270, 1),
    "ssScriptFlag2": (0x80122278, 1),
    "gStallCallback": (0x80122284, 4),
    "sf_sys_demo_string_8012227C": (0x8012227C, 4),
    "sf_sys_demo_blink_80122280": (0x80122280, 1),
    "gExeTickTimerList": (0x80122290, 4),
    "gStallFaded": (0x80122294, 1),
    "gStallTicks": (0x80122298, 2),
    "gStallLoaded": (0x8012229C, 1),
    "sf3_fog_object_event_hook": (0x801222A8, 4),
    "gLevelUniqueGameObjCount_801222B0": (0x801222B0, 4),
    "gLevelGameObjCount": (0x801222B4, 4),
    "D_801222B8": (0x801222B8, 4),
    "gWorldBin": (0x801222F4, 4),
    "gBriefings": (0x80122318, 4),
    "gObjectives": (0x801222C0, 4),
    "gNextTickAllowMsgLongText": (0x801222CC, 4),
    "objActivationList": (0x801222E0, 4),
    "relocHog": (0x801222E8, 4),
    "gameObjectsModelInfo": (0x801222EC, 4),
    "generatorInfo": (0x80122308, 4),
    "gLevelMenuHogHeader": (0x80122310, 4),
    "wpnID": (0x80122340, 4),
    "gLevelAlerted": (0x8012230C, 1),
    "Sf3CameraGlobal1": (0x8012231C, 4),
    "gCameraList": (0x80122320, 8),
    "Sf3CameraGlobal3": (0x80122328, 4),
    "Sf3CameraGlobal2": (0x8012232C, 4),
    "mScriptedCamInUse": (0x80122330, 4),
    "gExeTick": (0x80122354, 4),
    "gCurrentDisc": (0x80122358, 1),
    "sf_level_permanent_hog_word": (0x8012235C, 4),
    "Sf3TargetMarkerRole": (0x80122364, 4),
    "gSaveContinueFlag": (0x8012236C, 4),
    "gMultiPlayerFlag": (0x80122374, 1),
    "gLevelReady": (0x80122378, 1),
    # INIT selects a signed objective index or -1. Both BNR consumers
    # sign-extend that single byte when passing it to LevelMissionFailed.
    "sneakFailObjective": (0x801222F0, 1),
    "gSneakFailObjID": (0x8012237C, 2),
    "gDifficultyHard": (0x80122388, 1),
    "targetDistanceLimit": (0x80122384, 4),
    "gPlayerArmor": (0x801223C0, 4),
    "mSaveEOLLock": (0x8012238C, 4),
    "gMissionFailed": (0x80122390, 1),
    # OBJ_PARA clears both heads. Reset queues an available chute, attach
    # moves it to the active list, stop reverses the move.
    "paraAvailable": (0x80122394, 4),
    "paraActive": (0x801223CC, 4),
    "gNightVisionGobjID": (0x80122398, 2),
    "gHanLvlHogFile": (0x8012239C, 4),
    "mSndListenAtCamera": (0x801223A0, 1),
    "D_801223A4": (0x801223A4, 1),
    "gTerrSectorCount": (0x801223B0, 4),
    "gNPCGeneratorCount": (0x801223B4, 4),
    "gSystemTick": (0x801223B8, 4),
    "gTerrSector": (0x801223D0, 4),
    "D_801223DC": (0x801223DC, 1),
    "gSuperAmmo": (0x801223E4, 1),
    "gPlayerHitpoints": (0x801223E8, 4),
    "D_801223EC": (0x801223EC, 4),
    "gCheatInfo": (0x801223F4, 4),
    "gLevelIsGabe": (0x801223FC, 2 * 4),
    "gLevelIsCarryover": (0x80122404, 2 * 4),
    "sf3_level_timer_target_word": (0x80122414, 4),
    "gSectorMap": (0x80122418, 4),
    "gPlayerRadioFlag": (0x80122420, 1),
    "gLevDataCollideY": (0x8012242C, 2),
    "mSndFarSoundsEnabled": (0x80122428, 1),
    "gLevData": (0x80122430, 4),
    "gUsingSndBigFire": (0x80122438, 1),
    "gParachuteSystemGobjID": (0x8012243C, 4),
    "mCASDelayGobjID": (0x80122440, 2),
    "mCASDelayTime": (0x80122444, 4),
    "mCASDelayStartTime": (0x80122448, 4),
    "gCASActionData": (0x8012244C, 4),
    "gCASAnimData": (0x80122450, 4),
    "mTargetLastMoving": (0x80122468, 4),
    "gTaserGobjID": (0x8012246C, 2),
    "mWeaponPickupDefaultData": (0x80122470, 4),
    "mMovementTeleportRequestCount": (0x80122478, 4),
    "SfTaserWaveMagnitude": (0x8012247C, 4),
    "SfTaserWaveDrift": (0x80122480, 4),
    "SfTaserWavePhase": (0x80122484, 4),
    "phaseY0": (0x80122488, 2),
    "phaseY1": (0x8012248A, 2),
    "phase0": (0x8012248C, 2),
    "phase1": (0x8012248E, 2),
    "phase2": (0x80122490, 2),
    "phase3": (0x80122492, 2),
    "phase4": (0x80122494, 2),
    "phase5": (0x80122496, 2),
    "phase6": (0x80122498, 2),
    "phase7": (0x8012249A, 2),
    "D_8012249C": (0x8012249C, 4),
    "sf_particle_update_fire_light_fader_8011f750": (0x801224A0, 1),
    "sf_particle_update_fire_light_blast_mark_flag_8011f751": (0x801224A1, 1),
    "particleInitLife": (0x801224A4, 4),
    "particleInitColor": (0x801224A8, 4),
    "particleInitColorMask": (0x801224AC, 4),
    "particleInitColorDelta": (0x801224B0, 4),
    "D_801224B4": (0x801224B4, 4),
    "D_801224B8": (0x801224B8, 4),
    "D_801224BC": (0x801224BC, 4),
    "camera": (0x801224C0, 4),
    "camera2": (0x801224C4, 4),
    "fireLightScale": (0x801224C8, 2),
    "emitterLineSlope": (0x801224CC, 4),
    "emitterType": (0x801224D0, 4),
    "sf3_particle_angle": (0x801224D4, 8),
    "particleInitVelMask": (0x801224DC, 4),
    "particleInitVelShift": (0x801224E0, 4),
    "SfTaserGroup": (0x801224E4, 4),
    "taserShooterGobj": (0x801224E8, 4),
    "SfTaserLength": (0x801224EC, 2),
    "SfTaserLengthStart": (0x801224EE, 2),
    "SfTaserSegments": (0x801224F0, 2),
    "taserTargetBone": (0x801224F2, 1),
    "SfTaserPlayerAnim": (0x801224F3, 1),
    "taserScopeMode": (0x801224F4, 1),
    "gtVRamTP": (0x801224F6, 2),
    "gtCLUT": (0x801224F8, 2),
    "gtVRamX": (0x801224FA, 2),
    "gtVRamY": (0x801224FC, 2),
    "gtVRamW": (0x801224FE, 2),
    "gtVRamH": (0x80122500, 2),
    "D_80122502": (0x80122502, 2),
    "D_80122504": (0x80122504, 2),
    "D_80122506": (0x80122506, 2),
    "D_80122508": (0x80122508, 2),
    "tracerGroup": (0x8012250C, 4),
    "D_80122510": (0x80122510, 2),
    "particleTaserState": (0x80122514, 2),
    "gParticleFloorY": (0x80122518, 4),
    "particleInitRadius": (0x8012251C, 2),
    "particleFloorY": (0x80122520, 2),
    "D_80122524": (0x80122524, 4),
    "particleInitFlag": (0x80122528, 4),
    "shellGroup": (0x8012252C, 4),
    "D_80122530": (0x80122530, 1),
    "particleFireWaveFlag": (0x80122534, 1),
    "externalWindFlag": (0x80122538, 1),
    "numActiveGroups": (0x8012253C, 2),
    "groupUpdateList": (0x80122540, 4),
    "camera2Particle": (0x80122544, 4),
    "player2UpdateFlag": (0x80122548, 1),
    "D_8011F7FC": (0x8012254C, 1),
    "D_80122550": (0x80122550, 2),
    "D_80122554": (0x80122554, 4),
    "numActiveParticles": (0x80122558, 2),
    "particleGroupPool": (0x8012255C, 4),
    "particleHotboxDepth": (0x80122560, 4),
    "prevFireLightGroup": (0x80122564, 4),
    "fireLightGroup": (0x80122568, 4),
    "particleHotboxWidth": (0x8012256C, 4),
    "numGroups": (0x80122570, 2),
    "particleInHotboxCounter": (0x80122574, 4),
    "D_80122578": (0x80122578, 1),
    "D_8012257C": (0x8012257C, 1),
    "particleHotboxFlag": (0x80122580, 1),
    "groupUpdateListIndex": (0x80122584, 2),
    "D_80122588": (0x80122588, 1),
    "D_8012258C": (0x8012258C, 2),
    "npcGetActiveIndex": (0x80122590, 4),
    "npcScheduleIndex": (0x80122594, 1),
    "D_80122595": (0x80122595, 1),
    "pathInfo": (0x80122598, 4),
    "deactivatedIDTick": (0x8012259C, 4),
    "npcReturnEnemyNPCIDIndex": (0x801225A0, 1),
    "NPCPopRemoveID": (0x801225A8, 2),
    "pointActionMoveMode": (0x801225AC, 2),
    "D_801225B0": (0x801225B0, 2),
    "npcDeathfallScreamFlag": (0x801225B8, 1),
    # The player path stores one word in the LOS update. The view
    # cone check and visibility helper both apply the 160-unit margin.
    "npcVisibilityDistance": (0x801225BC, 4),
    "D_801225C0": (0x801225C0, 2),
    "D_801225C4": (0x801225C4, 2),
    "msggameDamageSenderID": (0x801225C8, 2),
    "NPCEndActivationFlag": (0x801225CC, 1),
    "D_801225D0": (0x801225D0, 1),
    "npcCluelessVisibilityOverride": (0x801225D8, 4),
    "npcCombatVisibilityOverride": (0x801225DC, 4),
    "aimID": (0x801225E0, 2),
    "NPCPopAddID": (0x801225E4, 2),
    "D_801225E8": (0x801225E8, 4),
    "D_801225EC": (0x801225EC, 1),
    "npcGenSlotInc": (0x801225F0, 2),
    "npcGeneratorDirection": (0x801225F4, 1),
    "generatedID": (0x801225F8, 2),
    "mNPCAlertGobjID": (0x801225FC, 2),
    "npcGrenadeLandedCheck": (0x80122600, 1),
    "D_80122604": (0x80122604, 2),
    "sf_npc_threat_limit_8012260C": (0x8012260C, 2),
    "generatorSlotID": (0x80122610, 2),
    "NPCNumActive": (0x80122614, 1),
    "npcGrenadeThrowerID": (0x80122618, 4 * 2),
    "mNPCAlertActive": (0x80122620, 1),
    "D_80122624": (0x80122624, 1),
    "rightHitMinCos": (0x8012262C, 4),
    "leftHitMinCos": (0x80122630, 4),
    "frontHitMinCos": (0x80122634, 4),
    "backHitMinCos": (0x80122638, 4),
    "D_8012263C": (0x8012263C, 1),
    "damagePacketListStart": (0x8012263D, 1),
    "damagePacketListAllocIndex": (0x8012263E, 1),
    "mMMD": (0x80122640, 4),
    "mSndMMD": (0x8012264C, 4),
    "D_80122654": (0x80122654, 4),  # SysInitSound's bank pointer
    "mStereoModeFlag": (0x8012265C, 1),
    "mPeriodicSndBankIndex": (0x80122660, 4),
    "mXATrash": (0x80122668, 4),
    "mPeriodicSongIndex": (0x80122670, 4),
    "mPeriodicSongFlag": (0x80122674, 1),
    "losHitCount": (0x80122678, 4),
    "losWindowCount": (0x8012267C, 4),
    "losBlocker": (0x80122680, 4),
    "losSourceGobj": (0x80122684, 4),
    "losResultCount": (0x8012268C, 4),
    "losTestHit": (0x80122694, 4),
    "losSortedCount": (0x80122698, 4),
    "contactScratch": (0x801226A0, 4),
    "D_801226A4": (0x801226A4, 2),
    "losSourceWeapon": (0x801226A8, 4),
    "D_801226B8": (0x801226B8, 4),
    "losEndPointZ": (0x801226BC, 2),
    "gTerrainCache": (0x801226C4, 4),
    "gNumTerrainDataBlocks": (0x801226C8, 4),
    "gTerrainCacheFreeBlocks": (0x801226CC, 4),
    "terrainHeader": (0x801226D4, 4),
    "terrainCacheBase": (0x801226D8, 4),
    "gTerrainCacheInactiveBlocks": (0x801226DC, 4),
    "gTextureCache": (0x801226E0, 4),
    "gSectorsPerBlock": (0x801226E8, 4),
    "streamCdPosition": (0x801226EC, 4),
    "mSwapState": (0x801226F0, 1),
    "sf3_stream_run_head": (0x801226F4, 4),
    "cdResult": (0x801226F8, 8),
    "sf3_stream_pause_head": (0x80122708, 4),
    "D_8012270C": (0x8012270C, 8),
    "sf_text_window_rect": (0x80122714, 8),
    "mShadowRequestList": (0x8012272C, 4),
    "D_80122730": (0x80122730, 4),
    "mNextUpdate": (0x8012271C, 4),
    "gTextCamera": (0x80122720, 4),
    "gDeviceDetonated": (0x80122724, 1),
    "sf3_save_word_2728": (0x80122728, 4),
    "ssSubtitleFrames": (0x80122734, 4),
    "ssCurrentEvent": (0x80122738, 2),
    "ssRadioScript": (0x80122760, 4),
    "ssLevelScript": (0x80122764, 4),
    "ssData": (0x8012276C, 4),
    "ssThis": (0x80122770, 4),
    "ssScriptCount": (0x80122774, 2),
    "ssCurrentScript": (0x8012277C, 4),
    "gTrackBase": (0x80122784, 4),
    "CueNextRead": (0x80122790, 4),
    "CueNextWrite": (0x80122794, 4),
    "gStartPos": (0x80122798, 4),
    "gEndPos": (0x8012279C, 4),
    "gIndex": (0x801227A0, 4),
    "sf3_xa_callback_context_word": (0x801227A4, 4),
    "sf3_xa_callback_argument_word": (0x801227A8, 4),
    "D_801227AC": (0x801227AC, 16),
    # Five cameras, two screens per camera, indexed like gOtbl.
    "gDrawAreaPackets": (0x801227BC, 10 * 12),
    "gDrawOffsetPackets": (0x8012283C, 10 * 12),
    "gDrawCenters": (0x801228BC, 10 * 4),
    "sf_view_801228E4": (0x801228E4, 32 + 4),
    # Init clears the used word at offsets 2236 down to 0 in steps
    # of 172. FindFreeHAnimation probes the same fourteen records.
    "gHAnimationArray": (0x80122908, 14 * 172),
    "gOtbl": (0x80123270, 10 * 20),
    "gPointSourceArray": (0x80123338, 10 * 44),
    "sf_view_flag_801235B0": (0x801235B0, 80),
    "sf_ws_matrix_80123600": (0x80123600, 32),
    "D_80123620": (0x80123620, 32),
    "sf_ws_matrix_80123640": (0x80123640, 32),
    "gCameraArray": (0x80123660, 5 * 480),
    # EGSDisplaySort publishes a run byte, count, selected index and
    # 16-byte position/angle records for SortGs. Only reserve the
    # first proven record. The list walk has no explicit capacity.
    "D_801221FC": (0x801221FC, 1),
    "counter2": (0x801221F8, 4),
    "sf_fog_scrim_info_word": (0x80122200, 4),
    "counter1": (0x8012220C, 4),
    "D_80122230": (0x80122230, 4),
    "D_80122238": (0x80122238, 2),
    "D_80124050": (0x80124050, 16),
    "gDisplayInterruptPool": (0x80123FC0, 12 * 12),
    "lightVector": (0x80124090, 4 * 4),
    "gDamagePolys": (0x80124CA0, 60 * 56),
    # SortHMDs collects six models, then uses four ordering-table slots per model.
    "D_801259C0": (0x801259C0, 6 * 4),
    "D_801259D8": (0x801259D8, 6 * 2),
    "D_801259E4": (0x801259E4, 6 * 4),
    "D_80125A00": (0x80125A00, 24 * 24),
    "hmdOtbl": (0x80125C40, 24 * 20),
    "D_80125E20": (0x80125E20, 6 * 4),
    "gImages": (0x80125E38, 5 * 68),
    "D_80125F8C": (0x80125F8C, 24 * 8),
    "gControllerStates": (0x8012604C, 8 * 60),
    "gControllerBufSlot": (0x8012622C, 2 * 34),
    "mVibInstr": (0x8012627C, 6 * 16),
    "gFrameTicks": (0x801262DC, 100 * 4),
    "gCallbackArray": (0x8012646C, 5 * 16),
    # EGSListInit chains 910 nodes with value, previous and next words.
    "sf3_list_pool": (0x80126714, 910 * 12),
    "sf3_file_slots": (0x801291BC, 5 * 20),
    # EGSFileOpenFog copies 144 words through EGSMiscMemcpy.
    "sf3_fog_header_buffer": (0x80129220, 144 * 4),
    "gExeTickTimerPool": (0x80129460, 16 * 12),
    # SysInit clears 100 entries at a 28-byte stride; SysPostMessage indexes +4.
    "sysMsgQueue": (0x80129520, 4),
    "sf3_sys_messages": (0x80129524, 100 * 28),
    # SysCopyMsgQueue copies at most the posted count, once per priority match.
    "D_8012A020": (0x8012A020, 4 + 100 * 28),
    "sf_sys_demo_sprites_8012AB20": (0x8012AB20, 5 * 16),
    "gMovieInfo": (0x8012AB70, 24),
    # SysStall appends ".OVL" to MENU, MENU2 or MOVIE, including the NUL.
    "gStallName": (0x8012AB88, 10),
    "gMovieStartSector": (0x8012AB98, 27 * 4),
    "gMovieEndSector": (0x8012AC04, 27 * 4),
    "gMoveRequests": (0x8012AC70, 30 * 4),
    "gPrevMoveRequests": (0x8012ACF0, 30 * 4),
    "mLevelObjectives": (0x8012AE68, 0x178 + 2 * 256),
    # INIT +0x5340 consumes eight records from iLevFileTextures, ending
    # at the briefing buffer. The last two fields are bytes 88 and 89.
    "D_8012B1E0": (0x8012B1E0, 8 * 92),
    # iLevelLoadDatFileInit publishes two records and clears both counts.
    "mLevelBriefings": (0x8012B4C0, 2 * 24),
    # iCameraSeekToTarget shares nine signed words and six vectors plus three limits.
    "gCamSeekScalar_8012B4F0": (0x8012B4F0, 9 * 4),
    "gCamSeekVector_8012B520": (0x8012B520, 6 * 16 + 3 * 4),
    "gCameraOriginalProjections": (0x8012B58C, 2 * 4),
    "Sf3CameraBuffer0": (0x8012B5A0, 0x230),
    "Sf3CameraBuffer1": (0x8012B7D0, 0x1950),
    "gCameraOriginalMatrices": (0x8012D120, 2 * 32),
    # INIT +0xC4B8 writes thirteen 32-byte move packets and thirteen
    # 8-byte source rectangles. Both MAIN scrim loops reuse the same packets.
    "mPMI": (0x8012D1C0, 13 * 32),
    "D_8012D360": (0x8012D360, 13 * 8),
    "levelHmdBlocks": (0x8012D3C8, (165 + 20) * 4),
    **standalone_link_bindings.MAIN_MP_RUNTIME,
    "gPlayerInfo": (0x8012D79C, 0x594),
    "gPlayer2Info": (0x8012DD30, 0x594),
    "gSysInfo": (0x8012E2C4, 4),
    "sf3_game_sys_table_slot": (0x8012E2C8, 4),
    "gNPCGrenadeGobj": (0x8012E2D0, 3 * 4),
    "D_8012E32C": (0x8012E32C, 30),
    "InitBytes_8012E358": (0x8012E358, 2 * 39),
    # The 0x1000-byte level read ends where CASGetHipMotion writes row one.
    "D_8012E3A8": (0x8012E3A8, 0x1000),
    "hipMotionRows": (0x8012F3A8, 14 * 4),
    # iCASCopyRequestList sets one byte per action ID. CASProcessActionRequests clears it.
    "mActFlagList": (0x8012F3E8, 149),
    "gCASActionList": (0x8012F480, 149 * 4),
    "gCASAnimDataList": (0x8012F6D4, 185 * 4),
    "gObjectSoundTable": (0x8012FA90, 4 + 8 * (3 * 2 + 1 + 4)),
    "gSavedPointDir": (0x8012FAEC, 16),
    "gSavedPointPos": (0x8012FAFC, 16),
    # Multiple INIT constructors supply the same mode-zero TargetInfo.
    # TargetInitGobj uses 512 bytes for its own allocation of this record.
    "D_8012FB0C": (0x8012FB0C, 512),
    "mFlashlightData": (0x8012FD50, 17 * 4),
    "mTargetTimerList": (0x8012FD94, 8 * 8),
    "mJoyBtnInfo": (0x8012FDD4, 2 * 8 * 16 * 24),
    "D_801315D4": (0x801315D4, 6 * 44),
    "D_801316E4": (0x801316E4, 4 * 44),
    "D_80131794": (0x80131794, 4 * 44),
    "sf3_sprite_temporary": (0x80131844, 42 * 44),
    "sf3_sprite_temporary_lengths": (0x80131F84, 42 * 4),
    # SpriteCreateFootFX initializes the records at +0 and +44, ending at gMapList.
    "sf3_foot_fx_texture_table": (0x8013202C, 2 * 44),
    "gMapList": (0x80132084, 83 * 16),
    "dummyCobjInfo": (0x801325B4, 20),
    "sf_weapon_tip_matrix_801325c8": (0x801325C8, 32),
    "mWeaponFramePool": (0x801325E8, 30 * 36),
    "mWeaponNext": (0x80132A28, 40),
    "mWeaponPrev": (0x80132A58, 40),
    "mWeaponAnimPool": (0x80132A80, 30 * 4),
    "mWeaponUsed": (0x80132AF8, 30 * 4),
    "gWeaponInfo": (0x80132B70, 40 * 36),
    "mMovementTeleportRequestList": (0x80133110, 4 * 60),
    "tracerAxis": (0x80133200, 16),
    "tracerTip": (0x80133210, 16),
    "fireLightPos": (0x80133220, 16),
    "emitterMask": (0x80133230, 16),
    "particleInitVel": (0x80133240, 16),
    "D_80133250": (0x80133250, 16),
    "D_80133260": (0x80133260, 16),
    "SfTaserDirection": (0x80133270, 16),
    "taserTargetOffset": (0x80133280, 3 * 4),
    "particleHotboxPos": (0x80133290, 16),
    "emitterPos1": (0x801332A0, 16),
    "emitterPos2": (0x801332B0, 16),
    "D_801332C0": (0x801332C0, 120 * 116),
    "particleWind": (0x80136920, 3 * 4),
    "cosTable": (0x80136930, 32 * 2),
    # Two 52-byte strides, each with a leading flag before its point source.
    "mPointSrcLights": (0x80136970, 2 * 52),
    "sf_npc_face_direction_delta_801369d8": (0x801369D8, 3 * 4),
    "target": (0x80136A18, 5 * 512),
    "moveCASInfo": (0x80137418, 5 * 416),
    "pcPos": (0x80137C38, 16),
    "npcPos": (0x80137C48, 16),
    "npcSlots_80137C58": (0x80137C58, 5 * 4),
    "moveInfo": (0x80137C6C, 5 * 400),
    "genData": (0x8013843C, 5 * 4),
    "mLosOverride": (0x80138450, 4 * 4),
    "npcList": (0x80138460, 11 * 4),
    "gLevelNpcStrings": (0x8013848C, 4 + 2 * 6 * 2 + 8 + 6 * 4),
    "npcActiveIQ": (0x801384C8, 5 * 64),
    "npcGrenadeDestinationPos": (0x80138608, 3 * 16),
    "sf3_npc_hook_second": (0x80138638, 4),
    "sf3_npc_hook_third": (0x8013863C, 4),
    "sf3_npc_hook_first": (0x80138640, 4),
    "D_80138644": (0x80138644, 16),
    "damagePacketList": (0x80138654, 16 * 32),
    "mGasDamageInfo": (0x80138854, 0x24),
    "mSndBankList": (0x80138878, 6 * 4),  # Through the menu bank at index 5.
    "mSndCallbackInfo": (0x801388A0, 3 * 16),
    "mLoopSongUpdateList": (0x801388D0, 8 * 28),
    "D_801389B0": (0x801389B0, 5 * 12),
    "gLevelEOLMSounds": (0x801389EC, 4 + 8 * 3),
    "gLevelSOLMSounds": (0x80138A08, 4 + 8 * 4),
    "forceBasis": (0x80138A2C, 4 * 16),
    "forceWeights": (0x80138A6C, 3 * 2 * 4),
    "mCobjInfoAllocation": (0x80138A84, 115 * 20),
    "losHitsSorted": (0x80139380, 20 * 4),
    "losHitArray": (0x801393D0, 20 * 80),
    "losWindowList": (0x80139A10, 20 * 16),
    "losResultHits": (0x80139B50, 7 * 4),
    "gCobjDummySector_RotBox": (0x80139B6C, 64),
    "D_80139BAC": (0x80139BAC, 20),  # GlSectorInfo in gte_los_loop.c
    "contactFrame": (0x80139BC0, 36),
    "tempAnimFaceVertices": (0x80139BE4, 4 * 4 * 2),
    "gCobjDummySector_Gobj": (0x80139C04, 64),
    "losResultGobjs": (0x80139C44, 7 * 4),
    "D_80139C60": (0x80139C60, 3 * 4),
    "losAnimFace": (0x80139C70, 40),
    "tempAnimFace": (0x80139C98, 40),
    "losLine": (0x80139CC0, 2 * 16),
    "losMatrix308": (0x80139CE0, 32),
    "inverseLosMatrix309": (0x80139D00, 32),
    "mElectrocuteSaved14": (0x80139D40, 32),
    "mElectrocuteSaved6": (0x80139D60, 32),
    "mElectrocuteSaved12": (0x80139D80, 32),
    "mElectrocuteCurrent14": (0x80139DA0, 32),
    "mElectrocuteCurrent6": (0x80139DC0, 32),
    "mElectrocuteCurrent12": (0x80139DE0, 32),
    "mAnimateAimListInfo": (0x80139E00, 7 * 100),
    "sfTuCameraCache": (0x8013A0BC, 16),
    # Uncredited reservation up to the next live array, not a recovered capacity.
    "gSHArray": (0x8013A0CC, 0x8013A2C0 - 0x8013A0CC),
    "gVRAMMap": (0x8013A2C0, 2 * 33 * 16),
    "gTexturePageMap": (0x8013A6E0, 2 * 32),
    # Reserve only the longest formatted path among the 39 level names.
    "terrainHogPath": (0x8013A720, len(b"\\12345678\\WLDEMD.HOG;1\0")),
    "D_8013A748": (0x8013A748, len(b"\\12345678\\VRAM1.HOG;1\0")),
    "sf3_stream_requests": (0x8013A770, 30 * 36),
    "gHotboxQueue": (0x8013ABA8, 30 * 16),
    "mTextSpriteCache": (0x8013AD88, 175 * 16),
    "mStringCache": (0x8013B878, 64 * 28),
    "mWindowList": (0x8013BF78, 8 * 24),
    "gUseMsgs": (0x8013C078, 42 * 4 * 4),
    "gStringTable": (0x8013C328, 36 * 4),
    "D_8013C3B8": (0x8013C3B8, 39 * 4),
    "gLockedStringTable": (0x8013C454, 0x14 + 4 * 4),
    "gUseStringTable": (0x8013C478, 0x100 + 25 * 4),
    "mSolData": (0x8013C5DC, 39 * 176),
    "mPlayerData": (0x8013E0AC, 176),
    "mLevelData": (0x8013E15C, 2156 * 4),
    "mShadowPool": (0x8014030C, 6 * 60),
    "ssEventStack": (0x80140480, 10 * 2),
    "ssScriptArray": (0x80140830, 64 * 4),
    "ssScriptStack": (0x80140930, 10 * 4),
    # INIT +0xEA60 produces both four-element clip limits read at 0x800C1A58.
    "Sf3LensFlareResultsRole": (0x801411B0, 4 * 4),
    "lensFlareLimitX": (0x801411C0, 4 * 4),
    "lensFlareLimitY": (0x801411D0, 4 * 4),
    "GsWSMATRIX_ORG": (0x801413F0, 32),
    "GsIDMATRIX": (0x80141410, 32),
    "GsIDMATRIX2": (0x80141430, 32),
    "GsWSMATRIX": (0x80141450, 32),
    "_LC": (0x80141470, 32),
    "GsLIGHTWSMATRIX": (0x80141490, 32),
    "GpuScratch": (0x801414B0, 336),
    "_que": (0x80141600, 6144),
    "GsGraphScratch": (0x80142E00, 32),
    "GsORGOFSX": (0x80142E20, 2),
    "GsORGOFSY": (0x80142E24, 2),
    "CLIP2": (0x80142E28, 8),
    "PSDCNT": (0x80142E30, 4),
    "PSDGPU": (0x80142E34, 2),
    "PSDIDX": (0x80142E38, 2),
    "PSDBASEX": (0x80142E3C, 4),
    "PSDBASEY": (0x80142E40, 4),
    "GsDRAWENV": (0x80142E44, 92),
    "PSDOFSX": (0x80142EA0, 4),
    "PSDOFSY": (0x80142EA4, 4),
    "POSITION": (0x80142EA8, 2 * 2),
    "GsDISPENV": (0x80142EAC, 20),
    "GsOUT_PACKET_P": (0x80142EDC, 4),
    "DSTACK": (0x80142EEC, 128),
    "PadPortStorage": (0x80142F6C, 624),
    "HWD0": (0x801431DC, 4),
    "VWD0": (0x801431E0, 4),
    "GsLIGHT_MODE": (0x801431E4, 4),
    "GsCLIP3far": (0x801431E8, 4),
    "GsCLIP3near": (0x801431EC, 4),
    "IsoDirectoryStorage": (0x801431F0, 9216),
    "TheCue": (0x801455F0, 8 * 32),
    "sf_xa_sector_header": (0x801456F0, 16 * 4),
    "gAMEGroups": (0x80145730, 16 * 52),
    "gAMERegisters": (0x80145A70, 16),
    "gAMEMacros": (0x80145A80, 16 * 4),
    "gChannelStatus": (0x80145AC0, 24 * 72),
    "StreamInterruptScratch": (0x80146180, 16),
    "StFunc1": (0x80146190, 4),
    "StFunc2": (0x80146194, 4),
    "StEmu_Addr": (0x80146198, 4),
    "StCdIntrFlag": (0x8014619C, 4),
    "CChannel": (0x801461A0, 4),
    "StCHANNEL": (0x801461A4, 4),
    "Stframe_no": (0x801461A8, 4),
    "StRgb24": (0x801461AC, 4),
    "StEndFrame": (0x801461B0, 4),
    "StSTART_FLAG": (0x801461B4, 4),
    "StEmu_Idx": (0x801461B8, 4),
    "Stsector_offset": (0x801461BC, 2),
    "StFinalSector": (0x801461C0, 4),
    "StRingBase": (0x801461C4, 4),
    "StRingAddr": (0x801461C8, 4),
    "StRingIdx1": (0x801461CC, 4),
    "StRingIdx2": (0x801461D0, 4),
    "StRingIdx3": (0x801461D4, 4),
    "StRingSize": (0x801461D8, 4),
    "StStartFrame": (0x801461DC, 4),
    "PadMainStorage": (0x801461E0, 32),
    "PadCmdStorage": (0x80146200, 16),
    "D_80146210": (0x80146210, 48),  # LIBCD BIOS section allocation, not StMode.
    "StMode": (0x80146240, 4),
    "StreamReadyScratch": (0x80146244, 16),
    "gAutoFreeState": (0x80146258, 24),
    "gEnvelopeStatus": (0x80146270, 24 * 2),
    "gEventList": (0x801462A0, 32 * 36),
    "gSRAMFreeNodeStorage": (0x80146720, 17 * 24),
    "FirstFileScratch": (0x801468B8, 48),
    "GlobalCallback": (0x801468E8, 12),
    "_waitTime": (0x801468F4, 4),
    "_startTime": (0x801468F8, 4),
    "_spu_RQ": (0x8014690C, 20),
    "D_80146920": (0x80146920, 16),  # LIBGTE PATCHGTE section allocation.
}
RUNTIME_FIELDS = {
    "gMovieInfo": {"titleStopFlag_GUESS": 3, "D_8012AB73": 3},
    "D_8012E3A8": {"D_8012C110": 0xFFC},
    "gSystemClock": {"sf3_clock_counter_word": 4},
    **standalone_link_bindings.MAIN_MP_FIELDS,
    "gLevelIsGabe": {"D_80122400": 4},
    "D_80140704": {"D_80140710": 12},
    "losLine": {"contactRayX": 0, "contactRayY": 4, "contactRayZ": 8,
                "contactDirX": 16, "contactDirY": 20, "contactDirZ": 24},
    # NPCInitData clears the six category / subtype / status / string rows
    # after the count word, through the last pointer at +56.
    "gLevelNpcStrings": {"npcData_80138490": 4},
    "gLevelIsCarryover": {"gHanHogFile": 4},
    "gUseMsgs": {"useMessageRow6": 6 * 16},
    "mLevelObjectives": {"levelInteractObjectives": 0x24, "gLevelParameters": 0x18},
    "D_8012B1E0": {"D_8012B1E4": 4},
    "mShadowPool": {"InitArray_80140310": 4, "InitArray_80140340": 0x34},
    "StCdIntrFlag": {"D_8014619C": 0},
    "D_8001D7A8": {"D_8001D7AC": 4},
    "gTestHit": {"gTestRay": 4},
    "gOutPacket": {"sf3_packet_area_base": 0, "sf3_packet_area_current": 4},
    "sf3_particle_angle": {"D_8011F784": 0, "D_8011F786": 2, "D_8011F788": 4},
    "D_801332C0": {"D_801332E0": 32},
    "D_80133250": {"D_80133254": 4, "D_80133258": 8},
    "particleWind": {"D_80136924": 4, "D_80136928": 8},
    "cosTable": {"windSin512": 8, "windCos512": 24},
    "mPointSrcLights": {"D_80136974": 4, "D_80136998": 40, "D_801369A0": 48},
    "gWeaponInfo": {**cas_link.FLASH, "itemRow9": 9 * 36, "contactClassParams": 4, "gWeaponSpriteInfo": 8, "D_8012F630": 12,
                    "D_80132B7C": 12, "sf_weaponAimTable_80132B7C": 12,
                    "bonesWeaponTable": 12, "playerWeaponActionReady": 12,
                    "statusTable": 12, "targetStatuses": 12, "gWeaponInfoFlags": 0x10,
                    "D_80132FE4": 31 * 36 + 0x18},
    "mLosOverride": {"D_8013845C": 3 * 4},
    "losWindowList": {"D_80139A18": 8},
    "gCobjDummySector_Gobj": {"D_80139C2C": 0x28},
    "losAnimFace": {"contactMode": 0x14, "contactModeBase": 8},
    "gStringTable": {"D_8013C32C": 4, "contactStrings": 16, "gLevelCheckpointText": 8, "gLevelGameOverText": 32,
                     "D_8013C34C": 36, "D_8013C350": 40, "D_8013C354": 44,
                     "D_8013C358": 48, "D_80138590": 60, "D_80138594": 64,
                     "sniperTargetLabel": 64, "D_8013C36C": 68, "InitArray_8013C3B4": 35 * 4},
    "D_8013C3B8": {"D_8013C404": 19 * 4, "D_8013C42C": 29 * 4, "InitArray_8013C450": 38 * 4},
    "gCameraArray": {"D_80123666": 6, "contactList": 0x8C, "specialContact": 0x1A2,
                     "D_80123800": 0x1A0, "D_80123840": 480,
                     "scrimCameraFlags": 4, "scrimProjection": 4, "scrimViewMode": 0x18,
                     "scrimViewMatrix": 0x1C, "D_80123744": 0xE4,
                     "gLevelSerial": 0x9C, "displayDrawMode": 3 * 480 + 6,
                     "displayOrderingTable": 3 * 480 + 0xA0, "gDisplayLevelType": 3 * 480 + 10,
                     "cameraView": 0x9C, "cameraSector": 416, "sf3_pause_second_camera": 3 * 480},
    "gPlayer2Info": {"sf3_pause_title_display": 0xF8},
    "gPlayerInfo": {"D_8012D7B4": 0x18, "gPlayerInfoE4": 0xE4, "gFlakJacketMarker": 0xF0,
                    "gPlayerCameraF8": 0xF8, "D_8012D9B8": 0x21C, "D_8012DB4D": 0x3B1},
    "POSITION": {"D_80142EAA": 2},
    "gPointSourceArray": {
        "D_8012333C": 4, "D_80123340": 8, "D_80123348": 16,
        "D_80123364": 44, "D_80123368": 44 + 4, "D_80123374": 44 + 16,
    },
    "mSndCallbackInfo": {
        "sf3_xa_quip_id_halfword": 8, "mSndCallbackInfo1": 16, "sf3_xa_queue_word": 16,
    },
}
ALIASES = {
    "sf_main_cheat_available_801223a4": "D_801223A4",
    "D_80121B79": "titleFlagB_80121B79",
    "D_80121B7A": "titleFlagC_80121B7A",
    "D_80122358": "gCurrentDisc",
    "gDrawCameraCount": "gCameraID",
    "sf_sys_empty_text_80121BB0": "sf3_change_fog_primary",
    "sf_sys_demo_flag_801223D4": "D_801223D4",
    "D_80122378": "gLevelReady",
    "D_801222FC": "gInEOLState",
    "D_8012D894": "gPlayerCameraF8",
    "D_8012DE28": "sf3_pause_title_display",
    "scrimViewSlot": "gCameraArray",
    "sf_scrim_add_packet": "a_prim",
    "scrimPacketOut": "GsOUT_PACKET_P",
    "lightDefault": "gFoo",
    "displayMode": "sf3_stream_state",
    "sortSprite": "GsSortFastSprite",
    "sortFast": "GsSortSprite",
    "sortAlternate": "SortHMDs",
    "initLighting": "sf_func_80016BD4",
    "sortScene": "SortEMDs",
    "sortScratch": "SortGs",
    "setPage": "SetDrawTPage",
    "sf3_change_multiplayer": "gMultiPlayerFlag",
    "sf3_level_names": "gLevelNames",
    "generatedIDTick": "D_801225E8",
    "direction": "npcGeneratorDirection",
    "D_80122384": "targetDistanceLimit",
    "D_8011F844": "npcScheduleIndex",
    "D_801348DC": "npcList",
    "func_80083DA8": "NPCTakeShot",
    "npcPCInvisibleFlag": "D_80121EA8",
    "losMaxDistance": "losEndPointZ",
    "mVehicleSndData": "mVehicleEngineSndData",
    "sf3_xa_process_tick_entry": "snd_ProcessXATick",
    "gUserXACallback": "sf3_xa_callback_word",
    "gUserXACallbackFrame": "sf3_xa_callback_argument_word",
    "gUserXACallbackData": "sf3_xa_callback_context_word",
    "sf_xa_word_8011F3A4": "D_801220EC",
    "gLockMasterTick": "D_801221BC",
    "g_sndproc_AMEFunction": "D_80122198",
    "sf_ame_word_8011F394": "sf3_sound_excite_word",
    "gGlobalExcite": "sf3_sound_excite_word",
    # INIT writes the 0x800 halfword read by the two threat comparisons.
    "bossSafeThreshold": "sf_npc_threat_limit_8012260C",
    "gNPCVisibilityRange": "npcVisibilityDistance",
    # InterfaceUpdate's mode 5 passes the same interface to the strip update.
    "iInterfaceModeFiveUpdate": "sf_func_80063224",
    "iCollisionGobjBasicUpdate_PathLegUpdate": "sf_func_80094670",
    "iObjectBeamSetLensFlare": "MultiPlayerLensFlare",
    "D_801223A8": "sf3_player_no_fall_flag",
    "gAddingObjectiveViaQuip": "D_80122314",
    "sf_level_objective_msg_pending_80122314": "D_80122314",
    "sf3_friendly_word": "gFaceListPreparedCount",
    "initWord_80121A80": "sf3_infrared_active",
    "D_8012A574": "gPlayerInfo",
    "D_8012AAD0": "gPlayer2Info",
    "casPendingFlags": "mActFlagList",
    "gNpcRadarEscortID": "mNPCAlertGobjID",
    "gNpcRadarEscortOn": "mNPCAlertActive",
    "gNPCNightVisionStringsOn": "mNPCAlertActive",
    "sf3_hanimation_records": "gHAnimationArray",
    "sf3_terrain_fog_word": "gTerrainFog",
    "sf_level_serial_8012099c": "gLevelSerial",
    "func_800F3B10": "PushMatrix",
    "func_800F3BB4": "PopMatrix",
    "gFogDebugText": "lastMessage",
    "L_80062B00": "iAnimateFade",
    "EGSDisplayStopMonitors": "EGSDisplayStopLevel",
    "sf3_level_restart_first_call_view": "SysStopXA",
    "sf3_level_restart_second_call_view": "ScriptFlush",
    "sf3_level_contact_queue_view": "SysExeTickQueueTimer",
    "sf3_level_objective_delay_call_view": "iLevelAddingObjectiveMsgDelayed",
    "sf_sys_demo_flag_8011F684": "D_801223D4",
    "mFadeGobjID": "gScriptedCamObjID",
    "mFadeCameraFlag": "gScriptedCamActive",
    "mStartCamID": "gScriptedCamPoint",
    "gScriptedCamTime": "mScriptedCamInUse",
    "gScriptedCamPending": "mSndListenAtCamera",
    "sf_camera_fade_flag_8011f650": "mSndListenAtCamera",
    "gPlayerFlags": "gGameOptionFlags",
    "sub_8004B64C": "SniperShoot",
    # EGSCameraSetReferenceAnim stores a reference at camera + 0x9c.
    # PLAYERObjDispatch and GobjCollideLoop compare against this pointer.
    "specialModel": "cameraView",
    "D_8011F6CC": "D_8012241C",
    "D_8012A64C": "gFlakJacketMarker",
    "D_8012D88C": "gFlakJacketMarker",
    "D_8011F14C": "mCurrentMarker",
    "contactObjectInfo": "InitGlobal_80121BFC",
    "func_800FB5B4": "strlen",
    "D_801222EC": "gameObjectsModelInfo",
    "gMissionFailedFar": "gMissionFailed",
    "MenuCallee_800AA6AC": "TextUpdate",
    "ssCmd08": "ssObjectiveOp",
    "radarBlinkPeriod": "ssScriptSelectedItem",
    "iEGSDisplayFogSortPass": "sf_func_80014054",
    "sf3_clock_callback_entry": "ServiceCallbacks",
    "exeTickTimerList": "gExeTickTimerList",
    "exeTickTimerArray": "gExeTickTimerPool",
    "gameObjectsModelInfo_far": "gameObjectsModelInfo",
    "sf3_level_model_lookup_call_view": "EGSHogGetBlockByName",
    "sf3_level_permanent_hog_word": "sf_level_permanent_hog_word",
    "sf3ObjParaMainWord8012243C": "gParachuteSystemGobjID",
    "gSneakFailObjID_far": "gSneakFailObjID",
    "mDamageDestroyedCallback": "sf_damage_destroyed_callback_word",
    "sf_sys_menu_stall_alt_name_80121BD8": "D_80121BD8",
    "sf_sys_menu_stall_name_80121BE0": "D_80121BE0",
    "gMovieStallToken": "D_80121BE8",
    "gasCloudSoundID": "D_80121EC8",
    "arenaDamageOrigin": "D_801227AC",
    "iDamageTerrainType18": "DamageExplosion",
    "gSpecialNPCTable": "gLevelNpcStrings",
    "targetFilter": "Sf3TargetMarkerRole",
    "targetMultiplayer": "gMultiPlayerFlag",
    "targetTaserSelection": "gTaserGobjID",
    "targetPlayer": "gPlayerInfo",
    "targetOtherPlayer": "gPlayer2Info",
    "targetObjects": "InitGlobal_80121C00",
    "targetObjectInfo": "InitGlobal_80121BFC",
    "dropMultiplayer": "gMultiPlayerFlag",
    "dropObjectInfo": "InitGlobal_80121BFC",
    "dropPlayer": "gPlayerInfo",
    "dropOtherPlayer": "gPlayer2Info",
    "dropDefaultCamera": "gPlayerCameraF8",
    "dropCallback": "mWeaponPickupDefaultData",
    "sf3_enemy_npc_iteration_cursor": "npcReturnEnemyNPCIDIndex",
    "sf3_pause_camera": "gCameraArray",
    "sf3_first_camera_flags": "D_80123666",
    "gPointSourceList": "sf3_point_source_head",
    "sf3_movie_status_bytes": "gMovieInfo",
    "primaryPlayer": "gPlayerInfo",
    "sf3_texture_overlay_name": "tcOverlay",
    "sf3_stream_overlay": "tcOverlay",
    "gStreamFilePointer": "sf3_stream_file_pointer",
    "gIsStreamingFlag": "sf3_is_streaming",
    "D_8013A6E0": "gTexturePageMap",
    "sf_interface_animate_table_8010d178": "mAnimate",
    "sf3_stream_texture_cache": "gTextureCache",
    "displayFlags": "D_80123666",
    "displayMonitors": "gCameraArray",
    "monitorCount": "gCameraID",
    "displayCamera": "sf3_point_source_head",
    "displayQueue": "gFlashEffect",
    "sf3_packet_area_reserved": "menuFlag_801219AC",
    "sf3_packet_area_saved_base": "D_80121A1C",
    "sf3_packet_area_saved_current": "D_80121A20",
    "sf3_packet_area_saved_word0": "D_80121A24",
    "sf3_movie_malloc_message": "D_8010B560",
    "gPacketAreaSize": "sf3_packet_area_word0",
    "gPacketAreaSafeSize": "sf3_packet_area_word1",
    "mColorMode": "sf3_graphics_color_mode",
    "gInfraredMode": "sf3_infrared_active",
    "sf3_unprepare_xa_call_view": "snd_UnprepareXA",
    "streamDisc": "gCurrentDisc",
    "gLanguage": "gCurrentDisc",
    "streamSuppressErrors": "gPlayerRadioFlag",
    "sf3_level_objective_delay_byte": "gPlayerRadioFlag",
    "sf_sys_alt_flag_copy_80121B7A": "titleFlagC_80121B7A",
    "sf_xa_word_8011F398": "sf_xa_position_word",
    "sf3_cd_error": "cdError",
    "sf3_stream_cd_result": "cdResult",
    "gStreamReqListRun": "sf3_stream_run_head",
    "gStreamReqListPause": "sf3_stream_pause_head",
    "gCurrentStreamReq": "sf3_current_stream_request",
    "sf_sys_alt_flag_80121B78": "titleFlagA_80121B78",
    "sf3_hog_store_cd_footer": "titleFlagA_80121B78",
    "sf_level_bits_801223FC": "gLevelIsGabe",
    "D_8012D1C0": "mPMI",
    "D_8012E2C4": "gSysInfo",
    "D_801411C0": "lensFlareLimitX",
    "D_801411D0": "lensFlareLimitY",
    "func_80102FD4": "SetGeomScreen",
    "sf_level_index_8012E2C4": "gSysInfo",
    "sf3SniperScopeAltFlag": "gSysInfo",
    "gExeTickFar": "gExeTick",
    "mScriptedCamInUse_far": "mScriptedCamInUse",
    "mExciteShootFlag": "sf3_shooting_excite_byte",
    "mExciteConstant": "sf3_sound_excite_constant_word",
    "generatorModelsReload": "gameObjectsModelInfo",
    "generatorInfosReload": "InitGlobal_80121BFC",
    "sf3_texture_origin": "POSITION",
    "InitArray_8013C078": "gUseMsgs",
    "D_8013C078": "gUseMsgs",
    "D_8012246C": "gTaserGobjID",
    "D_801225E0": "aimID",
    "D_80137C38": "pcPos",
    "D_80137C48": "npcPos",
    "sf3_damage_sixteen_byte": "damagePacketListStart",
    "sf3_damage_zero_byte": "damagePacketListAllocIndex",
    "EGSDisplayHMDInActiveSector": "EGSDisplayGetAnimSector",
    "sf3_graphics_dimensions": "gControllerSendFlag",  # Width and height are at +2 and +4.
    "D_80122258": "gControllerSendFlag",
    "glassLevel": "gSysInfo",
    "glassBreakSoundPos": "D_801224BC",
    "SfTaserTip": "D_80133250",
    "SfTaserTipStart": "D_80133260",
    "sf3_level_get_path_info_role": "LevelGetPathInfo",
    "iBonesModGetSkeletonType": "GobjGetBit30State",
    "LevelGetDeathLandDistance": "LevelGetMenuDefault",
    "ObjectSetBlinkingRadar": "ObjectClearBlinkingRadar",
    "sf3_shooting_excite_clear_entry": "iSndExciteShootCB",
    "iPlayerSniperShotCB": "iPlayerCountdownGrenadeTargetPointAvailableTime_Callback",
    "iEGSDisplayGMDApply": "sf_func_80018728",
    "sf3_reverse_transform_point": "EGSMath_VectorApplyReverseMatrix",
    "sf_func_80031A78": "iGameCameraSetMode",  # Legacy name; SF3 entry is 0x80032540.
    "func_800F3E18": "OuterProduct0",
    "D_80122354": "gExeTick",
    "D_80122374": "gMultiPlayerFlag",
    "D_801224C0": "camera",
    "D_801224C4": "camera2",
    "D_80122514": "particleTaserState",
    "D_80122520": "particleFloorY",
    "D_8012252C": "shellGroup",
    "D_80122534": "particleFireWaveFlag",
    "D_80122538": "externalWindFlag",
    "D_8012253C": "numActiveGroups",
    "D_80122540": "groupUpdateList",
    "D_80122548": "player2UpdateFlag",
    "D_8012255C": "particleGroupPool",
    "D_8012DD30": "gPlayer2Info",
    "D_80136920": "particleWind",
    "D_80136970": "mPointSrcLights",
    "sf_particle_find_floor_override_80122518": "gParticleFloorY",
    "sf_particle_shatter_size_80122588": "D_80122588",
    "sf3_particle_life_color_word0": "particleInitLife",
    "sf3_particle_life_color_word1": "particleInitColor",
    "sf3_particle_life_color_word2": "particleInitColorMask",
    "sf3_particle_life_color_word3": "particleInitColorDelta",
    "sf3_particle_direction_word0": "particleInitVelMask",
    "sf3_particle_direction_word1": "particleInitVelShift",
    "sf3_particle_direction_vector": "particleInitVel",
    "gBulletTextureList": "D_801315D4",
    "npcGrenadeThrowerID_far": "npcGrenadeThrowerID",
    "gameObjectsInfoFar": "InitGlobal_80121BFC",
    "gWeaponPickupAmmo": "D_8012F630",
    "maxMasterAnims": "initObjectCount_801219E0",
    "sf3_prob_timer_word": "gExeTick",
    "gContinueLevel": "gSaveContinueFlag",
    "gLevData2": "sf3_level_timer_target_word",
    "initData_80122404": "gLevelIsCarryover",
    "initData_801223FC": "gLevelIsGabe",
    "sf_player_flags_8012D6B4": "gGameOptionFlags",
    "gScreenOffset": "menuSourcePair_80121ACC",
    "gSaveTimer": "titleWord_80122020",
    "sf3_save_word_2020": "titleWord_80122020",
    "gbfHotboxLength": "initAllocLength_80121F78",
    "mMstrVol": "sf3_master_volume_bytes",
    "D_801388D0": "mLoopSongUpdateList",
    "sf_camera_fade_flag_801223A0": "mSndListenAtCamera",
    "gLevelFlag_80122428": "mSndFarSoundsEnabled",
    "L_80010000": "__reloc",
    "gHotboxQueueCount": "sf3_game_init_word",
    "gSoundTickCount": "sf_sound_tick_word",
    "g_sndproc_XATickProc": "sf3_xa_tick_handler_word",
    "sf3_xa_frame_callback_entry": "iSndXAFrameCB",
    "sf3_auto_reverb_call_view": "snd_AutoReverb",
    "gRadioModeFar": "gSysInfo",
    "sf3_npc_crouch_request_action": "CASRequestAction",
    "ssCmd00": "ssCheatEnable",
    "ssCmd09": "ssNpcSetBrightness",
    "ssCmd0A": "ssSetSelectedItem",
    "ssCmd1D": "ssNearestChainObjectUpdate",
    "ssCmd1E": "ssParameterOp",
    "ssCmd1F": "ssNpcMakeCopAlerted",
    "ssCmd20": "ssLinkedGobjOp",
    "ssCmd48": "ssGobjSetCollisionValue",
    "ssCmd49": "ssGabeReturnToSavedPoint",
    "ssCmd4A": "ssXAAttenuate",
    "ssCmd4E": "ssControllerVibrate",
    "cameraDefaultParameters": "GsIDMATRIX2",
    "ssLevelFlags": "gCheatInfo",
    "ssCond25": "ssLevelFlagIsSet",
    "ssCond26": "ssGabeIsActionMode10",
    "ssCond27": "ssNpcIsActiveAndFlagged",
    "ssCond28": "ssNearestChainObjectWithin",
    "ssCond29": "ssScriptFlag2IsSet",
    "sf3_text_update_entry": "TextUpdate",
    "sf3_system_state": "sf3_stream_state",
    "gSystemState": "sf3_stream_state",
    "sf3_npc_generator_table": "generatorInfo",
    "EGSCameraCreate": "EGSCameraCreateRetail",
    "sf3_script_data_word": "ssData",
    "sf3_script_this_word": "ssThis",
    "D_80138460": "npcList",
    "gameObjectsInfo_far": "InitGlobal_80121BFC",
    "gGobjArray_far": "InitGlobal_80121C00",
    "D_8012D79C": "gPlayerInfo",
    "sf3_joystick_actor_0": "gPlayerInfo",
    "sf3_joystick_actor_1": "gPlayer2Info",
    "gLockoutEventProcessing": "sf3_event_processing_lock_word",
    "gTransferDoneCallback": "sf3_sound_transfer_callback",
    "sndPanCoefficients": "gPanTable",
    "sf3_sdk_memset": "memset",
    "mCollisionDetectorOffset": "D_8010D760",
    "iCollisionZeroVector": "D_8010E1BC",
    "gJoyMap": "mainWordTable_4014",
    "gBankListHead": "sf3_sound_bank_head",
    "sf3_list_count": "sf3_debug_flags",
    "sf_camera_xyz_mask_8010C124": "D_8010C124",
    "mButtonCoords": "D_8010DA60",
    "D_80129520": "sysMsgQueue",
    "sf3_level_index": "gSysInfo",
    "D_8012E2C8": "sf3_game_sys_table_slot",
    "gGobjArray": "InitGlobal_80121C00",
    "gameObjectsInfo": "InitGlobal_80121BFC",
    "gameObjectsInfoAbs": "InitGlobal_80121BFC",
    "gameObjectsInfoNear": "InitGlobal_80121BFC",
    "gameObjectsInfoFlags": "InitGlobal_80121BFC",
    "gGobjArrayFar": "InitGlobal_80121C00",
    "gSystemTick_far": "gSystemTick",
    "gSystemTickAbs": "gSystemTick",
    "gMultiPlayerFlag_far": "gMultiPlayerFlag",
    "gMultiPlayerFlagFar": "gMultiPlayerFlag",
    "gPlayerInfoFar": "gPlayerInfo",
    "sf_gPlayer2Info": "gPlayer2Info",
    "gOtherPlayerInfo": "gPlayer2Info",
    "gPlayer2InfoFar": "gPlayer2Info",
}
# Contiguous four-byte glyph views used by the three text renderer switches.
for index, glyph in enumerate((
        "Colon", "Slash", "Period", "Question", "Exclamation", "SingleQuote", "Quote",
        "Comma", "Dash", "LParen", "RParen", "Semicolon", "Degree", "Underscore", "Percent",
        "MiniColon", "MiniPeriod", "MiniQuestion", "MiniExclamation", "MiniSingleQuote",
        "MiniQuote", "MiniComma", "MiniDash", "MiniUnderscore", "ButtonD", "ButtonU", "ButtonRL")):
    ALIASES[f"m{glyph}Coords"] = f"D_{0x80121F94 + 4*index:X}"
POOLS = {
    0x8010E20C: ("D_8010E20C", 0, 32),
    0x8015EC60: ("D_8015EC60", 0, 16),
    0x8010B634: ("gEGSMathIdentityMatrix", 32, 16),
    0x8010D45C: ("D_8010D45C", 0, 48),
    0x8010D540: ("D_8010D540", 0, 16),
    0x8010D724: ("D_8010D724", 0, 28),
    0x8010D7A0: ("D_8010D7A0", 0, 16),
}
DATA_FIELDS = {
    "CD_read_dma_mode": {"snConstructed": 236},
    "D_8016EB78": {"D_8016EB7C": 4},
    "D_80157434": {"D_8015744C": 24},
    "D_8015CCE4": {"D_8015CCFC": 24},
    "D_8015CF98": {"mMpPlayerEntries": 40, "D_8015CFDC": 68},
    "D_8015D210": {"D_8015D218": 8},
    "D_8014F984": {"D_8014F988": 4}, "D_8014FB44": {"D_8014FB50": 12},
    "D_8014F480": {"D_8014F484": 4}, "D_8014F640": {"D_8014F648": 8},
    "D_8014F46C": {"D_8014F470": 4},
    "gLevelNames": {"D_8010F608": 29 * 4},
    "mProbTable": {"Sf3TargetResultRole": 0x4E},
    "sysTable": {"D_8010F340": 4},
    "gImageColors": {"D_8010F0AC": 4},
    "bone": {"D_80121EBC": 4},
    **cas_link.FIELDS,
    # EdgeGobjInit copies the first 1,341 words. The remaining four
    # vectors are read by iEdgeValidate and iFriendlyGobjHandleEdges.
    "mEdgeDetectionInfo": {"D_80116B70": 0x14F4, "D_80116B80": 0x1504,
                           "D_80116B90": 0x1514, "mEdgeConstrainInfo": 0x1524},
    "peek": {"D_80117D74": 32},
    "cdError": {"D_80117DBC": 0x14},
    "D_80115FC8": {"initBuffer_80115FD8": 0x10},
    "mBarRGB": {"D_8010D16C": 4, "D_8010D170": 8, "D_8010D174": 12},
    "mCurrentMarker": {"sf_str_percent_d_80121e78": 4},
    "gInterface": {
        "D_80117470": 4,
        "sf3_radar_scale": 8, "RadarHorizontalScale": 8,
        "InitGlobal_80117478": 0xC, "D_80117478": 0xC,
        "Sf3InterfaceGlobal0": 0xC, "Sf3InterfaceGlobal1": 0x10,
        "D_80117680": 0x214, "D_80117688": 0x21C,
        "sf_mp_interface_801177dc": 0x370, "sf_mp_boxes_801177e0": 0x374,
        "sf_mp_frame_80117860": 0x3F4, "sf_mp_dividers_801178f0": 0x484, "sf_mp_ticks_80117910": 0x4A4,
    },
    "sdk_static_8011EA6C": {"D_8011EAC4": 88},
    "particleEffectTexture": {"D_80117AD8": 216},
    "gMultiTextures": {"D_801173F0": 32, "gHwayTexture_8011468C": 20, "gHwayTexture_801173E4": 20},
}


@dataclass
class Table:
    start: int
    size: int
    owner: dict | None
    fingerprint: str
    second_owner: dict | None = None
    path_owner: dict | None = None


@dataclass
class Object:
    path: Path
    section: str
    start: int
    size: int
    units: list
    exports: dict
    imports: dict
    table: Table | None = None
    pool: int | None = None
    module_fields: dict | None = None


def menu_switches(obj, row, data, linked, entries, *, regional=None):
    """iAnimateMenu has two 25-slot tables separated by an excluded alignment word."""
    start = 0x8010D370 if regional is None else regional[0]
    tables = (start, start + 104)
    if row["address" if regional is None else "us_address"] != 0x80061D44 or row["size"] != 2332:
        raise ValueError("Wrong menu switch owner")
    gap, = [r for r in json.loads((ROOT / "config/main_data_scope.json").read_text())["excluded"]
            if r.get("alignment") == "iAnimateMenu"]
    if (int(gap["start"], 16), int(gap["end"], 16), gap["sha256"]) != (
            0x8010D370 + 100, 0x8010D370 + 104, hashlib.sha256(bytes(4)).hexdigest()):
        raise ValueError("Invalid menu table alignment")
    raw, = [s["data"] for s in obj["sections"] if s["name"] == ".rodata"]
    if regional is None:
        final, = [s for s in linked["sections"] if s["name"] == ".rdata"]
        payload = final["data"]
        if (final["address"] != start or len(payload) != 208
                or not match_shared.rdata_matches(payload, row["rdata_sha256"])):
            raise ValueError("Invalid menu switch layout")
    else:
        payload = regional[1]
        if len(payload) != 204:
            raise ValueError("Incomplete regional menu switch")
    if (len(raw) != 208
            or any(any(b[100:104] + b[204:]) for b in (raw, payload))
            or [off for off, _ in entries] != [i + j for i in (0, 104) for j in range(0, 100, 4)]):
        raise ValueError("Invalid menu switch layout")
    for offset, info in entries:
        sym = obj["symbols"][info >> 8]
        delta, = struct.unpack_from("<I", raw, offset)
        if (info & 255 != 2 or sym["type"] != 3 or obj["sections"][sym["section"]]["name"] != ".text"
                or delta % 4 or delta >= row["size"]
                or struct.unpack_from("<I", payload, offset)[0] != row["address"] + delta):
            raise ValueError("Invalid menu case relocation")
    owners = []
    for address, symbol in zip(tables, ("jtbl_8010D370", "jtbl_8010D3D8")):
        owner, = [u for u in data if (regional is not None or u.get("section") == "rdata") and u["recovered"]
                  and u["address"] == address and u["size"] == 100]
        if regional is not None and (owner["symbol"] != symbol or hashlib.sha256(
                payload[address-start:address-start+100]).hexdigest() != owner["target_sha256"]):
            raise ValueError("Incorrect regional menu switch owner")
        owners.append(owner)
    return Table(start, 204, owners[0], hashlib.sha256(payload[:204]).hexdigest(), owners[1])


def switch_table(obj, row, data, linked):
    """Only consecutive R_MIPS_32 entries into this object's code, not assembler fill."""
    start = int(row["rdata_address"], 16)
    sections = obj["sections"]
    reloc = next((s for s in sections if s["name"] == ".rel.rodata"), None)
    if not reloc:
        return None
    entries = list(struct.iter_unpack("<II", reloc["data"]))
    if row.get("file") in ("BIN/TITLE.OVL", "BIN/TITLE2.OVL", "BIN/MENU.OVL", "BIN/MENU2.OVL"):
        size = title_card_start.check_switch(row, obj, linked, entries)
        return Table(start, size, None, row["rdata_sha256"])
    if start in (0x8010E170, 0x8010B7D4):
        code, size, literal, count = {
            0x8010E170: (0x800B2B70, 952, b"\\%s\\NPC.HOG;1\0\0\0", 7),
            0x8010B7D4: (0x80029FB8, 2588, b"\\COMMON\\%s.DEM;1" + bytes(8), 14),
        }[start]
        prefix = len(literal)
        end = prefix + count * 4
        raw, = [s["data"] for s in sections if s["name"] == ".rodata"]
        path, = [u for u in data if u.get("address") == start and u["recovered"] and u["size"] == prefix]
        owner, = [u for u in data if u.get("address") == start + prefix and u["recovered"] and u["size"] == count * 4]
        original, = [s for s in linked["sections"] if s["name"] == ".rdata"]
        payload = original["data"]
        if (row["address"] != code or row["size"] != size or len(raw) != (end + 15) // 16 * 16
                or original["address"] != start or not match_shared.rdata_matches(payload, row["rdata_sha256"])
                or raw[:prefix] != literal or payload[:prefix] != literal
                or path["symbol"] != f"D_{start:X}" or hashlib.sha256(literal).hexdigest() != path["target_sha256"]
                or any(raw[end:] + payload[end:]) or [off for off, _ in entries] != list(range(prefix, end, 4))
                or hashlib.sha256(payload[prefix:end]).hexdigest() != owner["target_sha256"]):
            raise ValueError(f"Incorrect string or switch at {start:#x}")
        for offset, info in entries:
            symbol = obj["symbols"][info >> 8]
            delta, = struct.unpack_from("<I", raw, offset)
            if (info & 255 != 2 or symbol["type"] != 3 or sections[symbol["section"]]["name"] != ".text"
                    or delta % 4 or delta >= row["size"]
                    or struct.unpack_from("<I", payload, offset)[0] != row["address"] + delta):
                raise ValueError(f"Incorrect switch case at {start + offset:#x}")
        return Table(start + prefix, count * 4, owner, owner["target_sha256"])
    if start == 0x8010D370:
        return menu_switches(obj, row, data, linked, entries)
    for i, (offset, info) in enumerate(entries):
        sym = obj["symbols"][info >> 8]
        if (offset != 4 * i or info & 255 != 2 or sym["type"] != 3
                or sections[sym["section"]]["name"] != ".text"):
            return None
    size = 4 * len(entries)
    section = next(s for s in sections if s["name"] == ".rodata")
    if not size or not size <= section["size"] <= size + 12 or any(section["data"][size:]):
        return None
    owner = next((u for u in data if u.get("section") == "rdata" and u["recovered"]
                  and u["address"] <= start and start + size <= u["address"] + u["size"]), None)
    if not owner:
        return None
    original, = [s for s in linked["sections"] if s["name"] == ".rdata"]
    if (original["address"] != start or not match_shared.rdata_matches(original["data"], row["rdata_sha256"])
            or any(original["data"][size:])):
        raise ValueError(f"Unexpected isolated switch: {row['name']}")
    return Table(start, size, owner, hashlib.sha256(original["data"][:size]).hexdigest())


def complete_tables(tables, sections, *, regional=False):
    """Three separate switches can own one report unit; never round up partial coverage."""
    fragments = defaultdict(list)
    for table in tables:
        payload = sections[table.start]["data"]
        if len(payload) != table.size or hashlib.sha256(payload).hexdigest() != table.fingerprint:
            raise ValueError(f"Incorrect switch table at {table.start:#x}")
        if table.second_owner is not None:
            if regional:
                if (table.owner.get("symbol"), table.second_owner.get("symbol")) != (
                        "jtbl_8010D370", "jtbl_8010D3D8"):
                    raise ValueError("Incorrect regional menu switch owners")
            elif table.start != 0x8010D370:
                raise ValueError("Incorrect US menu switch address")
            if table.size != 204 or payload[100:104] != bytes(4):
                raise ValueError("Incorrect paired menu tables")
            for offset, owner in ((0, table.owner), (104, table.second_owner)):
                if (owner["address"] != table.start + offset or owner["size"] != 100
                        or hashlib.sha256(payload[offset:offset + 100]).hexdigest() != owner["target_sha256"]):
                    raise ValueError("Incorrect menu switch owner")
                yield owner["name"]
            continue
        # Card switches share storage with a larger, incomplete overlay unit.
        if table.owner is not None:
            fragments[table.owner["name"]].append(table)
    for name, parts in fragments.items():
        owner = parts[0].owner
        cursor = owner["address"]
        digest = hashlib.sha256()
        for table in sorted(parts, key=lambda t: t.start):
            if cursor != table.start:
                break
            digest.update(sections[cursor]["data"])
            cursor += table.size
        else:
            if cursor == owner["address"] + owner["size"]:
                if digest.hexdigest() != owner["target_sha256"]:
                    raise ValueError(f"Incorrect combined switch unit: {name}")
                yield name


def referenced_symbols(obj):
    """An inline header can declare an undefined symbol without emitting a reference."""
    used = set()
    for section in obj["sections"]:
        if section["type"] in (4, 9):  # SHT_RELA, SHT_REL
            fmt = "<IIi" if section["type"] == 4 else "<II"
            used.update(entry[1] >> 8 for entry in struct.iter_unpack(fmt, section["data"]))
    return used


def export_data_fields(units, exports, *, shift=0):
    for unit in units:
        if unit.get("object") in ("MenuData_08D60", "Menu2Data_08888"):
            parents = (("D_8014F984", 24), ("D_8014FB44", 28)) if unit["object"] == "MenuData_08D60" else (
                ("D_8014F46C", 7), ("D_8014F480", 24), ("D_8014F640", 20))
            for name, size in parents:
                base = int(name[2:], 16) + shift
                if exports.get(name) != base or min(v for v in exports.values() if v > base) != base + size:
                    raise ValueError(f"Invalid menu data extent: {name}")
                for field, offset in DATA_FIELDS[name].items():
                    exports[field] = base + offset
            continue
        if unit.get("object") == "Title2Data_0BD68":
            for name, end in (("D_8015CCE4", 0x8015CD64), ("D_8015CF98", 0x8015CFE0),
                              ("D_8015D210", 0x8015D224)):
                base = int(name[2:], 16) + shift
                end += shift
                if (exports.get(name) != base or min((v for v in exports.values() if v > base),
                                                     default=unit["address"] + unit["size"]) != end):
                    raise ValueError(f"Invalid TITLE2 data extent: {name}")
                for field, offset in DATA_FIELDS[name].items():
                    if field in exports or not 0 <= offset <= end - base - 4:
                        raise ValueError(f"Invalid TITLE2 field: {field}")
                    exports[field] = base + offset
            continue
        if unit.get("object") == "TitleData_06498":
            if (exports.get("D_80157434") != 0x80157434 + shift or exports.get("D_801574B4") != 0x801574B4 + shift
                    or exports.get("D_80157574") != 0x80157574 + shift or "D_8015744C" in exports):
                raise ValueError("Invalid TITLE mode descriptors")
            exports["D_8015744C"] = exports["D_80157434"] + DATA_FIELDS["D_80157434"]["D_8015744C"]
            continue
        if unit.get("object") == "InitData_100F0":
            # The callback increments the counter, then indexes 39 frame limits.
            if (exports.get("D_8016EB78") != 0x8016EB78 + shift or exports.get("D_8016EC18") != 0x8016EC18 + shift
                    or "D_8016EB7C" in exports):
                raise ValueError("Invalid INIT loading frame table")
            exports["D_8016EB7C"] = exports["D_8016EB78"] + DATA_FIELDS["D_8016EB78"]["D_8016EB7C"]
            continue
        if unit["kind"] != "data" or unit.get("symbol") not in DATA_FIELDS:
            continue
        owner = unit["symbol"]
        for field, delta in DATA_FIELDS[owner].items():
            if (exports.get(owner) != unit["address"] or field in exports
                    or not 0 <= delta <= unit["size"] - 4):
                raise ValueError(f"Invalid linked data field: {field}")
            exports[field] = unit["address"] + delta


def candidate(path, units, data=(), *, constraints=None, regional_rodata=None):
    """The isolated link supplies constraints, never bytes or definitions."""
    obj = read_elf(path)
    sections = [s for s in obj["sections"] if s["flags"] & 2 and s["size"]
                and s["name"] not in (".reginfo", ".MIPS.abiflags")]
    table = pool = None
    if constraints is None:
        linked = read_elf(path.with_suffix(".elf"))
        constraints = {s["name"]: s["value"] for s in linked["symbols"] if s["binding"]}
    elif len(sections) != 1:
        if not regional_rodata or [s["name"] for s in sections] != [".text", ".rodata"]:
            return None
        table, pool = regional_rodata(obj)
        if not table and not pool:
            return None
        sections = sections[:1]
    if (len(sections) == 2 and [s["name"] for s in sections] == [".text", ".rodata"]
            and "rdata_address" in units[0]):
        if units[0].get("function") == "iModifyMpMain" and [
                (u["function"], u["size"]) for u in units] != [("iModifyMpMain", 276), ("iModifyMpOptions", 412)]:
            raise ValueError("Incorrect TITLE2 multiplayer switch ownership")
        address = int(units[0]["rdata_address"], 16)
        if address in POOLS:
            if (len(sections[1]["data"]) != POOLS[address][2]
                    or any(s["name"] == ".rel.rodata" for s in obj["sections"])
                    or hashlib.sha256(sections[1]["data"]).hexdigest() != units[0]["rdata_sha256"]):
                raise ValueError(f"Unexpected local constant: {path}")
            pool = address
        else:
            table = switch_table(obj, units[0], data, linked)
            if not table:
                return None
        sections = sections[:1]
    if len(sections) != 1 or obj["type"] != 1:
        return None
    section, = sections
    index = obj["sections"].index(section)
    ordered = sorted(units, key=lambda u: u["address"])
    start = cursor = ordered[0]["address"]
    for unit in ordered:
        if (unit["address"] != cursor or section["type"] != 1
                or bool(section["flags"] & 4) != (unit["kind"] == "code")):
            return None
        cursor += unit["size"]
    size = cursor - start
    if not size <= section["size"] < size + 16 or any(section["data"][size:]):
        return None
    for rel in obj["sections"]:
        if rel["name"] == ".rel" + section["name"]:
            if any(offset >= size for offset, _ in struct.iter_unpack("<II", rel["data"])):
                raise ValueError(f"Relocation in discarded tail: {path}")
    exports, imports = {}, {}
    referenced = referenced_symbols(obj)
    for number, symbol in enumerate(obj["symbols"]):
        if not symbol["binding"]:
            continue
        if not symbol["section"] and number not in referenced:
            continue
        name = symbol["name"]
        if symbol["section"] == index and symbol["value"] < size:
            exports[name] = start + symbol["value"]
        elif not symbol["section"] and name in constraints:
            imports[name] = constraints[name]
        else:
            return None
    if pool and regional_rodata:
        imports[pool[1]] = pool[0] - pool[2]
        if pool[1] == "D_8010D724":
            imports["D_8010D734"] = pool[0] + 16
        elif pool[1] == "D_8010E20C":
            imports["D_8010E21C"] = pool[0] + 16
        pool = pool[0]
    elif pool:
        owner, delta, _ = POOLS[pool]
        imports[owner] = pool - delta
        if pool == 0x8010D724:
            imports["D_8010D734"] = pool + 16
    if table and table.path_owner:
        imports[table.path_owner["symbol"]] = table.path_owner["address"]
    elif table and table.start in (0x8010E180, 0x8010B7EC):
        imports[f"D_{address:X}"] = address
    export_data_fields(ordered, exports)
    return Object(path, section["name"], start, size, ordered, exports, imports, table, pool)


def sdk_payload(row, routine):
    raw, patches, _, definitions = routine
    size = row["size"]
    tail = row.get("unowned_alignment_pad", {}).get("bytes", 0)
    if (patches or row["symbol"] not in {name for name, _, _ in definitions.values()}
            or len(raw) != size + tail or any(raw[size:])
            or hashlib.sha256(raw[:size]).hexdigest() != row["target_sha256"]):
        raise ValueError(f"Not a relocation-free SDK export: {row['name']}")
    return raw[:size]


MATRIX_FIELDS = {
    0: ("D_8011A57C", 0),
    12: ("D_8011A588", 0),
    16: ("D_8011A58C", 0),
    656: ("D_8011A80C", 0),
    705: ("D_8011A80C", 49),
}
SPRINTF_FIELDS = {
    (61443, 0): "D_8011A56C",
    (61441, 0): "D_8010E438",
    (61441, 20): "D_8010E44C",
    (61441, 40): "jtbl_8010E460",
}
SDK_LABELS = {
    "PadInfoAct": (128, 140, 152, 164, 176),
    "SetIntrMask": (24, 704, 1032, 1192),
    "BIOS_text_0000": (612, 868, 944, 1072, 1200),
    "Gssub_make_matrix": (124, 148, 172, 192),
    "sprintf": (708, 720, 732, 776, 864, 1152, 1408, 1428, 1440, 1704, 1736, 1876, 1928),
    "SpuSetCommonAttr": (*range(88, 152, 8), *range(280, 344, 8)),
    "SpuSetVoiceAttr": (*range(316, 372, 8), *range(540, 596, 8)),
}

VSYNC_FIELDS = {
    8: ("GsADIVH", 18), 12: ("GsADIVH", 22),
    16: ("D_8011AA5C", 0), 20: ("D_8011AA60", 0),
}

PAD_BSS = {"PADPORTD": "PadPortStorage", "PADMAIN": "PadMainStorage", "PADCMD": "PadCmdStorage"}
PAD_TARGETS = {
    "_padInitSioMode": (1120, 1060), "_padClrIntSio0": (3340, 144), "_padWaitRXready": (3484, 52),
    "_padGetActSize": (784, 56), "_padLoadActInfo": (840, 1396), "_padCmdParaMode": (2900, 172),
    "_dirFailAuto": (936, 280),
}
PADIF_CALLS = {"_padClrIntSio0", "_padSioRW", "_padSioRW2", "_padWaitRXready", "setRC2wait"}
PADIF_DATA = {"gPanTable", "_padChanStart", "_padFixResult", "_padFuncClrCmdNo", "_padFuncCurrLimit",
              "_padFuncGetGunPos", "_padFuncGetTxd", "_padFuncNextPort", "_padFuncRecvAuto",
              "_padFuncSendAuto", "_padFuncSetGunPort", "_padGunExec", "_padInfoDir",
              "_padModeMtap", "_padSioChan"}

BIOS_COMMON = {"CD_mode", "CD_comstr", "CD_intstr", "D_80146210", "D_8010ED0C", "D_8010ED1C"}
BIOS_CALLBACKS = {"CD_cbsync", "CD_cbready"}
BIOS_CALLS = {"VSync", "printf", "puts", "CheckCallback", "BIOS_text_0000", "CD_flush"}
ISO_STRINGS = (0, 28, 52, 80, 112, 124, 140, 184, 192, 240, 276, 308, 328, 364, 396, 424, 428, 432, 460)
STREAM_RING = {"StRingAddr", "StRingSize", "StRingBase", "StRgb24", "StEmu_Addr", "StEmu_Idx",
               "StRingIdx1", "StRingIdx2", "StRingIdx3", "StSTART_FLAG", "StStartFrame", "StEndFrame",
               "StFinalSector", "Stframe_no", "Stsector_offset", "StCdIntrFlag", "StCHANNEL", "CChannel"}
STREAM_DATA = {off: f"D_{0x8011FCC0 + off:X}" for off in (0, 8, 12, 16, 20, 24, 28, 32, 48)}
STREAM_SCRATCH = {"C_011": "StreamInterruptScratch", "C_004": "StreamReadyScratch"}
SPU_ALLOC = {"_spu_AllocBlockNum": "D_80121928", "_spu_AllocLastNum": "D_8012192C", "_spu_memList": "D_80121930"}
SDK_REFERENCES = {
    "firstfile": ("LIBAPI.LIB", {"FirstFileScratch"}),
    "SpuWritePartly": ("LIBSPU.LIB", {"_spu_inTransfer", "_spu_mem_mode_plus", "_spu_transferCallback", "_spu_tsa"}),
    "SpuClearReverbWorkArea": ("LIBSPU.LIB", {"_spu_EVdma", "_spu_mem_mode_plus", "_spu_rev_startaddr",
                                             "_spu_transMode", "_spu_transferCallback", "_spu_zerobuf"}),
    "SpuSetReverb": ("LIBSPU.LIB", {"_spu_RXX", "_spu_rev_flag", "_spu_rev_offsetaddr", "_spu_rev_reserve_wa"}),
    "SpuSetReverbModeType": ("LIBSPU.LIB", {"_spu_RXX", "_spu_rev_attr", "_spu_rev_offsetaddr",
                                          "_spu_rev_param", "_spu_rev_startaddr"}),
    "_SpuIsInAllocateArea_": ("LIBSPU.LIB", {"D_80121930", "_spu_mem_mode_plus"}),
    "_spu_init": ("LIBSPU.LIB", {"_spu_RQ", "_spu_RXX", "_spu_tsa", "_spu_transMode", "_spu_addrMode",
                                 "_spu_mem_mode", "_spu_mem_mode_plus", "_spu_mem_mode_unit", "_spu_mem_mode_unitM",
                                 "_spu_inTransfer", "_spu_transferCallback", "_spu_IRQCallback",
                                 "D_8010EEB0", "D_8010EEC0", "D_8010EED0", "D_8010EEE4"}),
    "_spu_FiDMA": ("LIBSPU.LIB", {"_spu_RXX", "_spu_transferCallback", "_spu_IRQCallback"}),
    "_spu_t": ("LIBSPU.LIB", {"_spu_RXX", "_spu_tsa", "_spu_mem_mode_plus", "_spu_IRQCallback"}),
    "_spu_Fw": ("LIBSPU.LIB", {"_spu_tsa", "_spu_transMode", "_spu_mem_mode_plus"}),
    "_SpuInit": ("LIBSPU.LIB", {*SPU_ALLOC.values(),
                                "_spu_rev_startaddr", "_spu_transMode", "_spu_keystat", "_spu_trans_mode",
                                "_spu_rev_flag", "_spu_rev_reserve_wa", "_spu_rev_offsetaddr", "_spu_rev_attr",
                                "_spu_RQvoice", "_spu_RQmask", "_spu_voice_centerNote", "_spu_env"}),
    "SpuStart": ("LIBSPU.LIB", {"_spu_FiDMA", "_spu_EVdma", "_spu_isCalled"}),
    "CdRead2": ("LIBCD.LIB", {"StMode", "data_ready_callback"}),
    "StCdInterrupt": ("LIBCD.LIB", (STREAM_RING - {"StRingIdx3"}) | set(STREAM_DATA.values()) |
                      {"StFunc2", "StMode", "D_8010EB50", "debug_cause", "StreamInterruptScratch"}),
    "StClearRing": ("LIBCD.LIB", {"StCdIntrFlag", "StFinalSector", "StRingIdx1", "StRingIdx2",
                                  "StRingIdx3", "StRingSize", "Stframe_no", "Stsector_offset"}),
    "StUnSetRing": ("LIBCD.LIB", {"DS_active", "debug_cause"}),
    "StSetStream": ("LIBCD.LIB", {"CChannel", "StCHANNEL", "StEmu_Addr", "StFunc1", "StFunc2",
                                  "StRgb24", "Stframe_no", "Stsector_offset"}),
    "StSetMask": ("LIBCD.LIB", {"StEndFrame", "StSTART_FLAG", "StStartFrame"}),
    "StSetRing": ("LIBCD.LIB", {"StRingAddr", "StRingSize"}),
    "StGetNext": ("LIBCD.LIB", {"StEndFrame", "StRingAddr", "StRingIdx3", "StRingSize"}),
    "StFreeRing": ("LIBCD.LIB", {"StRingAddr", "StRingIdx3", "StRingSize"}),
    "data_ready_callback": ("LIBCD.LIB", {"StFinalSector", "StFunc1", "StRingAddr", "StRingIdx1",
                                          "StRingIdx2", "StreamReadyScratch"}),
    "init_ring_status": ("LIBCD.LIB", {"StRingAddr"}),
    "PadInfoAct": ("LIBPAD.LIB", {"_padFuncPort2Info", "jtbl_8010E808"}),
    "BreakDraw": ("LIBGPU.LIB", {"D_8011FC90", "D_8011FC98"}),
    "DsReadyCallback": ("Libds.lib", {"GlobalCallback"}),
    "VectorNormalSS": ("LIBGTE.LIB", {"rsin_tbl"}),
    **{n: ("LIBAPI.LIB", {"_ramsize"}) for n in ("SetRCnt", "StartRCnt", "ResetRCnt")},
    "CdInit": ("LIBCD.LIB", {"D_8010E828", "D_8011FB7C", "CD_read_dma_mode", "CD_cbsync", "CD_cbready"}),
    "CD_init": ("LIBCD.LIB", BIOS_CALLBACKS | {"CD_status", "CD_status1", "CD_mode", "CD_intstr",
                                               "D_8010EE00", "D_8010EE0C", "CD_set_test_parmnum"}),
    "CdSearchFile": ("LIBCD.LIB", {"CD_nopen", "CD_debug", "CD_read_dma_mode", "IsoDirectoryStorage"}
                     | {f"D_{0x8010E8A8 + off:X}" for off in ISO_STRINGS}),
    "GsSetLightMode": ("LIBGS.LIB", {"D_8010E738", "GsLIGHT_MODE"}),
    "GsSetDrawBuffClip": ("LIBGS.LIB", {"PSDOFSX", "PSDOFSY", "CLIP2", "GsDRAWENV", "PSDIDX"}),
    "GsSetDrawBuffOffset": ("LIBGS.LIB", {"PSDOFSX", "PSDOFSY", "POSITION", "GsORGOFSX", "GsORGOFSY",
                                          "GsDRAWENV", "PSDGPU", "PSDIDX"}),
    "GsInit3D": ("LIBGS.LIB", {"HWD0", "VWD0", "GsCLIP3near", "GsCLIP3far", "GsLIGHT_MODE", "POSITION"}),
    "GsDefDispBuff": ("LIBGS.LIB", {"PSDOFSX", "PSDOFSY", "PSDBASEX", "PSDBASEY", "PSDGPU"}),
    "GsSwapDispBuff": ("LIBGS.LIB", {"PSDOFSX", "PSDOFSY", "GsDISPENV", "PSDCNT", "PSDIDX"}),
    "GsInitGraph": ("LIBGS.LIB", {"GsDRAWENV", "GsDISPENV", "PSDGPU", "PSDIDX"}),
    "GsInitGraph2": ("LIBGS.LIB", {"GsGraphScratch", "GsDRAWENV", "GsDISPENV", "PSDGPU", "PSDCNT",
                                   "CLIP2", "PSDBASEX", "PSDBASEY", "POSITION", "HWD0", "VWD0",
                                   "GsIDMATRIX", "GsIDMATRIX2", "GsLIGHTWSMATRIX", "_LC"}),
    "_make_packet": ("LIBGS.LIB", {"D_8010EB70"}),
    "GsSortBoxFill": ("LIBGS.LIB", {"GsORGOFSX", "GsORGOFSY", "GsOUT_PACKET_P"}),
    "GsSortSprite": ("LIBGS.LIB", {"GsORGOFSX", "GsORGOFSY", "GsOUT_PACKET_P", "GsIDMATRIX"}),
    "SetVideoMode": ("LIBETC.LIB", {"CD_read_dma_mode"}),
    "GetVideoMode": ("LIBETC.LIB", {"CD_read_dma_mode"}),
    **{name: ("LIBETC.LIB", {"D_8011FB4C"}) for name in (
        "ResetCallback", "InterruptCallback", "DMACallback", "VSyncCallback", "VSyncCallbacks")},
    "SetIntrMask": ("LIBETC.LIB", {"sdk_static_8011EA6C", "D_8011FB4C", "D_8011FB50",
                                   "D_8011FB54", "D_8011FB58", "D_8011FB5C", "D_8010E7CC", "D_8010E7E8"}),
    "startIntrVSync": ("LIBETC.LIB", {"gRevRamUse", "Vcount"}),
    "startIntrDMA": ("LIBETC.LIB", {"Vcount", "D_8010EBA0", "D_8010EBBC"}),
    "CheckCallback": ("LIBETC.LIB", {"sdk_static_8011EA6C"}),
    "BIOS_text_0000": ("LIBCD.LIB", {"CD_debug", "CD_status", "CD_status1", "CD_nopen",
                                      "CD_mode", "CD_comstr", "CD_intstr", "D_80146210",
                                      "D_8010ED38", "D_8010ED44", "D_8010ED60", "D_8010ED74",
                                      "jtbl_8010ED80"}),
    "CD_sync": ("LIBCD.LIB", BIOS_COMMON | BIOS_CALLBACKS | {"D_8010ED94"}),
    "CD_ready": ("LIBCD.LIB", BIOS_COMMON | BIOS_CALLBACKS | {"D_8010ED9C"}),
    "CD_cw": ("LIBCD.LIB", BIOS_COMMON | BIOS_CALLBACKS |
              {"CD_debug", "CD_pos", "D_8010EDA8", "D_8010EDB0", "D_8010EDC0"}),
    "CD_datasync": ("LIBCD.LIB", BIOS_COMMON | {"D_8010EE18"}),
    "CD_set_test_parmnum": ("LIBCD.LIB", BIOS_CALLBACKS | {"CD_intstr", "D_80146210"}),
    **{name: ("LIBCD.LIB", {"CD_cbsync", "CD_status", "CD_read_dma_mode"})
       for name in ("CdControl", "CdControlF", "CdControlB")},
    "GsSetFlatLight": ("LIBGS.LIB", {"GsLIGHTWSMATRIX", "_LC"}),
    "ReadInitPadFlag": ("LIBAPI.LIB", {"padIntFunc"}),
    "setRC2wait": ("LIBPAD.LIB", {"_startTime", "_waitTime"}),
    "chkRC2wait": ("LIBPAD.LIB", {"_startTime", "_waitTime"}),
    "_padStartCom": ("LIBPAD.LIB", {"PadMainStorage", "_padFuncClrInfo", "_padInfoDir",
                                     "_padIntExec", "_padFixResult"}),
    "_padWaitRXready": ("LIBPAD.LIB", {"_padFixResult"}),
    "_padClrIntSio0": ("LIBPAD.LIB", {"_padFixResult"}),
    "_padSioRW": ("LIBPAD.LIB", {"_padFixResult", "_startTime", "_waitTime"}),
    "_padSioRW2": ("LIBPAD.LIB", {"_padFixResult", "_padSioState", "_startTime", "_waitTime"}),
    "_padInitSioMode": ("LIBPAD.LIB", {"padIntFunc", "_padFuncNextPort", "_padFuncRecvAuto",
                                        "_padFuncClrCmdNo", "_padSioChan", "_padSioState", "_padFixResult"}),
    "_padSetVsyncParam": ("LIBPAD.LIB", {"PadMainStorage", "_padFuncNextPort", "_padFuncIntGun",
                                          "_padInfoDir", "_padIntExec", "_padSioChan", "_padSioState",
                                          "_padTotalCurr", "_padChanStart", "_padChanStop", "_padFixResult"}),
    "_padRecvAtLoadInfo": ("LIBPAD.LIB", {"_padFuncClrInfo"}),
    "_padLoadActInfo": ("LIBPAD.LIB", {"PadCmdStorage", "_padFuncChkEng"}),
    "_padInitDirSeq": ("LIBPAD.LIB", {"_padFuncChkEng", "_padFuncClrInfo", "_padFuncRecvAuto",
                                       "_padFuncSendAuto", "_dirFailAuto"}),
    "PadInitDirect": ("LIBPAD.LIB", {"PadPortStorage", "D_8011FB6C", "_padChanStop", "_padFixResult",
                                      "_padFuncClrCmdNo", "_padFuncClrInfo", "_padFuncCurrLimit",
                                      "_padFuncGetTxd", "_padFuncNextPort", "_padFuncPort2Info",
                                      "_padFuncPtr2Port", "_padInfoDir", "_padIntExec", "_padModeMtap",
                                      "_padSioChan", "_padSioState", "_padTotalCurr"}),
    "VSync": ("LIBETC.LIB", {"Vcount", "D_8010E788", *(name for name, _ in VSYNC_FIELDS.values())}),
    **{name: ("LIBGTE.LIB", {field for field, _ in MATRIX_FIELDS.values()})
       for name in ("PushMatrix", "PopMatrix")},
    "_patch_gte": ("LIBGTE.LIB", {"D_80146920"}),
    "InitGeom": ("LIBGTE.LIB", {"gPanTable"}),
    "gte_init": ("LIBGS.LIB", {"GsORGOFSX", "GsORGOFSY"}),
    "Gssub_make_matrix": ("LIBGS.LIB", {"GsIDMATRIX", "jtbl_8010E3A8"}),
    "sprintf": ("LIBC.LIB", set(SPRINTF_FIELDS.values())),
    "GsInitCoordinate2": ("LIBGS.LIB", {"GsIDMATRIX"}),
    "GsSetView2": ("LIBGS.LIB", {"GsWSMATRIX", "GsWSMATRIX_ORG"}),
    "GsGetLw": ("LIBGS.LIB", {"DSTACK", "PSDCNT"}),
    "GsSetWorkBase": ("LIBGS.LIB", {"GsOUT_PACKET_P"}),
    "GsSortFastSprite": ("LIBGS.LIB", {"GsOUT_PACKET_P", "GsORGOFSX", "GsORGOFSY"}),
    "SquareRoot0": ("LIBGTE.LIB", {"SQRT"}),
    "SquareRoot12": ("LIBGTE.LIB", {"SQRT"}),
    "rcos": ("LIBGTE.LIB", {"rsin_tbl"}),
    "sin_1": ("LIBGTE.LIB", {"rsin_tbl"}),
    "RotMatrix": ("LIBGTE.LIB", {"rcossin_tbl"}),
    "RotMatrixYXZ": ("LIBGTE.LIB", {"rcossin_tbl"}),
    "ratan2": ("LIBGTE.LIB", {"ratan_tbl"}),
    "PadSetAct": ("LIBPAD.LIB", {"_padFuncPort2Info"}),
    "PadSetActAlign": ("LIBPAD.LIB", {"_padFuncPort2Info"}),
    "PadGetState": ("LIBPAD.LIB", {"_padFuncPort2Info"}),
    "PadInfoMode": ("LIBPAD.LIB", {"_padFuncPort2Info"}),
    "_padSetActAlign": ("LIBPAD.LIB", {"_padFuncChkEng"}),
    "_dirFailAuto": ("LIBPAD.LIB", {"_padFuncClrInfo"}),
    "CdStatus": ("LIBCD.LIB", {"CD_status"}),
    "CdMode": ("LIBCD.LIB", {"CD_mode"}),
    "CdLastPos": ("LIBCD.LIB", {"CD_pos"}),
    "CdSyncCallback": ("LIBCD.LIB", {"CD_cbsync"}),
    "CdReadyCallback": ("LIBCD.LIB", {"CD_cbready"}),
    "CD_flush": ("LIBCD.LIB", {"CD_intstr"}),
    "CD_vol": ("LIBCD.LIB", {"CD_intstr"}),
    "CD_initvol": ("LIBCD.LIB", {"CD_intstr"}),
    "CD_getsector": ("LIBCD.LIB", {"CD_intstr"}),
    "CD_getsector2": ("LIBCD.LIB", {"CD_intstr"}),
    "SpuSetTransferCallback": ("LIBSPU.LIB", {"_spu_transferCallback"}),
    "_spu_note2pitch": ("LIBSPU.LIB", {"_spu_isCalled"}),
    "SpuSetVoiceNote": ("LIBSPU.LIB", {"_spu_RXX", "_spu_voice_centerNote"}),
    "SpuSetCommonAttr": ("LIBSPU.LIB", {"_spu_RXX", "jtbl_8010EE30"}),
    "SpuSetVoiceAttr": ("LIBSPU.LIB", {"_spu_RXX", "_spu_voice_centerNote",
                                      "jtbl_8010EE30", "jtbl_8010EE90"}),
    "SpuSetTransferStartAddr": ("LIBSPU.LIB", {"_spu_tsa", "_spu_mem_mode_plus"}),
    "_spu_FsetPCR": ("LIBSPU.LIB", {"_spu_RXX"}),
    "_spu_FsetRXX": ("LIBSPU.LIB", {"_spu_RXX", "_spu_mem_mode_plus"}),
    "_spu_FsetRXXa": ("LIBSPU.LIB", {"_spu_RXX", "_spu_mem_mode", "_spu_mem_mode_plus",
                                     "_spu_mem_mode_unit", "_spu_mem_mode_unitM"}),
    "SpuSetReverbModeDepth": ("LIBSPU.LIB", {"_spu_RXX", "_spu_rev_attr"}),
    "SpuSetKey": ("LIBSPU.LIB", {"_spu_RXX", "_spu_env", "_spu_RQ", "_spu_RQmask",
                                  "_spu_RQvoice", "_spu_keystat"}),
    "_SpuSetAnyVoice": ("LIBSPU.LIB", {"_spu_RXX", "_spu_env", "_spu_RQ", "_spu_RQmask"}),
    **{name: ("LIBSPU.LIB", {"_spu_RXX"}) for name in (
        "SpuSetCommonCDMix", "SpuSetCommonCDReverb", "SpuSetCommonCDVolume",
        "SpuSetVoiceVolume", "SpuSetCommonMasterVolume", "SpuGetVoiceEnvelope",
        "_spu_setReverbAttr")},
}


SDK_CALLS = {
    "firstfile": {"strcmp", "firstfile2"},
    "SpuInit": {"_SpuInit"},
    "SpuWritePartly": {"_spu_Fw", "_spu_FsetRXXa"},
    "SpuClearReverbWorkArea": {"WaitEvent", "_spu_t", "_SpuIsInAllocateArea_"},
    "SpuSetReverb": {"_SpuIsInAllocateArea_"},
    "SpuSetReverbModeType": {"_spu_setReverbAttr", "SpuClearReverbWorkArea", "_spu_FsetRXX", "_SpuIsInAllocateArea_"},
    "_spu_init": {"printf", "_spu_Fw1ts"},
    "_spu_FiDMA": {"DeliverEvent", "_spu_Fw1ts"},
    "_spu_t": {"_spu_FsetPCR"},
    "_spu_Fw": {"_spu_t", "_spu_init"},
    "_SpuInit": {"ResetCallback", "_spu_init", "_spu_FsetRXX", "SpuStart"},
    "SpuStart": {"EnterCriticalSection", "OpenEvent", "_SpuDataCallback", "EnableEvent", "ExitCriticalSection"},
    "_SpuDataCallback": {"DMACallback"},
    "CdRead2": {"CdControl", "CdDataCallback", "StCdInterrupt", "CdReadyCallback"},
    "StCdInterrupt": {"init_ring_status", "printf", "data_ready_callback", "CdReady"},
    "StClearRing": {"init_ring_status"},
    "StUnSetRing": {"CdDataCallback", "CdReadyCallback", "DsDataCallback", "ExitCriticalSection",
                    "DsReadyCallback", "EnterCriticalSection"},
    "StSetStream": {"StSetMask"},
    "StSetRing": {"StClearRing"},
    "DsDataCallback": {"DMACallback"},
    "VectorNormal": {"VectorNormalSS"},
    "MatrixNormal_0": {"OuterProduct12", "VectorNormal"},
    "CdInit": {"CD_init", "CD_initvol", "printf", "DeliverEvent"},
    "CD_init": {"printf", "ResetCallback", "puts", "InterruptCallback", "CD_cw", "CD_sync"},
    "CdSearchFile": {"printf", "strncmp", "memcpy", "strcmp", "CdIntToPos", "CdControl", "CdRead", "CdReadSync"},
    "GsSetLightMode": {"printf"},
    "GsSetDrawBuffClip": {"PutDrawEnv"},
    "GsSetDrawBuffOffset": {"PutDrawEnv", "SetGeomOffset"},
    "GsInit3D": {"GsSetDrawBuffOffset"},
    "GsDefDispBuff": {"GsSetDrawBuffClip", "GsSetDrawBuffOffset"},
    "GsSwapDispBuff": {"GsSetDrawBuffClip", "GsSetDrawBuffOffset", "SetDispMask", "PutDispEnv"},
    "GsInitGraph": {"GsInitGraph2", "gte_init", "GsSetDrawBuffClip", "GsSetDrawBuffOffset",
                    "ResetGraph", "PutDrawEnv", "PutDispEnv", "GetVideoMode"},
    "GsClearOt": {"ClearOTagR"},
    "GsDrawOt": {"DrawOTag"},
    "_make_packet": {"printf"},
    "GsSortBoxFill": {"_make_packet"},
    "GsSortSprite": {"_make_packet", "TransMatrix", "SetTransMatrix", "ReadGeomScreen",
                     "RotTransPers4", "RotMatrix", "ScaleMatrix", "SetRotMatrix"},
    "CdDataCallback": {"DMACallback"},
    "SetIntrMask": {"setjmp", "HookEntryInt", "startIntrVSync", "startIntrDMA", "_96_remove",
                    "ExitCriticalSection", "printf", "ReturnFromException", "ChangeClearPAD",
                    "ChangeClearRCnt", "EnterCriticalSection", "ResetEntryInt"},
    "startIntrVSync": {"InterruptCallback"},
    "startIntrDMA": {"InterruptCallback", "printf"},
    "BIOS_text_0000": {"printf", "puts"},
    "CD_sync": BIOS_CALLS,
    "CD_ready": BIOS_CALLS,
    "CD_cw": BIOS_CALLS | {"CD_sync"},
    "CD_datasync": {"printf", "puts", "VSync", "CD_flush"},
    "CD_set_test_parmnum": {"BIOS_text_0000"},
    "CdSync": {"CD_sync"},
    "CdReady": {"CD_ready"},
    "CdDataSync": {"CD_datasync"},
    "CdControl": {"CD_cw"},
    "CdControlF": {"CD_cw"},
    "CdControlB": {"CD_cw", "CD_sync"},
    "GsSetFlatLight": {"SetColorMatrix", "SquareRoot0"},
    "PadStartCom": {"_padStartCom"},
    "_padStartCom": {"ChangeClearRCnt", "EnterCriticalSection", "ExitCriticalSection", "SysDeqIntRP", "SysEnqIntRP"},
    "_padSioRW": {"chkRC2wait"},
    "_padSioRW2": {"chkRC2wait", "setRC2wait"},
    "_padClrIntSio0": {"chkRC2wait"},
    "_padInitSioMode": {"chkRC2wait", "setRC2wait", "_padClrIntSio0", "_padWaitRXready"},
    "_padSetVsyncParam": {"_padInitSioMode"},
    "_padSendAtLoadInfo": {"_padCmdParaMode"},
    "_padRecvAtLoadInfo": {"_padGetActSize", "_padLoadActInfo"},
    "_padLoadActInfo": {"_padCmdParaMode"},
    "_padInitDirSeq": {"_padCmdParaMode", "_padRecvAtLoadInfo", "_padSendAtLoadInfo"},
    "PadInitDirect": {"_dirFailAuto", "_padInitDirSeq", "_padInitSioMode", "_padSetVsyncParam", "bzero"},
    "VSync": {"puts", "ChangeClearPAD", "ChangeClearRCnt"},
    "PushMatrix": {"printf"},
    "PopMatrix": {"printf"},
    "_patch_gte": {"EnterCriticalSection", "FlushCache", "ExitCriticalSection"},
    "InitGeom": {"_patch_gte"},
    "gte_init": {"InitGeom", "SetFarColor", "SetGeomOffset"},
    "CdFlush": {"CD_flush"},
    "CdMix": {"CD_vol"},
    "CdGetSector": {"CD_getsector"},
    "CdGetSector2": {"CD_getsector2"},
    "SpuSetVoiceNote": {"_spu_note2pitch"},
    "SpuSetVoiceAttr": {"_spu_note2pitch", "_spu_FsetRXXa"},
    "sprintf": {"strlen", "memchr", "memmove"},
    "SpuSetReverbVoice": {"_SpuSetAnyVoice"},
    "rsin": {"sin_1"},
    "PadSetAct": {"_padSetAct"},
    "PadSetActAlign": {"_padSetActAlign"},
    "SpuSetTransferStartAddr": {"_spu_FsetRXXa"},
    "GsSetProjection": {"SetGeomScreen"},
    "GsSetView2": {"GsGetLw", "TransposeMatrix", "ApplyMatrixLV", "GsMulCoord2"},
    "GsGetLw": {"GsMulCoord3"},
    "GsMulCoord2": {"ApplyMatrixLV", "MulMatrix2"},
    "GsMulCoord3": {"ApplyMatrixLV", "MulMatrix"},
    "GsSetFogParam": {"SetDQA", "SetDQB", "SetFarColor"},
    "SetDrawMode": set(), "GsGetTimInfo": set(), "memcmp": set(),
    "memmove": set(), "_spu_Fw1ts": set(),
}


def sdk_object(row, routine, *, pal_counter=False):
    """Translate original PsyQ patch expressions to MIPS REL, never from retail operands."""
    raw, patches, _, defs = routine
    name = row["symbol"]
    if name == "GetVideoMode":
        if (row["size"] != 16 or row["unowned_alignment_pad"]["bytes"] != 12
                or raw[16:] != bytes(12) or struct.unpack_from("<I", raw, 8)[0] != 0x03E00008):
            raise ValueError("Invalid GetVideoMode tail")
        raw = raw[:16]
        routine = raw, patches, routine[2], defs
    library, tables = SDK_REFERENCES.get(name, (row.get("library"), set()))
    if (library and row["library"] != library
            or len(raw) != row["size"] or not patches):
        raise ValueError(f"Unexpected SDK extent or missing patches: {name}")
    if name == "BIOS_text_0000":
        text = (61442, 0)
    else:
        text, = [(sec, off) for n, sec, off in defs.values() if n == name]
    calls = SDK_CALLS.get(name, set())
    if pal_counter and row.get("module") == "COUNTER":
        tables = {"CD_read_dma_mode"}
    return translate_patches(name, library, row.get("module"), routine, text, tables, calls,
                             pal_counter=pal_counter)


def translate_patches(name, library, module, routine, text, tables, calls, *, pal_counter=False):
    raw, patches, refs, defs = routine
    expected = tables | calls
    code = bytearray(raw)
    relocations = []
    pending = None
    seen = set()
    for offset, kind, expr in patches:
        if offset % 4 or not 0 <= offset <= len(raw) - 4 or offset in seen:
            raise ValueError(f"Invalid patch offset in {name}")
        seen.add(offset)
        addend = 0
        if expr[0] in (("op", 44), ("op", 46)) and expr[1][0] == "const":
            addend = expr[1][1] * (1 if expr[0][1] == 44 else -1)
            expr = expr[2]
        if module == "CDREAD" and expr == ("secbase", text[0]):
            addend = cdread_offset(addend)
        if library == "LIBGPU.LIB" and module == "SYS" and expr == ("secbase", text[0]):
            addend = gpu_offset(addend)
        target = None
        if (library == "LIBSPU.LIB" and kind == 0x4A and expr == ("secbase", text[0])
                and not text[1] <= addend < text[1] + len(raw)):
            target, origin = {
                ("SPU", 2776): ("_spu_Fw1ts", 2776),
                ("SPU", 2736): ("_spu_FsetPCR", 2608),
                ("SPU", 2696): ("_spu_FsetPCR", 2608),
                ("SPU", 1444): ("_spu_t", 1444),
                ("SPU", 640): ("_spu_init", 0),
                ("S_INI", 232): ("SpuStart", 232),
            }.get((module, addend), (None, None))
            if target not in calls or (target, text[0], origin) not in defs.values():
                raise ValueError(f"Unverified SPU target in {name}")
            addend -= origin
        if (name == "VectorNormal" and kind == 0x4A and expr == ("secbase", 61442) and addend == 256
                and ("VectorNormalSS", 61442, 208) in defs.values()):
            target, addend = "VectorNormalSS", 48
        if (name == "CD_init" and kind in (0x52, 0x54) and expr == ("secbase", 61442) and addend == 5768
                and ("CD_set_test_parmnum", 61442, 5756) in defs.values()):
            target, addend = "CD_set_test_parmnum", 12
        if (name == "GsInitGraph" and kind == 0x4A and expr == ("secbase", 61442) and addend == 504
                and ("GsInitGraph2", 61442, 400) in defs.values()):
            target, addend = "GsInitGraph2", 104
        if (library == "LIBCD.LIB" and module == "BIOS" and kind == 0x4A
                and expr == ("secbase", text[0]) and not text[1] <= addend < text[1] + len(raw)):
            # The 4.5 prefix is eight bytes longer; later 4.4 exports move again.
            target = {0: "BIOS_text_0000", 1372: "CD_sync", 2724: "CD_cw", 3896: "CD_flush"}.get(addend)
            if target not in calls or (addend and (target, text[0], addend) not in defs.values()):
                raise ValueError(f"Unverified BIOS target in {name}")
            addend = 0
        if (library == "LIBPAD.LIB" and expr == ("secbase", text[0])
                and not text[1] <= addend < text[1] + len(raw)):
            # The retail link omits some intervening exports. Rebase at the
            # original target export, not at the caller's relocated address.
            target, = [n for n, sid, off in defs.values() if sid == text[0] and n in PAD_TARGETS
                       and off == PAD_TARGETS[n][0] and off <= addend < off + PAD_TARGETS[n][1]]
            if target not in (calls if kind == 0x4A else tables) or addend % 4:
                raise ValueError(f"Unexpected cross-export reference in {name}")
            addend -= PAD_TARGETS[target][0]
        if kind == 0x4A and target:
            symbol, field = target, addend >> 2
        elif kind == 0x4A and expr == ("secbase", text[0]):
            addend -= text[1]
            symbol = name
            if name == "rsin" and addend == len(raw) and ("sin_1", text[0], len(raw)) in defs.values():
                symbol, addend = "sin_1", 0
            if not 0 <= addend < len(raw) or addend % 4:
                raise ValueError(f"Jump outside {name}")
            field = addend >> 2
        elif kind == 0x4A and expr[0] == "sym" and not addend and refs.get(expr[1]) in calls:
            symbol, field = refs[expr[1]], 0
        elif kind in (0x52, 0x54):
            if target:
                symbol = target
            elif expr == ("secbase", text[0]):
                symbol = name
                addend -= text[1]
                if not 0 <= addend < len(raw) or addend % 4:
                    raise ValueError(f"Local code pointer outside {name}")
            elif module in STREAM_SCRATCH and expr == ("secbase", 61446) and addend in (0, 4):
                symbol = STREAM_SCRATCH[module]
            elif module == "C_011" and expr == ("secbase", 61441) and not addend:
                symbol = "D_8010EB50"
            elif module == "C_011" and expr == ("secbase", 61443):
                symbol, addend = ("debug_cause" if addend == 72 else STREAM_DATA[addend]), 0
            elif module == "C_003" and expr == ("secbase", 61443) and addend in (0, 12):
                symbol, addend = "debug_cause", 24 + addend
            elif name == "PadInfoAct" and expr == ("secbase", 61441) and not addend:
                symbol = "jtbl_8010E808"
            elif name == "BreakDraw" and expr == ("secbase", 61443) and addend in (0, 8):
                symbol, addend = f"D_{0x8011FC90 + addend:X}", 0
            elif module == "COUNTER" and expr == ("secbase", 61443) and addend in (0, 4, 8):
                symbol, addend = ("CD_read_dma_mode", 140 + addend) if pal_counter else ("_ramsize", 4 + addend)
            elif name == "VectorNormalSS" and expr == ("secbase", 61443) and addend == 20:
                symbol, addend = "rsin_tbl", 0x824
            elif name == "CdInit" and expr == ("secbase", 61441) and not addend:
                symbol = "D_8010E828"
            elif name == "CdInit" and expr == ("secbase", 61443) and addend in (0, 4):
                symbol, addend = ("CD_read_dma_mode" if addend else "D_8011FB7C"), 0
            elif name == "GsInitGraph2" and expr == ("secbase", 61446) and not addend:
                symbol = "GsGraphScratch"
            elif name == "GsSetLightMode" and expr == ("secbase", 61441) and not addend:
                symbol = "D_8010E738"
            elif name == "_make_packet" and expr == ("secbase", 61441) and not addend:
                symbol = "D_8010EB70"
            elif module == "VMODE" and expr == ("secbase", 61443) and not addend:
                symbol, addend = "CD_read_dma_mode", 140
            elif library == "LIBGPU.LIB" and module == "SYS":
                symbol, addend = gpu_field(expr, addend, defs)
            elif module in PAD_BSS and expr == ("secbase", 61446):
                symbol = PAD_BSS[module]
                if not 0 <= addend < RUNTIME[symbol][1]:
                    raise ValueError(f"Incorrect {module} storage offset")
            elif module == "PADMAIN" and expr == ("secbase", 61443) and 8 <= addend <= 112:
                base = min(addend, 96)
                symbol, = [n for n, sid, off in defs.values() if sid == 61443 and off == base]
                addend -= base
            elif module == "PADPORTD" and expr == ("secbase", 61443) and not addend:
                symbol = "D_8011FB6C"
            elif module == "PADIF" and expr == ("secbase", 61443) and addend in (0, 4, 8, 12):
                symbol, addend = "gPanTable", 0x2F0 + addend
            elif name == "MovieCardPatchText" and expr == ("secbase", 61446) and not addend:
                symbol = "cardPatchReturn"
            elif name == "ReadInitPadFlag" and expr == ("secbase", 61443) and not addend:
                symbol, addend = "padIntFunc", 32
            elif name == "VSync" and expr == ("secbase", 61443):
                if addend not in VSYNC_FIELDS:
                    raise ValueError("Unexpected VSync data field")
                symbol, addend = VSYNC_FIELDS[addend]
            elif name == "VSync" and expr == ("secbase", 61441) and not addend:
                symbol = "D_8010E788"
            elif name in ("PushMatrix", "PopMatrix") and expr == ("secbase", 61443):
                symbol, addend = MATRIX_FIELDS[addend]
            elif name == "_patch_gte" and expr == ("secbase", 61446) and not addend:
                symbol = "D_80146920"
            elif name == "InitGeom" and expr == ("secbase", 61443) and not addend:
                symbol, addend = "gPanTable", 0x2E0
            elif name == "Gssub_make_matrix" and expr == ("secbase", 61441) and not addend:
                symbol = "jtbl_8010E3A8"
            elif expr[0] == "secbase" and name == "sprintf":
                symbol = SPRINTF_FIELDS[expr[1], addend]
                addend = 0
            elif library == "LIBETC.LIB" and module == "INTR" and expr == ("secbase", 61443):
                if addend in (88, 90, 92, 136, 148):
                    symbol = "sdk_static_8011EA6C"
                elif addend in (4320, 4324, 4328, 4332, 4336):
                    symbol, addend = f"D_{0x8011EA6C + addend:X}", 0
                else:
                    raise ValueError("Unknown interrupt register")
            elif name in ("SetIntrMask", "startIntrDMA") and expr == ("secbase", 61441):
                base = 0x8010E798 if name == "SetIntrMask" else 0x8010EBA0
                symbol, addend = f"D_{base + addend:X}", 0
            elif name == "startIntrVSync" and expr == ("secbase", 61443) and addend in (0, 32, 36):
                symbol, addend = ("Vcount", addend - 32) if addend else ("gRevRamUse", 40)
            elif name == "startIntrDMA" and expr == ("secbase", 61443) and addend in (0, 4, 36):
                symbol, addend = "Vcount", addend + 16
            elif module == "ISO9660" and expr == ("secbase", 61441) and addend in (*ISO_STRINGS, 430):
                base = 428 if addend == 430 else addend
                symbol, addend = f"D_{0x8010E8A8 + base:X}", addend - base
            elif module == "ISO9660" and expr == ("secbase", 61443) and addend in (0, 4):
                symbol, addend = "CD_read_dma_mode", 220 + addend
            elif module == "ISO9660" and expr == ("secbase", 61446):
                symbol = "IsoDirectoryStorage"
                # The final comparison forms a one-past pointer, not another allocation.
                if not 0 <= addend < RUNTIME[symbol][1] and not (
                        addend == RUNTIME[symbol][1] and (kind, offset) in ((0x52, 2156), (0x54, 2160))):
                    raise ValueError("Unexpected ISO9660 directory extent")
            elif module == "CDREAD" and expr == ("secbase", 61443) and addend in (0, 8, 12, 28, 32, 36, 40):
                symbol, addend = "CD_read_dma_mode", 156 + addend
            elif module == "CDREAD" and expr == ("secbase", 61441) and addend in (0, 24, 48):
                symbol, addend = f"D_{0x8010E858 + addend:X}", 0
            elif module == "SYS" and library == "LIBCD.LIB" and expr == ("secbase", 61443) and not addend:
                symbol, addend = "CD_read_dma_mode", 12
            elif module == "BIOS" and library == "LIBCD.LIB" and expr == ("secbase", 61441):
                symbol = "jtbl_8010ED80" if addend == 432 else f"D_{0x8010EBD0 + addend:X}"
                addend = 0
            elif module == "BIOS" and library == "LIBCD.LIB" and expr == ("secbase", 61446):
                if addend not in (0, 8, 16, 24, 28, 32):
                    raise ValueError("Unexpected BIOS BSS offset")
                symbol = "D_80146210"
            elif expr == ("secbase", 61443) and "CD_intstr" in tables:
                if addend >= 172:
                    if addend not in (172, 204, 332, 460, 588, 688, 741) and not (
                            addend % 4 == 0 and (716 <= addend <= 744 or 768 <= addend <= 784)):
                        raise ValueError(f"Unsupported BIOS field in {name}")
                    base = 172
                else:
                    base = 36 if addend == 37 else addend
                symbol, = [n for n, sid, off in defs.values() if sid == 61443 and off == base and n in tables]
                addend -= base
            elif expr == ("secbase", 61443) and name == "_spu_note2pitch" and addend in (0, 24):
                symbol = "_spu_isCalled"
                addend += 16
            elif (expr == ("secbase", 61441) and name in ("SpuSetCommonAttr", "SpuSetVoiceAttr")
                  and addend in (0, 32)):
                symbol = "jtbl_8010EE30"
                if name == "SpuSetVoiceAttr":
                    symbol, addend = ("jtbl_8010EE90", 0) if addend else ("jtbl_8010EE30", 64)
            elif library == "LIBSPU.LIB" and expr[0] == "sym" and refs.get(expr[1]) in SPU_ALLOC and not addend:
                symbol = SPU_ALLOC[refs[expr[1]]]
            elif name == "firstfile" and expr == ("secbase", 61446) and addend in (0, 8):
                symbol = "FirstFileScratch"
            elif name == "_spu_init" and expr == ("secbase", 61441) and addend in (0, 16, 32, 52):
                symbol, addend = f"D_{0x8010EEB0 + addend:X}", 0
            elif module == "SPU" and expr == ("secbase", 61443) and addend in (64, 80, 84, 88):
                symbol, addend = "_spu_IRQCallback", addend - 60
            elif module == "S_INI" and expr == ("secbase", 61443):
                base = {36: 32, 106: 60}.get(addend, addend)
                symbol, = [t for t in tables if (t, 61443, base) in defs.values()]
                addend -= base
            elif expr[0] == "secbase" and library == "LIBSPU.LIB":
                # The first 24 bytes belong to _spu_RXX; subsequent fields have XDEFs.
                base = 0 if 0 <= addend < 24 else addend
                symbol, = [t for t in tables if (t, expr[1], base) in defs.values()]
                addend -= base
            else:
                symbol, = [table for table in tables if
                           (expr[0] == "sym" and (refs.get(expr[1]) == table
                            or (table in SDK_STORAGE.get((library, module), ())
                                and defs.get(expr[1]) == (table, 61446, None))))
                           or (expr[0] == "secbase" and (table, expr[1], 0) in defs.values())]
            if (pal_counter and symbol == "CD_read_dma_mode" and addend >= 140
                    and module in ("VMODE", "CDREAD", "ISO9660")):
                addend += 32
            if kind == 0x52:
                if pending is not None:
                    raise ValueError("Unpaired SDK high relocation")
                pending = (symbol, addend)
                field = ((addend + 0x8000) >> 16) & 0xFFFF
            else:
                if pending != (symbol, addend):
                    raise ValueError("Inconsistent SDK low relocation")
                pending = None
                field = addend & 0xFFFF
        else:
            raise ValueError(f"Unsupported {name} relocation at {offset:#x}")
        word, = struct.unpack_from("<I", raw, offset)
        struct.pack_into("<I", code, offset, (word & match_sdk.KEEP[kind]) | field)
        relocations.append((offset, {0x4A: 4, 0x52: 5, 0x54: 6}[kind], symbol))
    if pending is not None or {r[2] for r in relocations} - {name} != expected:
        raise ValueError(f"Invalid SDK references: {name}")
    return code, relocations


SDK_STORAGE = {
    ("LIBCD.LIB", "CDROM"): STREAM_RING,
    ("LIBCD.LIB", "C_005"): ("StFunc1", "StFunc2"),
    ("LIBCD.LIB", "BIOS"): ("StMode",),
    ("Libds.lib", "DSCB"): ("GlobalCallback",),
    ("LIBGPU.LIB", "SYS"): ("_que",),
    ("LIBGS.LIB", "GS_107"): ("GsLIGHTWSMATRIX", "_LC"),
    ("LIBPAD.LIB", "WAITRC2"): ("_startTime", "_waitTime"),
    ("LIBGS.LIB", "GS_123"): ("GsIDMATRIX", "GsIDMATRIX2", "GsWSMATRIX", "GsWSMATRIX_ORG"),
    ("LIBGS.LIB", "GS_001"): ("GsORGOFSX", "GsORGOFSY", "PSDCNT", "POSITION", "PSDIDX", "PSDGPU",
                              "GsDRAWENV", "GsDISPENV", "PSDBASEX", "PSDBASEY", "PSDOFSX", "PSDOFSY", "CLIP2"),
    ("LIBGS.LIB", "GS_104"): ("HWD0", "VWD0", "GsCLIP3near", "GsCLIP3far", "GsLIGHT_MODE"),
    ("LIBGS.LIB", "GLOBAL"): ("GsOUT_PACKET_P",),
    ("LIBGS.LIB", "MATRIX"): ("DSTACK",),
    ("LIBSPU.LIB", "SPU"): ("_spu_RQ",),
}


def check_sdk_storage(obj, names):
    for name in names:
        symbol, = [k for k, (n, sec, off) in obj.xdefs.items()
                   if n == name and off is None and obj.sections[sec].name == ".bss"]
        if obj.uninitialized_sizes[symbol] != RUNTIME[name][1]:
            raise ValueError(f"Wrong SDK allocation: {name}")


def check_pad_data(data, image, root, *, path=None, start_address=0x80121038):
    """LIBAPI PAD owns the final 16 bytes, not the preceding PADIF callbacks."""
    row, = [r for r in data if r.get("symbol") == "padIntFunc"]
    start = row["address"] + 32
    elf = read_elf(path or match_data.BUILD / Path(row["source_path"]).stem / "module.o")
    section, = [s for s in elf["sections"] if s["name"] == ".data"]
    rel, = [s for s in elf["sections"] if s["name"] == ".rel.data"]
    payload = section["data"][32:]
    if (start != start_address or row["size"] != 48 or not row["recovered"]
            or [off for off, _ in struct.iter_unpack("<II", rel["data"])] != [0, 4, 8, 12, 16]
            or hashlib.sha256(payload).hexdigest() != "37315a3e22e5cf5293b20b1ea3b5d0dbc84fa371b57e0eb0728e5c0e15880026"):
        raise ValueError("Incorrect PAD data fragment")
    if image is not None:
        member, = [m for m in psyq_lib.parse_lib((root / "LIBAPI.LIB").read_bytes()) if m.name == "PAD"]
        source = member.obj.sections[61443]
        if (source.name != ".data" or source.patches or source.data != payload
                or image.count(payload) != 1 or image.find(payload) != start - 0x8000F800):
            raise ValueError("Incorrect original LIBAPI PAD data")


def padif_input(matches, keys, addresses, image, root, *, start=0x80109908, placements=None, output=None):
    rows = sorted((r for r in matches if r.get("library") == "LIBPAD.LIB" and r.get("module") == "PADIF"),
                  key=lambda r: int(r["object_text_offset"], 16))
    entries, units, cursor = [], [], 0
    for row in rows:
        address = int(row["address"], 16)
        if int(row["object_text_offset"], 16) != cursor or address != start + cursor:
            raise ValueError("Invalid PADIF placement")
        entries.append((f"func_{0x80109908 + cursor:X}", cursor, row["size"]))
        units.append(dict(row, kind="code", address=address, name="core/" + keys[row["name"], address]))
        cursor += row["size"]
    if len(entries) != 5 or cursor != 1572 or rows[-1]["unowned_alignment_pad"]["bytes"] != 12:
        raise ValueError("Incorrect PADIF callback coverage")
    exports = {name: start + off for name, off, _ in entries}
    if image is None:
        return [], exports, {u["name"] for u in units}
    members = {m.name: m.obj for m in psyq_lib.parse_lib((root / "LIBPAD.LIB").read_bytes())}
    for module, storage in PAD_BSS.items():
        bss = members[module].sections[61446]
        if bss.name != ".bss" or bss.bss != RUNTIME[storage][1] or bss.data or bss.patches:
            raise ValueError(f"Incorrect original {module} BSS")
    for module, address, skip, size in (("PADMAIN", 0x8011FE08, 8, 128), ("PADPORTD", 0x8011FB6C, 0, 16)):
        section = members[module].sections[61443]
        if placements is not None:
            address = placements[address]
        offset = address - 0x8000F800
        if (section.name != ".data" or section.patches or len(section.data) != size
                or section.data[skip:] != image[offset + skip:offset + size]):
            raise ValueError(f"Incorrect original {module} data")
    obj = members["PADIF"]
    text, data = obj.sections[61442], obj.sections[61443]
    offsets = [off for _, off, _ in entries]
    expected = [(16 + 4*i, 16, (("op", 44), ("const", off), ("secbase", 61442))
                 if off else ("secbase", 61442)) for i, off in enumerate(offsets)]
    offset = (0x80121008 if placements is None else placements[0x80121008]) - 0x8000F800
    if (data.name != ".data" or len(data.data) != 48 or data.patches != expected
            or data.data[:16] != image[offset:offset + 16] or data.data[36:] != image[offset + 36:offset + 48]
            or text.name != ".text" or len(text.data) != cursor + 12 or any(text.data[cursor:])):
        raise ValueError("Incorrect original PADIF table or text extent")
    name = entries[0][0]
    routine = text.data[:cursor], text.patches, obj.xrefs, obj.xdefs
    code, relocs = translate_patches(name, "LIBPAD.LIB", "PADIF", routine, (61442, 0), PADIF_DATA, PADIF_CALLS)
    path = (output or BUILD / "sdk") / "padif.o"
    write_text_elf(path, code, 0, functions=entries, relocatable=True, relocations=relocs)
    imports = {n: addresses[n] for n in PADIF_DATA | PADIF_CALLS}
    return [Object(path, ".text", start, cursor, units, exports, imports)], {}, set()


def check_vsync_storage(obj, image):
    # The unreferenced prefix differs. Only the suffix is shared.
    for sid, name, skip, size, address in ((61443, ".data", 8, 32, 0x8011AA54),
                                           (61441, ".rdata", 0, 16, 0x8010E788)):
        section = obj.sections[sid]
        payload = section.data[skip:]
        if (section.name != name or section.patches or len(section.data) != size
                or image.count(payload) != 1 or image.find(payload) != address - 0x8000F800):
            raise ValueError(f"Incorrect VSync {name} placement")


def check_gte_storage(members, image):
    for name, address, size in (("MTX_006", 0x8011A57C, 784), ("MSC00", 0x80120FF8, 16)):
        section = members[name].obj.sections[61443]
        offset = address - 0x8000F800
        if (section.name != ".data" or section.patches or len(section.data) != size
                or section.data != image[offset:offset + size]
                or (name == "MTX_006" and image.count(section.data) != 1)):
            raise ValueError(f"Incorrect LIBGTE data placement: {name}")
    bss = members["PATCHGTE"].obj.sections[61446]
    if bss.name != ".bss" or bss.bss != RUNTIME["D_80146920"][1] or bss.data or bss.patches:
        raise ValueError("Incorrect PATCHGTE storage")


def check_sprintf(member, image):
    match_sdk.verify_data_alignment(member, image)
    sections = member.obj.sections
    if (sections[61441].name != ".rdata" or sections[61443].name != ".data"
            or len(sections[61443].data) != 16 or sections[61443].patches
            or sorted({expr[1][1] for _, _, expr in sections[61441].patches}) != list(SDK_LABELS["sprintf"])):
        raise ValueError("Unexpected sprintf data sections or switch targets")
    offset = 0x8011A56C - 0x8000F800
    if image[offset:offset + 16] != sections[61443].data:
        raise ValueError("Incorrect sprintf data placement")


def check_cd_bios(member, image):
    match_sdk.verify_data_alignment(member, image)
    section = member.obj.sections[61443]
    bss = member.obj.sections[61446]
    address, size = RUNTIME["D_80146210"]
    if (section.name != ".data" or len(section.data) != 800 or bss.name != ".bss"
            or bss.bss != size or bss.data or bss.patches):
        raise ValueError("Invalid LIBCD BIOS sections")
    bases = {61441: 0x8010EBD0, 61443: 0x8011FE88, 61446: address}
    data = bytearray(section.data)
    for pos, kind, expr in section.patches:
        delta = 0
        if expr[0] == ("op", 44) and expr[1][0] == "const":
            delta, expr = expr[1][1], expr[2]
        if kind != 16 or expr[0] != "secbase" or expr[1] not in bases or pos % 4:
            raise ValueError("Unexpected LIBCD BIOS data relocation")
        struct.pack_into("<I", data, pos, bases[expr[1]] + delta)
    offset = bases[61443] - 0x8000F800
    # The separate eight-byte PsyQ version tag precedes CD_cbsync.
    if (("CD_cbsync", 61443, 8) not in member.obj.xdefs.values()
            or section.patches.count((748, 16, ("secbase", 61446))) != 1
            or image[offset + 8:offset + len(data)] != data[8:] or image.count(data[8:]) != 1):
        raise ValueError("Incorrect LIBCD BIOS data placement")


def check_spu_tables(members, image):
    alloc = members["S_M"].obj
    if any((name, 61443, int(label[2:], 16) - 0x80121928) not in alloc.xdefs.values()
           for name, label in SPU_ALLOC.items()):
        raise ValueError("Invalid LIBSPU allocation exports")
    init = members["S_INI"].obj
    pitch = members["S_N2P"].obj.sections[61443]
    head = init.sections[61443]
    offset = 0x80121118 - 0x8000F800
    if (("_spu_isCalled", 61443, 112) not in init.xdefs.values()
            or head.name != ".data" or pitch.name != ".data" or head.patches or pitch.patches
            or len(head.data) != 128 or len(pitch.data) != 288 or image.count(pitch.data) != 1
            or head.data[8:112] != image[offset - 104:offset]
            or head.data[112:] + pitch.data != image[offset:offset + 304]):
        raise ValueError("Invalid LIBSPU pitch data")
    match_sdk.verify_data_alignment(members["S_SVA"], image)
    common = members["S_SCA"]
    match_sdk.verify_sdk_switch(common, image, common.obj.sections[61441], common.obj.sections[61442],
                                0x8010EE30, 0x801074F4, range(0, 64, 4))
    for module, name in (("S_SCA", "SpuSetCommonAttr"), ("S_SVA", "SpuSetVoiceAttr")):
        section = members[module].obj.sections[61441]
        labels = SDK_LABELS[name]
        if (section.name != ".rdata" or len(section.data) != 64
                or sorted(expr[1][1] for _, _, expr in section.patches) != list(labels)):
            raise ValueError(f"Unexpected {module} switch labels")


def check_sdk_sections(root, image):
    for library, member, sid, base, length in (
            ("LIBCD.LIB", "SYS", 61443, 0x8011FB8C, 128),
            ("LIBCD.LIB", "C_011", 61441, 0x8010EB50, 32),
            ("LIBCD.LIB", "C_011", 61443, 0x8011FCC0, 80),
            ("LIBCD.LIB", "C_003", 61443, 0x8011FD20, 16),
            ("LIBCD.LIB", "EVENT", 61441, 0x8010E828, 32),
            ("LIBCD.LIB", "EVENT", 61443, 0x8011FB7C, 16),
            ("LIBGPU.LIB", "BREAK", 61443, 0x8011FC90, 32),
            ("LIBAPI.LIB", "COUNTER", 61443, 0x80120CF0, 32),
            ("LIBSPU.LIB", "SPU", 61441, 0x8010EEB0, 80),
            ("LIBSPU.LIB", "SPU", 61443, 0x80121048, 96),
            ("LIBSPU.LIB", "S_M", 61443, 0x80121928, 16),
            ("LIBGTE.LIB", "MSC02", 61443, 0x80120B38, 416),
            ("LIBCD.LIB", "ISO9660", 61441, 0x8010E8A8, 496),
            ("LIBCD.LIB", "ISO9660", 61443, 0x8011FC5C, 16),
            ("LIBETC.LIB", "VMODE", 61443, 0x8011FC0C, 16),
            ("LIBGS.LIB", "2D_COM1", 61441, 0x8010EB70, 48),
            ("LIBGS.LIB", "GS_108", 61441, 0x8010E738, 32),
            ("LIBETC.LIB", "INTR", 61443, 0x8011EA6C, 4288),
            ("LIBETC.LIB", "INTR", 61441, 0x8010E798, 112),
            ("LIBETC.LIB", "INTR_VB", 61443, 0x8011FDA8, 48),
            ("LIBETC.LIB", "INTR_DMA", 61443, 0x8011FDD8, 48),
            ("LIBETC.LIB", "INTR_DMA", 61441, 0x8010EBA0, 48)):
        obj, = [m.obj for m in psyq_lib.parse_lib((root / library).read_bytes()) if m.name == member]
        section = obj.sections[sid]
        payload = section.data[:length]
        if (section.name != {61441: ".rdata", 61443: ".data"}[sid]
                or len(payload) != length or any(p[0] < length for p in section.patches)
                or image[base - 0x8000F800:base - 0x8000F800 + length] != payload
                or (length > 16 and image.count(payload) != 1)):
            raise ValueError(f"Incorrect {library} {member} data")
        if member == "ISO9660" and obj.sections[61446].bss != RUNTIME["IsoDirectoryStorage"][1]:
            raise ValueError("Incorrect ISO9660 directory storage")
        if member == "INTR" and sid == 61443:
            check_intr_table(section)


def check_intr_table(section):
    targets = [(4288, 61441, 0), (4296, 61442, 1084), (4300, 61442, 404),
               (4304, 61442, 1412), (4312, 61442, 1572), (4316, 61443, 88), (4320, 61443, 4288)]
    expected = [(off, 16, (("op", 44), ("const", delta), ("secbase", sid)) if delta else ("secbase", sid))
                for off, sid, delta in targets]
    if section.patches != expected or sorted(delta - 380 for _, sid, delta in targets if sid == 61442) != list(
            SDK_LABELS["SetIntrMask"]):
        raise ValueError("Unexpected INTR callback table")


def cd_prefix(addresses, image):
    manifest = json.loads((ROOT / "config/sdk_functions.json").read_text())
    modules, _ = main_sdk_private.validate_private_modules(manifest)
    module = dict(modules[main_sdk_private.CD_BIOS])
    obj = match_overlay_sdk.original_object(module, sdk_tags.library_dir())
    module["external_bindings"] = {name: hex(addresses[name]) for name in obj.xrefs.values()}
    owners = json.loads((ROOT / "config/data_objects.json").read_text())["objects"]
    match_overlay_sdk.verify_object(module, obj, image[0x800:])
    main_sdk_private.verify_cd_bios(module, obj, image[0x800:], {r["name"]: r for r in owners})
    text = obj.sections[61442]
    return text.data[:1380], [p for p in text.patches if p[0] < 1380], obj.xrefs, obj.xdefs


CDREAD_DATA = {"D_8011FB7C", "CD_read_dma_mode", "D_8010E858", "D_8010E870", "D_8010E888"}
CDREAD_CALLS = {"CdSyncCallback", "CdDataCallback", "CdGetSector2", "CdDataSync", "CdGetSector",
                "CdPosToInt", "puts", "VSync", "CdReadyCallback", "CdControlF", "CdStatus",
                "CdControl", "CdLastPos", "CdFlush", "CdMode", "CdControlB", "CdReady"}


def cdread_offset(offset):
    if 0 <= offset < 1376:
        return offset
    if 1792 <= offset < 2464:
        return offset - 416
    raise ValueError("Reference to omitted CDREAD text")


def cdread_input(matches, keys, addresses, image, root, *, start=0x800F9DD8, output=None, pal_module=None):
    rows = sorted((r for r in matches if r.get("library") == "LIBCD.LIB" and r.get("module") == "CDREAD"),
                  key=lambda r: int(r["address"], 16))
    entries, units = [], []
    offsets = (0, 52, 680, 888, 1792, 2204)
    for row, offset in zip(rows, offsets, strict=True):
        address = int(row["address"], 16)
        if (address != start + cdread_offset(offset)
                or ("object_text_offset" in row and int(row["object_text_offset"], 16) != offset)):
            raise ValueError("Incorrect CDREAD entry")
        entries.append((row["name"], address - start, row["size"]))
        units.append(dict(row, kind="code", address=address, name="core/" + keys[row["name"], address]))
    if [off + size for _, off, size in entries] != [52, 680, 888, 1376, 1788, 2048]:
        raise ValueError("Invalid CDREAD extents")
    exports = {name: start + off for name, off, _ in entries}
    if image is None:
        return [], exports, {u["name"] for u in units}
    manifest = json.loads((ROOT / "config/sdk_functions.json").read_text())
    modules, _ = main_sdk_private.validate_private_modules(manifest)
    module = dict(modules["LIBCD.LIB", "CDREAD"]) if pal_module is None else pal_module
    obj = match_overlay_sdk.original_object(module, root)
    refs = {i: module["data_aliases"].get(name, name) for i, name in obj.xrefs.items()}
    module["external_bindings"] = {name: hex(addresses[refs[i]]) for i, name in obj.xrefs.items()}
    match_overlay_sdk.verify_object(module, obj, image[0x800:])
    text = obj.sections[61442]
    patches = [(cdread_offset(off), kind, expr) for off, kind, expr in text.patches
               if off < 1376 or 1792 <= off < 2464]
    if len(patches) != 135 or any((name, 61442, off) not in obj.xdefs.values()
                                 for name, off in (("CdRead", 1792), ("CdReadSync", 2204))):
        raise ValueError("Unexpected CDREAD exports or relocation count")
    routine = text.data[:1376] + text.data[1792:2464], patches, refs, obj.xdefs
    code, relocs = translate_patches(entries[0][0], "LIBCD.LIB", "CDREAD", routine,
                                    (61442, 0), CDREAD_DATA, CDREAD_CALLS, pal_counter=pal_module is not None)
    path = (output or BUILD / "sdk") / "cdread.o"
    write_text_elf(path, code, 0, functions=entries, relocatable=True, relocations=relocs)
    imports = {n: addresses[n] for n in CDREAD_DATA | CDREAD_CALLS}
    return [Object(path, ".text", start, len(code), units, exports, imports)], {}, set()


GPU_RANGES = ((0, 372), (740, 1424), (1576, 1952), (2152, 2720),
              (2988, 4312), (4360, 10952), (12000, 12080))
GPU_CALLBACKS = (8432, 8468, 6420, 8192, 8248, 8312, 7552, 6980, 9156, 8228, 6196, 8384, 9764, 6172, 10100)
GPU_STRINGS = (56, 88, 200, 220, 240, 252, 272, 276, 300, 312, 324, 360, 384, 404, 456, 480)
GPU_DATA = {"D_8011A894", "D_8011A8D4", "D_8011A8D8", "GEnv", "_qin", "_qout", "_que",
            "GpuScratch"} | {f"D_{0x8010E518 + off:X}" for off in GPU_STRINGS}
GPU_CALLS = {"printf", "ResetCallback", "GPU_cw", "DMACallback", "memcpy", "GetVideoMode", "SetIntrMask", "VSync"}


def gpu_offset(offset):
    cursor = 0
    for start, end in GPU_RANGES:
        if start <= offset < end:
            return cursor + offset - start
        cursor += end - start
    raise ValueError("Reference to omitted GPU text")


def gpu_field(expr, offset, defs):
    if expr == ("secbase", 61441) and offset in GPU_STRINGS:
        return f"D_{0x8010E518 + offset:X}", 0
    if expr == ("secbase", 61446) and offset in (0, 40, 72):
        return "GpuScratch", offset
    if expr[0] == "sym" and defs.get(expr[1]) == ("_que", 61446, None) and offset in (0, 4, 8, 12):
        return "_que", offset
    if expr == ("secbase", 61443):
        if offset in (8, 72, 76):
            return f"D_{0x8011A88C + offset:X}", 0
        if 80 <= offset < 376:
            return "GEnv", offset - 80
        if offset == 376:
            return "_qin", 0
        if 380 <= offset <= 400 and offset % 4 == 0:
            return "_qout", offset - 380
    raise ValueError("Unsupported GPU storage reference")


def gpu_input(matches, keys, addresses, image, root, *, start=0x800F3E8C, output=None):
    rows = sorted((r for r in matches if r.get("library") == "LIBGPU.LIB" and r.get("module") == "SYS"),
                  key=lambda r: int(r["address"], 16))
    entries, units, cursor = [], [], 0
    for row in rows:
        address = int(row["address"], 16)
        if address != start + cursor:
            raise ValueError("Noncontiguous GPU exports")
        entries.append((row["symbol"], cursor, row["size"]))
        units.append(dict(row, kind="code", address=address, name="core/" + keys[row["name"], address]))
        cursor += row["size"]
    if len(entries) != 17 or cursor != sum(b - a for a, b in GPU_RANGES) or entries[0][0] != "ResetGraph":
        raise ValueError("Incorrect GPU coverage")
    labels = [(f"L_{0x800F3E8C + gpu_offset(off):X}", gpu_offset(off)) for off in GPU_CALLBACKS]
    exports = {name: start + off for name, off, _ in entries}
    exports.update({name: start + off for name, off in labels})
    if image is None:
        return [], exports, {u["name"] for u in units}
    obj, = [m.obj for m in psyq_lib.parse_lib((root / "LIBGPU.LIB").read_bytes()) if m.name == "SYS"]
    text, data, strings = (obj.sections[i] for i in (61442, 61443, 61441))
    for name, offset, size in entries:
        original, = [pos for n, sid, pos in obj.xdefs.values() if sid == 61442 and n == name]
        if gpu_offset(original) != offset or gpu_offset(original + size - 1) != offset + size - 1:
            raise ValueError(f"Invalid original GPU range: {name}")
    expected = [(12 + 4*i, 16, (("op", 44), ("const", off), ("secbase", 61442)))
                for i, off in enumerate(GPU_CALLBACKS)]
    # The unreferenced eight-byte version header differs in retail.
    string_start = addresses["D_8010E518"] - 0x8000F800
    env_start = addresses["GEnv"] - 0x8000F800
    if (len(text.data) != 12080 or obj.sections[61446].bss != RUNTIME["GpuScratch"][1]
            or strings.patches or len(strings.data) != 544 or image.find(strings.data) != string_start
            or image.count(strings.data) != 1 or len(data.data) != 416
            or data.data[80:] != image[env_start:env_start + 336]
            or data.patches[:1] != [(8, 16, ("secbase", 61441))] or data.patches[1:16] != expected
            or data.patches[16:] != [(72, 16, (("op", 44), ("const", 8), ("secbase", 61443))),
                                     (76, 16, ("sym", 22))] or obj.xrefs[22] != "printf"):
        raise ValueError("Unexpected GPU sections or callback table")
    raw = b"".join(text.data[a:b] for a, b in GPU_RANGES)
    patches = [(gpu_offset(off), kind, expr) for off, kind, expr in text.patches
               if any(a <= off < b for a, b in GPU_RANGES)]
    if len(patches) != 601:
        raise ValueError("Unexpected GPU relocation count")
    routine = raw, patches, obj.xrefs, obj.xdefs
    code, relocs = translate_patches("ResetGraph", "LIBGPU.LIB", "SYS", routine, (61442, 0), GPU_DATA, GPU_CALLS)
    path = (output or BUILD / "sdk") / "gpu.o"
    write_text_elf(path, code, 0, functions=entries, relocatable=True, relocations=relocs, labels=labels)
    imports = {n: addresses[n] for n in GPU_DATA | GPU_CALLS}
    return [Object(path, ".text", start, cursor, units, exports, imports)], {}, set()


def sdk_signatures(data, rows):
    """Pair each signature with its export. Require all three even during public replay."""
    tags = [r for r in data if "sdk_tag" in r]
    by_symbol = {r["sdk_tag"]: r for r in tags}
    if len(tags) != len(sdk_tags.TAGS) or by_symbol.keys() != sdk_tags.TAGS.keys():
        raise ValueError("Invalid SDK signature inventory")
    for name, (base, lib, module, _, digest) in sdk_tags.TAGS.items():
        tag = by_symbol[name]
        row, = [r for r in rows if r["symbol"] == name]
        if ((tag["name"], tag["kind"], tag["address"], tag["size"], tag["target_sha256"])
                != (f"main_data/sdk/{module}", "data", base, 8, digest)
                or not tag["recovered"] or int(row["address"], 16) != base + 8
                or (row["library"], row["module"]) != (lib, module)):
            raise ValueError(f"Unexpected SDK signature owner: {name}")
    return by_symbol


def write_sdk_member(path, name, payload, relocs, labels, signature=b""):
    """Keep the unpatched member prefix outside the function symbol."""
    offset = len(signature)
    if name in sdk_tags.TAGS:
        if offset != 8 or hashlib.sha256(signature).hexdigest() != sdk_tags.TAGS[name][-1]:
            raise ValueError(f"Incorrect SDK signature: {name}")
    elif offset:
        raise ValueError(f"Unexpected SDK prefix: {name}")
    write_text_elf(path, signature + payload, 0, functions=[(name, offset, len(payload))],
                   relocatable=True, relocations=[(p + offset, k, n) for p, k, n in relocs],
                   labels=[(n, p + offset) for n, p in labels])


def startup_object(row, routine):
    """Resolve SNMAIN section operations against the actual output layout."""
    raw, patches, refs, defs = routine
    name = row["symbol"]
    if (name not in ("__main", "__SN_ENTRY_POINT")
            or (row["library"], row["module"], len(raw)) != ("LIBSN.LIB", "SNMAIN", row["size"])):
        raise ValueError("Unexpected SNMAIN member")
    sections = {
        ("secstart", 11572): "snClearStart",
        ("secend", 11573): "sf3_stream_texture_cache_base",
        ("secstart", 11571): "_gp",
        ("secstart", 11568): "snCtors",
        (("op", 50), ("const", 4), (("op", 46), ("secstart", 11568), ("secend", 11568))): "snCtorCount",
        (("op", 44), ("secbase", 11572), ("const", 0)): "snSavedReturn",
        (("op", 44), ("secbase", 11570), ("const", 0)): "snConstructed",
        (("op", 44), ("secbase", 11570), ("const", 4)): "D_8011FC70",
        (("op", 44), ("secbase", 11570), ("const", 8)): "D_8011FC74",
    }
    targets = {**{("sym", k): v for k, v in refs.items()}, **sections}
    if any(expr not in targets for _, _, expr in patches):
        raise ValueError("Unknown SNMAIN section expression")
    symbols = {i: targets[expr] for i, (_, _, expr) in enumerate(patches)}
    normalized = [(off, kind, ("sym", i)) for i, (off, kind, _) in enumerate(patches)]
    if name == "__main":
        tables = {"snConstructed", "snCtors", "snCtorCount"}
        calls = set()
    else:
        tables = {"snClearStart", "sf3_stream_texture_cache_base", "_gp", "snSavedReturn",
                  "D_8011FC70", "D_8011FC74", "_stacksize", "_ramsize"}
        calls = {"main", "InitHeap"}
    return translate_patches(name, row["library"], row["module"], (raw, normalized, symbols, defs),
                             (11567, 168 if name == "__main" else 0), tables, calls)


def check_startup_sections(root):
    sn, = [m.obj for m in psyq_lib.parse_lib((root / "LIBSN.LIB").read_bytes()) if m.name == "SNMAIN"]
    if ([sn.sections[i].name for i in range(11567, 11574)] !=
            [".text", ".ctors", ".dtors", ".data", ".sdata", ".sbss", ".bss"]
            or sn.sections[11568].data or sn.sections[11568].bss
            or sn.sections[11572].bss != RUNTIME["snSavedReturn"][1]
            or sn.sections[11570].data != bytes(36)
            or not {("__heapbase", 11570, 4), ("__heapsize", 11570, 8),
                    ("__SN_ENTRY_POINT", 11567, 0), ("__main", 11567, 168)} <= set(sn.xdefs.values())):
        raise ValueError("Invalid SDK startup sections")


def sdk_inputs(matches, keys, data, image):
    """Private links contain original LIB text. CI can replay only their symbol interface."""
    approved = json.loads((ROOT / "config/sdk_link_exports.json").read_text())["symbols"]
    rows = [r for r in matches if r.get("sdk") and "module" in r and "object_text_offset" not in r]
    prefix, = [r for r in matches if r["name"] == "BIOS_text_0000"]
    rows.append(dict(prefix, symbol=prefix["name"]))
    if ([r["symbol"] for r in rows if r["symbol"] in approved] != approved
            or not (SDK_REFERENCES.keys() | SDK_CALLS.keys()) <= {r["symbol"] for r in rows}):
        raise ValueError("Invalid SDK link inventory")
    private = image is not None
    root = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    signatures = sdk_signatures(data, rows)
    check_pad_data(data, image, root)
    if private:
        table = match_sdk.library_routines(root)
        check_startup_sections(root)
        prefixes = sdk_tags.verify(image, match_sdk.load_manifest()["functions"], routines=table)
        check_sdk_sections(root, image)
        first, = [m.obj for m in psyq_lib.parse_lib((root / "LIBAPI.LIB").read_bytes()) if m.name == "FIRST"]
        if first.sections[61446].bss != RUNTIME["FirstFileScratch"][1]:
            raise ValueError("Incorrect FIRST scratch storage")
        pad, = [m.obj for m in psyq_lib.parse_lib((root / "LIBPAD.LIB").read_bytes()) if m.name == "PADENTRY"]
        if (("PadInfoAct", 61442, 624) not in pad.xdefs.values() or pad.sections[61441].patches != [
                (4*i, 16, (("op", 44), ("const", 624 + off), ("secbase", 61442)))
                for i, off in enumerate(SDK_LABELS["PadInfoAct"])]):
            raise ValueError("Incorrect PadInfoAct table")
        vsync, = [m for m in psyq_lib.parse_lib((root / "LIBETC.LIB").read_bytes()) if m.name == "VSYNC"]
        check_vsync_storage(vsync.obj, image)
        check_gte_storage({m.name: m for m in psyq_lib.parse_lib((root / "LIBGTE.LIB").read_bytes())}, image)
        member, = [m for m in psyq_lib.parse_lib((root / "LIBC.LIB").read_bytes()) if m.name == "SPRINTF"]
        check_sprintf(member, image)
        bios, = [m for m in psyq_lib.parse_lib((root / "LIBCD.LIB").read_bytes()) if m.name == "BIOS"]
        check_cd_bios(bios, image)
        for m in psyq_lib.parse_lib((root / "LIBCD.LIB").read_bytes()):
            if m.name in STREAM_SCRATCH and m.obj.sections[61446].bss != RUNTIME[STREAM_SCRATCH[m.name]][1]:
                raise ValueError(f"Incorrect {m.name} stream storage")
        for (library, module), symbols in SDK_STORAGE.items():
            members = {m.name: m for m in psyq_lib.parse_lib((root / library).read_bytes())}
            check_sdk_storage(members[module].obj, symbols)
            if module == "GS_001" and members[module].obj.sections[61446].bss != RUNTIME["GsGraphScratch"][1]:
                raise ValueError("Incorrect GS_001 anonymous storage")
            if (library, module) == ("LIBGS.LIB", "GS_123"):
                match_sdk.verify_data_alignment(members[module], image)
            if library == "LIBSPU.LIB":
                check_spu_tables(members, image)
    addresses = {r["symbol"]: r["address"] for r in data if r["recovered"] and "address" in r}
    addresses.update({n: RUNTIME[n][0] for n in PAD_BSS.values()})
    addresses["D_80146920"] = RUNTIME["D_80146920"][0]
    addresses["D_80146210"] = RUNTIME["D_80146210"][0]
    addresses["GpuScratch"] = RUNTIME["GpuScratch"][0]
    addresses["GsGraphScratch"] = RUNTIME["GsGraphScratch"][0]
    addresses["IsoDirectoryStorage"] = RUNTIME["IsoDirectoryStorage"][0]
    addresses["FirstFileScratch"] = RUNTIME["FirstFileScratch"][0]
    addresses.update({n: RUNTIME[n][0] for n in STREAM_SCRATCH.values()})
    for symbols in SDK_STORAGE.values():
        addresses.update({name: RUNTIME[name][0] for name in symbols})
    addresses.update({r["symbol"]: int(r["address"], 16) for r in rows})
    addresses.update({"snClearStart": addresses["D_801221D4"] + 4, "snCtors": addresses["D_801221D4"] + 4,
                      "snCtorCount": 0, "snSavedReturn": RUNTIME["snSavedReturn"][0],
                      "snConstructed": addresses["CD_read_dma_mode"] + 236,
                      "sf3_stream_texture_cache_base": 0x80146950, "main": 0x80029ED8})
    if {r["symbol"]: r["size"] for r in rows if r["symbol"] in PAD_TARGETS} != {
            n: size for n, (_, size) in PAD_TARGETS.items()}:
        raise ValueError("Invalid split LIBPAD target extents")
    objects, interface, names = padif_input(matches, keys, addresses, image, root)
    for member in (cdread_input, gpu_input):
        inputs, callbacks, replay = member(matches, keys, addresses, image, root)
        objects.extend(inputs)
        interface.update(callbacks)
        names.update(replay)
    for row in rows:
        name = row["symbol"]
        if private:
            routine = cd_prefix(addresses, image) if name == "BIOS_text_0000" else table[row["library"], row["module"], name]
            if (not routine[1]) != (name in approved):
                raise ValueError(f"Changed SDK relocation inventory: {name}")
        startup = name in ("__SN_ENTRY_POINT", "__main")
        if not startup and name not in approved and name not in SDK_REFERENCES and name not in SDK_CALLS:
            continue
        start = int(row["address"], 16)
        unit = dict(row, kind="code", address=start, name="core/" + keys[row["name"], start])
        labels = [(f"L_{start + off:X}", off) for off in SDK_LABELS.get(name, ())]
        exports = {name: start, **{label: start + offset for label, offset in labels}}
        if private:
            path = BUILD / "sdk" / f"{start:X}.o"
            imports = {}
            if startup or name in SDK_REFERENCES or name in SDK_CALLS:
                payload, relocs = startup_object(row, routine) if startup else sdk_object(row, routine)
                imports = {sym: addresses[sym] for _, _, sym in relocs if sym != name}
            else:
                payload, relocs = sdk_payload(row, routine), []
            signature = prefixes.get(name, b"")
            write_sdk_member(path, name, payload, relocs, labels, signature)
            units = [signatures[name], unit] if signature else [unit]
            objects.append(Object(path, ".text", start - len(signature), len(payload) + len(signature),
                                  units, exports, imports))
        else:
            interface.update(exports)
            names.add(unit["name"])
            if name in signatures:
                names.add(signatures[name]["name"])
    return objects, interface, names


MOVIE_CARD_EXPORTS = {"_card_info", "_card_load", "InitCARD2", "StartCARD2",
                      "_card_write", "_card_read", "_new_card"}
OVERLAY_RUNTIME = {
    "TITLE2": {"mData": (0x8015E5F0, 4)},
    "MOVIE": {"cardPatchReturn": (0x8014C320, 16), **movie_card_events.RUNTIME, **movie_card_tables.SCRATCH},
    "INIT": {
        "CameraGlobal0": (0x8016EDC0, 2),
        "D_8016EDC8": (0x8016EDC8, 4 + 7 * 4 + 7 * 4),
        "InitGlobal_8016EE04": (0x8016EE04, 4),
        "D_8016EE08": (0x8016EE08, 21 * 48),
        "D_8016F1F8": (0x8016F1F8, 42 * 24),
        "D_8016F5E8": (0x8016F5E8, 44 * 24),
        "D_8016FA08": (0x8016FA08, 48),
        "D_8016FA38": (0x8016FA38, 5 * 24),
        "shadowTexture_8016FAB8": (0x8016FAB8, 32 * 16 * 2),
        "mLevelInitSounds": (0x8016FEB8, 4 + 8 * 4),
        "D_8016FEE0": (0x8016FEE0, 12 + 2 * 10 * 32),
        "gLevelAmbientObjectSounds": (0x801706F0, 4 + 8 * 6),
    },
    "MENU": {"mSelectionRect": (0x8014FC48, 24), "mMenuStringTable": (0x8014FF60, 120 * 4)},
    "MENU2": {"mCursorTarget": (0x8014F738, 8), "mCursorCurrent": (0x8014F740, 8),
              "mCursorStep": (0x8014F748, 8), "mMenuStringTable": (0x8014FA50, 120 * 4)},
}


def movie_card_members(units, base, private, resident, *, manifest=None, output_dir=None, runtime=None):
    """Keep the patch prefix with its consumers; INIT uses only its first export."""
    if manifest is None:
        manifest = match_overlay_sdk.load_manifest()
        output_dir, runtime = BUILD / "sdk", OVERLAY_RUNTIME["MOVIE"]
    elif not private or output_dir is None or runtime is None:
        raise ValueError("Regional card members require private inputs and local storage")
    root = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    wrappers = {r["name"]: int(r["address"], 16) for r in manifest["source_functions"]
                if r["target_file"] == "BIN/MOVIE.OVL" and r["name"] in ("InitCARD", "StartCARD")}
    if wrappers.keys() != {"InitCARD", "StartCARD"}:
        raise ValueError("Missing MOVIE card source definitions")
    objects, interface, replay = [], {}, set()
    for key in ("MOVIE_LIBCARD_PATCH", "MOVIE_LIBMCRD_INIT"):
        module, = [m for m in manifest["modules"] if m["id"] == key]
        patch = key == "MOVIE_LIBCARD_PATCH"
        placement, = module["text_placements"]
        start = base + int(placement["target_file_offset"], 16)
        size = int(placement["object_end"], 16)
        imports = {k: int(v, 16) for k, v in module["external_bindings"].items()}
        if (int(placement["object_start"], 16) or module["target_file"] != "BIN/MOVIE.OVL"
                or any(resident.get(k) != v for k, v in imports.items())):
            raise ValueError(f"Missing resident dependency or incorrect placement: {key}")
        if not patch:
            imports.update(wrappers)
        calls = set(imports)
        tables = set()
        if patch:
            binding = module["section_bindings"][".bss"]
            address, length = runtime["cardPatchReturn"]
            if (base + int(binding["target_file_offset"], 16), binding["size"]) != (address, length):
                raise ValueError("Incorrect card patch storage")
            imports["cardPatchReturn"] = address
            tables.add("cardPatchReturn")
        spans, functions, cursor = [], [], 0
        rows = sorted((r for r in manifest["functions"] if r["module_id"] == key),
                      key=lambda r: int(r["address"], 16))
        for row in rows:
            unit, = [u for u in units if u.get("function") == row["name"] and u["file"] == module["target_file"]]
            if (not unit["sdk"] or not unit["recovered"] or unit["size"] != row["size"]
                    or unit["target_sha256"] != row["target_sha256"]
                    or base + unit["offset"] != start + cursor or int(row["address"], 16) != start + cursor):
                raise ValueError(f"Invalid MOVIE member span: {row['name']}")
            spans.append(dict(unit, address=start + cursor))
            if row["symbol"] != ".text":
                functions.append((row["symbol"], cursor, unit["size"]))
            cursor += unit["size"]
        if cursor != size:
            raise ValueError(f"Incomplete MOVIE member placement: {key}")
        exports = {name: start + offset for name, offset, _ in functions}
        if not private:
            interface.update(exports)
            replay.update(u["name"] for u in spans)
            continue
        obj = match_overlay_sdk.original_object(module, root)
        text = obj.sections[61442]
        for symbol, offset, count in functions:
            if match_overlay_sdk.original_export(obj, symbol) != (61442, offset, offset + count):
                raise ValueError(f"Incorrect original MOVIE export: {symbol}")
        labels = []
        name = "MemCardInit"
        if patch:
            bss = obj.sections[61446]
            if (len(text.data) != size or bss.name != ".bss" or bss.bss != length
                    or bss.data or bss.patches):
                raise ValueError("Incorrect original PATCH layout")
            name = "MovieCardPatchText"
            labels.append((name, 0))
            exports[name] = start
        patches = [p for p in text.patches if p[0] < size]
        if text.name != ".text" or len(patches) != module["expected_relocations"]:
            raise ValueError(f"Incorrect MOVIE relocation inventory: {key}")
        routine = text.data[:size], patches, obj.xrefs, obj.xdefs
        code, relocs = translate_patches(name, module["library"], module["module"], routine,
                                         (61442, 0), tables, calls)
        path = output_dir / f"movie_{start:X}.o"
        write_text_elf(path, code, 0, functions=functions, labels=labels,
                       relocatable=True, relocations=relocs)
        objects.append(Object(path, ".text", start, size, spans, exports, imports))
    return objects, interface, replay, wrappers


def movie_card_inputs(units, base, private, *, manifest=None, output_dir=None):
    """Only whole, relocation-free card members are available as MOVIE-local leaves."""
    if manifest is None:
        manifest = match_overlay_sdk.load_manifest()
        output_dir = BUILD / "sdk"
    elif not private or output_dir is None:
        raise ValueError("Regional card exports require private inputs")
    modules = {m["id"]: m for m in manifest["modules"]}
    rows = {r["name"]: r for r in manifest["functions"] if r["symbol"] in MOVIE_CARD_EXPORTS}
    objects, interface, replay = [], {}, set()
    seen = set()
    root = Path(os.environ.get("SF_PSYQ_LIB", ROOT / "../../sdk/4.4/lib"))
    for unit in units:
        if unit["file"] != "BIN/MOVIE.OVL" or unit.get("function") not in rows:
            continue
        row = rows[unit["function"]]
        module = modules[row["module_id"]]
        symbol = row["symbol"]
        start = base + unit["offset"]
        size = unit["size"]
        if (symbol in seen or module["library"] != "LIBCARD.LIB" or module["target_file"] != unit["file"]
                or module["expected_relocations"] or not unit["recovered"] or not unit["sdk"]
                or start != int(row["address"], 16) or size != row["size"]
                or unit["target_sha256"] != row["target_sha256"]):
            raise ValueError(f"Invalid MOVIE card unit: {symbol}")
        seen.add(symbol)
        if private:
            obj = match_overlay_sdk.original_object(module, root)
            sid, offset, end = match_overlay_sdk.original_export(obj, symbol)
            section = obj.sections[sid]
            if offset or end != size or size != len(section.data) or section.patches:
                raise ValueError(f"Expected complete MOVIE card export: {symbol}")
            path = output_dir / f"movie_{start:X}.o"
            write_text_elf(path, bytes(section.data), 0, symbol, relocatable=True)
            objects.append(Object(path, ".text", start, size, [dict(unit, address=start)], {symbol: start}, {}))
        else:
            interface[symbol] = start
            replay.add(unit["name"])
    if seen != MOVIE_CARD_EXPORTS:
        raise ValueError("Incomplete MOVIE card export inventory")
    return objects, interface, replay


def main_views(objects):
    """Require an exact exported MAIN unit start and an unambiguous address label."""
    owners = {}
    functions = defaultdict(set)
    exports = set()
    uses = defaultdict(set)
    for obj in objects:
        exports.update(obj.exports)
        for name, address in obj.imports.items():
            uses[name].add(address)
        for unit in obj.units:
            # Private SDK objects are absent during source-only replay.
            if unit["kind"] == "code" and not unit.get("sdk"):
                # Case-colliding report keys have an address suffix, unlike ELF symbols.
                symbol = unit.get("function", unit["name"].removeprefix("core/"))
                if obj.exports.get(symbol) == unit["address"]:
                    functions[unit["address"]].add(symbol)
                continue
            if unit["kind"] != "data":
                continue
            address = unit["address"]
            symbol = unit["symbol"]
            if obj.exports.get(symbol) == address:
                owners[address] = symbol
    views = {}
    for name, addresses in uses.items():
        if len(addresses) != 1 or name in exports or name in ALIASES or name in RUNTIME:
            continue
        address, = addresses
        if address in owners and f"D_{address:08X}" in (name, owners[address]):
            views[name] = owners[address]
        elif name in (f"func_{address:08X}", f"sf_func_{address:08X}") and len(functions[address]) == 1:
            views[name], = functions[address]
    return views


def closed(objects, resident, aliases=None, *, gp=GP):
    """Drop missing/wrong providers transitively; mutually dependent groups can stay."""
    active = {obj.start: obj for obj in objects}
    if len(active) != len(objects):
        raise ValueError("Duplicate object start")
    while True:
        providers = dict(resident)
        for obj in active.values():
            for name, address in obj.exports.items():
                if name in providers:
                    raise ValueError(f"Multiple definitions: {name}")
                providers[name] = address
        providers["_gp"] = gp
        for alias, owner in (aliases or {}).items():
            if owner in providers:
                if alias in providers:
                    raise ValueError(f"Duplicate alias: {alias}")
                providers[alias] = providers[owner]
        missing = [key for key, obj in active.items()
                   if any(providers.get(k) != v for k, v in obj.imports.items())]
        if not missing:
            return sorted(active.values(), key=lambda obj: obj.start)
        for key in missing:
            del active[key]


def share_vector(data, shoff, elf, address, *, model=False, pal=False, xa=False, edge=False):
    """Retarget one local HI/LO pair to an external view, without touching .text."""
    sections = elf["sections"]
    indices = {s["name"]: i for i, s in enumerate(sections)}
    ro = indices[".rodata"]
    locals_ = [i for i, s in enumerate(elf["symbols"]) if s["section"] == ro]
    if xa or address == 0x8010D724:
        trash, = [i for i in locals_ if elf["symbols"][i]["name"] == "trash.4"]
        if elf["symbols"][trash]["value"] != 16 or trash in referenced_symbols(elf):
            raise ValueError("Unexpected XA filename label")
        locals_.remove(trash)
    local, = locals_
    if elf["symbols"][local]["type"] != 3:
        raise ValueError("Expected a local vector section symbol")
    sym = indices[".symtab"]
    strings = sections[sym]["link"]
    names = sections[strings]["data"]
    external = struct.pack("<IIIBBH", len(names), 0, 0, 0x10, 0, 0)
    label = f"D_{address:X}" if model else f"pool_{address:X}"
    for i, suffix in ((sym, external), (strings, (label + "\0").encode("ascii"))):
        payload = sections[i]["data"] + suffix
        struct.pack_into("<II", data, shoff + 40*i + 16, len(data), len(payload))
        data.extend(payload)
    rel = indices[".rel.text"]
    start, = struct.unpack_from("<I", data, shoff + 40*rel + 16)
    kinds = []
    sites = []
    for i, (site, info) in enumerate(struct.iter_unpack("<II", sections[rel]["data"])):
        if info >> 8 == local:
            kinds.append(info & 255)
            sites.append(site)
            struct.pack_into("<I", data, start + i*8 + 4, len(elf["symbols"]) << 8 | (info & 255))
    if model:
        # Leave both original .text addends relative to the existing string.
        prefix, count, expected = {
            0x8010E170: (16, 7, [0x44, 0x4C, 0x28C, 0x290]),
            0x8010B7D4: (24, 14, [0x2B8, 0x2C0, 0x668, 0x66C]),
        }[address]
        if pal and address == 0x8010B7D4:
            expected = [0x2C4, 0x2CC, 0x674, 0x678]
        text = sections[indices[".text"]]["data"]
        if (sites != expected or kinds != [5, 6, 5, 6]
                or [struct.unpack_from("<H", text, site)[0] for site in sites] != [0, prefix, 0, 0]):
            raise ValueError(f"Unexpected table and path references at {address:#x}")
        pos, = struct.unpack_from("<I", data, shoff + 40*ro + 16)
        struct.pack_into("<II", data, shoff + 40*ro + 16, pos + prefix, count * 4)
        rel = indices[".rel.rodata"]
        pos, = struct.unpack_from("<I", data, shoff + 40*rel + 16)
        for i in range(count):
            struct.pack_into("<I", data, pos + 8*i, 4*i)
        return
    if xa or address == 0x8010D724:
        text = sections[indices[".text"]]["data"]
        if (sites != [0x38, 0x3C, 0xD4, 0xD8] or kinds != [5, 6, 5, 6]
                or [struct.unpack_from("<H", text, site)[0] for site in sites] != [0, 0, 0, 16]):
            raise ValueError("Unexpected XA filename references")
    elif edge or address == 0x8010E20C:
        text = sections[indices[".text"]]["data"]
        if (sites != [0x38, 0x3C, 0x278, 0x27C] or kinds != [5, 6, 5, 6]
                or [struct.unpack_from("<I", text, site)[0] for site in sites] !=
                [0x3C050000, 0x24A50000, 0x3C050000, 0x24A50010]):
            raise ValueError("Unexpected iEdgeValidate constants")
    elif kinds != [5, 6]:
        raise ValueError("Expected paired local vector references")
    struct.pack_into("<I", data, shoff + ro*40 + 20, 0)


def trimmed(obj):
    # Only change sh_size: the assembler's zero overrun is not owned by this unit.
    data = bytearray(obj.path.read_bytes())
    shoff, = struct.unpack_from("<I", data, 32)
    elf = read_elf(obj.path)
    sections = elf["sections"]
    index, = [i for i, s in enumerate(sections) if s["name"] == obj.section]
    struct.pack_into("<I", data, shoff + index * 40 + 20, obj.size)
    if obj.table:
        index, = [i for i, s in enumerate(sections) if s["name"] == ".rodata"]
        struct.pack_into("<I", data, shoff + index * 40 + 20, obj.table.size)
    if obj.table and obj.table.path_owner:
        label = obj.table.path_owner["symbol"]
        share_vector(data, shoff, elf, int(label.removeprefix("D_"), 16), model=True, pal=True)
    elif obj.table and obj.table.start in (0x8010E180, 0x8010B7EC):
        share_vector(data, shoff, elf, int(obj.units[0]["rdata_address"], 16), model=True)
    if obj.pool:
        share_vector(data, shoff, elf, obj.pool, xa="D_8010D734" in obj.imports, edge="D_8010E21C" in obj.imports)
    return data


INIT_CALLS = {role: row[2] for role, row in message_link.CALLS.items()}
INIT_IMPORTS = {
    **INIT_CALLS,
    "sf_init_entry_80163114": "InitFunction_0479C",
    "SYSCameraInit": "SYSCameraInit",
    "InitFunction_0F6EC": "InitFunction_0F6EC",
    "AnimateLoadingScreen": "AnimateLoadingScreen",
    "EGSAnimSimpleCreate": "EGSAnimSimpleCreate",
    "NPCDispatchInit": "NPCDispatchInit",
    "func_80168288": "VIRTUALObjInit",
    "sf3_stream_ack_identity": "AckVram",
    "InitFunction_0A790": "InitFunction_0A790",
}
INIT_ALIASES = {
    "gStaticChunkCurrent": "sf3_static_chunk_current",
    "func_8016B524": "InterfaceInit",
    "func_8016E4DC": "ShadowCreateAndLoadTexture",
    "func_80168638": "InitCasRetailTables",
    "gLevelOverlayNames": "D_8016EA68",
    "func_8016ADA8": "TargetInit",
    "D_801223B8": "gSystemTick",
    "D_801173D0": "gMultiTextures",
    "func_800C54EC": "PlasmaRun",
    "func_800142F4": "EGSDisplaySort",
    "Sf3TargetArrayRole": "mTargetTimerList",
    "Sf3TargetOwnerRole": "gLevData",
    "SpriteCreateMap": "InitSetTextureInfo_D84C",
    "Sf3LensFlareSourcesRole": "mOffsetFractions",
    "Sf3LensFlareCreateRole": "EGSMathFIXMul",
    "menuValues_80122318": "gBriefings",
    "MenuCallee_80062D10": "InterfaceSetMode",
    "D_8016EB64": "mBorderPaletteColors",
    "MenuPlasmaCallee_800C5168": "InterfaceBuildBorderPackets",
    "TitleCallee_80064664": "InterfaceSetupBorder",
    "TitleCallee_80064858": "InterfaceSetupGrid",
    "terrainLoadMode": "targetDistanceLimit",
    "initTable_80123FC0": "gDisplayInterruptPool",
    "initHalf_80121944": "gCameraID",
    "initHalf_80122234": "gHMDVertTriplets",
    "initWord_801219C8": "gPointSourceCount",
    "initWord_80121948": "gEGSMonitor",
    "initByte_8012196E": "reserveMore",
    "initByte_8012196D": "D_8012196D",
    "initWord_801219DC": "D_801219DC",
    "initWord_80121978": "sf3_point_source_head",
    "initWord_80121970": "gFlashEffect",
    "initByte_8012196C": "D_8012196C",
    "initWord_80121968": "D_80121968",
    "initWord_80121964": "D_80121964",
    "initWord_8012197C": "gTextureAnimationList",
    "initWord_801219D0": "D_801219D0",
    "InitNative_80019B6C": "InitImages",
    "InitNative_800171D8": "InitDamagePolys",
    # LoadLevFileBlock's offset labels are entries in this bank, not MAIN.
    "init_00C54": "iLevFileTextures",
    "init_00EEC": "iLevFileBriefing",
    "init_01060": "iLevFileObjectives",
    "init_01224": "iLevFileSubobjectives",
    "init_0146C": "iLevFileParameters",
    "init_015E8": "iLevFileUseStrings",
    "init_0172C": "iLevFileLockStrings",
    "init_01934": "iLevFileNpcStrings",
    "init_01CA4": "iLevFileFootSounds",
    "init_01D70": "iLevFileInitSounds",
    "init_01E74": "iLevFileSOLMSounds",
    "init_01F78": "iLevFileEOLMSounds",
    "init_0226C": "iCmnFileStringTable",
    "init_026B0": "iCmnFileWeaponTable",
    "init_01B88": "iLevFileAmbientObjectSounds",
    "init_01830": "iLevFileObjectStrings",
    "init_020E4": "iLevFileMovies",
    "init_0251C": "iCmnFileItemStringTable",
    "init_01A54": "iLevFileUseObjectSounds",
    "init_02198": "iLevFileMovieData",
    "D_8016EB04": "LoadLevFileBlock",
    "Sf3SpriteInterfaceTableRole": "D_8016EC30",
    "Sf3SpriteSetupCheckRole": "EGSTextureLoad",
    "Sf3FootEffect0": "D_8016EDA8",
    "Sf3FootEffect1": "D_8016EDAC",
    "Sf3FootEffectBuffer": "sf3_foot_fx_texture_table",
    "gLensFlareTextureFnames": "D_8016EDB0",
    "D_8012205A": "ssRadioXA",
    "D_8012205C": "ssRadioXAData",
    "D_8010F594": "gLevelNames",
    "func_801617F4": "iLevelLoadStringDatFile",
    "_SN_OVL_title2_org": "_SN_OVL_title_org",
    "D_801222D0": "D_8011F580",
    "generatorActivationList_801222DC": "generatorActivationList",
    "D_80121F80": "gbfHotboxOn",
    "D_80121F78": "initAllocLength_80121F78",
    "levelLoadHeader_801222E8": "relocHog",
    "gLevelLoadHeader": "relocHog",
    "gWorldBin_801222F4": "gWorldBin",
    "mSndHogFile": "D_80121ED4",
    "sndHeaderSuffix_8015EDE8": "D_8015EDE8",
    "sndBodySuffix_8015EDEC": "D_8015EDEC",
    "gLevelUseObjectSounds": "gObjectSoundTable",
    "gLevelObjectStrings": "gObjectStringTable",
    "gLevelLockStrings": "gLockedStringTable",
    "gLevelUseStrings": "gUseStringTable",
    "D_8012E358": "InitBytes_8012E358",
    "D_8013C328": "gStringTable",
    "initResult_8012242C": "gLevDataCollideY",
    "initObject_80122430": "gLevData",
    "InitCallee_80017C50": "EGSDisplaySetCollideXZ",
    "InitCallee_80017C60": "EGSDisplaySetCollideY",
    "InitFunction_0304C": "InitFunction_02FAC",
    "mVestMasterAnim": "mWeaponPickupDefaultData",
    "initTextureInfo_80132084": "gMapList",
    "InitGlobal_8012272C": "mShadowRequestList",
    "D_80122618": "npcGrenadeThrowerID",
    "D_80122628": "playAllClearID",
    "D_801222B0": "gLevelUniqueGameObjCount_801222B0",
    "mLevelBriefings_8012B4C0": "mLevelBriefings",
    "D_80122420": "gPlayerRadioFlag",
    "InitFunction_0DEC0": "SniperGobjInit",
    "menuDisplay": "gTextCamera",
    "D_80132B70": "gWeaponInfo",
    "func_80164624": "InitFunction_05CAC",
    "func_80166EAC": "InitFunction_08534",
    "D_80122042": "ssLinkedGobjA",
    "D_80122044": "ssLinkedGobjB",
    "func_8002DA48": "GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX",
    "D_8010D168": "mBarRGB",
    "func_8016B564": "InitFunction_0CBEC",
    "func_8016829C": "iFinishGobjInit",
    "gLevelSpecificFinishGobjInitCallback": "sf3_fog_object_event_hook",
    "D_8002E7E4": "LevelTimerEndCallback",
    "D_80091370": "SoundStartAmbientsAfterSOLM",
    "D_80121BF8": "mMissionFailedMsgFlag",
    "D_801222A8": "sf3_fog_object_event_hook",
    "D_8012237C": "gSneakFailObjID",
    "D_80122414": "sf3_level_timer_target_word",
    "D_80122438": "gUsingSndBigFire",
    "func_8005E1E4": "InterfaceStartCountdown",
    "func_8007D5FC": "npcSetLevelAlert",
    "func_8008B8D4": "DamageSetDamagedCallback",
    "func_8008B8E4": "DamageSetDestroyedCallback",
    "func_80091370": "SoundStartAmbientsAfterSOLM",
    "func_801640B0": "FinishSettingUpGameObjects",
    "InitCallee_8009B464": "InitBxv",
    "InitCallee_8016946C": "PathSetupEX_NoMoveInfo",
    "InitCallee_8003AB20": "PathGetPoint",
    "InitCallee_80017AD4": "EGSDisplayFlashlightFrame",
    "InitCallee_80017AE8": "EGSDisplayFlashlightParams",
    "InitCallee_80166BEC": "iLightRotatingFlashlightSetup",
    "D_80122398": "gNightVisionGobjID",
    "initRecords_8012B1E0": "D_8012B1E0",
    "InitNative_80016E68": "EGSDisplayInitTextureAnimation",
    # The camera constructor copies 15 x 224 and 18 x 60 bytes from MAIN.
    "D_8010F0D0": "gEGSIdentityMatrix",
    "D_8010F630": "mGameCameraParams",
    "D_80110350": "mGameCameraModeParams",
    "D_80110884": "mGameCameraModeDefinition",
    "func_800372A0": "GameCameraPushStackValue",
    "InitCallee_8016DDE0": "InitFunction_0F468",
    "sf3_helicopter_attach_rotor_role": "iObjectHelicopterAttachRotor",
    "InitCallee_801644AC": "ObjectMakeMinimumBox",
    "InitCallee_80046BCC": "ObjectMatchToRefIDByCatID",
    "InitCallee_80167E68": "iFinishVehicleSubPartInit",
    "InitGlobal_8012FB0C": "D_8012FB0C",
    "InitGlobal_8012C7D8": "D_8012FB0C",
    "gNPCNightVisionStringsGobjID": "mNPCAlertGobjID",
    "npcIndex_801225FC": "mNPCAlertGobjID",
    "npcFlag_80122620": "mNPCAlertActive",
    "InitCallee_80089C54": "NPCCombatModeCallback",
    "InitCallee_80089C64": "NPCSetDeactivateCallback",
    "cameraArenaLevel_8015EDC0": "D_8015EDC0",
    "Sf3InterfaceBuffer": "gInterface",
    "Sf3InterfaceClearRole": "EGSMiscMemset",
    # INIT object constructors use the current bank's LevelCreateGOBJ.
    # Some older names retain offsets from a different build.
    "InitCallee_8015BB50": "LevelCreateGOBJ",
    "InitFunction_031F8": "LevelCreateGOBJ",
    "sf3_level_create_gobj_role": "LevelCreateGOBJ",
    "sf3_path_setup_ex_role": "PathSetupEX",
    "sf3_path_set_position_to_point_role": "PathSetPositionToPoint",
    "sf3_is_wide_door_role": "IsWideDoor",
    "sf3_init_bxv_role": "InitBxv",
    "sf3_object_make_minimum_box_role": "ObjectMakeMinimumBox",
    "initTable_80121BFC": "InitGlobal_80121BFC",
    "initObjects_80121C00": "InitGlobal_80121C00",
    "InitCallee_8004780C": "ObjectMultiStateSetModel",
    "InitCallee_80046A18": "ObjectInvisibleMatchToRefID",
    "InitCallee_8002DA48": "GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX",
    "InitCallee_80026274": "EGSMemMalloc",
    "InitCallee_80017A80": "EGSDisplayFlashlightInit",
    "InitCallee_80047984": "ObjectBeamSetFlashlightParams",
    "InitCallee_800247A4": "EGSFrameCreate",
    "InitCallee_8002497C": "EGSFrameAddNode",
    "sf3_flashlight_init_role": "EGSDisplayFlashlightInit",
    "sf3_flashlight_params_role": "EGSDisplayFlashlightParams",
    "sf3_object_match_to_ref_id_role": "ObjectMatchToRefID",
    "sf3_create_gobj_frame_role": "GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO",
    "InitCallee_8004E24C": "TargetInitGobj",
    "InitCallee_80164824": "iObjHasPath",
    "InitCallee_80068D78": "MovementGobjInit",
    "InitCallee_8003A5F4": "PhysicsGobjBasicInit",
    "InitCallee_800923E8": "CollisionGobjBasicInit",
    "InitCallee_80164DFC": "iObjectAssociatedFireObjectModelCheck",
    "InitCallee_8015F590": "iLevelDatGetLong",
    "InitCallee_800F95CC": "MatrixNormal_0",
    "InitNative_80027AB8": "EGSHogGetBlockInfoFromHeader",
    "InitNative_800277AC": "EGSHogGetBlockByName",
    "sf3_egs_hog_get_block_by_name_role": "EGSHogGetBlockByName",
    "sf3_egs_texture_create_role": "EGSTextureCreate",
    "sf3_shadow_create_texture_role": "ShadowCreateTexture",
    "sf3_shadow_load_texture_role": "ShadowLoadTexture",
    "sf3_face_list_init_bounding_box_pool_role": "iFaceListInitBoundingBoxPool",
    "sf3_face_list_init_fake_face_pool_role": "iFaceListInitFakeFacePool",
    "Sf3InitSelectObjectRole": "CollisionGobjGetInfo",
    **{f"InitGlobal_{address}": f"D_{address}" for address in
       ("8016EE08", "8016F1F8", "8016F5E8", "8016FA08", "8016FA38")},
    "InitCallee_8006496C": "InterfaceAnimateBorder",
    "InitCallee_80064B4C": "InterfaceAnimateGrid",
    "InitCallee_800A8984": "TextRemoveWindowNow",
    "InitCallee_800129C8": "EGSDisplayDeletePoly",
    "InitGlobal_80122720": "gTextCamera",
    "D_80137C6C": "moveInfo",
    "Sf3InitNpcGlobalRole": "levelHmdBlocks",
    "initBuffer_8012D3C8": "levelHmdBlocks",
    "InitCallee_8002DF84": "LevelLoadHMD",
    "initBuffer_80116270": "gAddlLevelAnimFiles",
    "Sf3LoadHogFormatRole": "D_8015EB0C",
    "terrainHogFormat": "D_8015EC40",
    "func_80161B70": "LevelCreateGOBJ",
    "InitCallee_80161B70": "LevelCreateGOBJ",
    "func_80163E24": "InitFunction_054AC",
    "func_80041DA0": "PlayerReinit",
    "InitCallee_80169448": "PathSetupEX",
    "sf3_i_path_setup_ex_role": "iPathSetupEX",
    "Sf3InitGetPathRole": "LevelGetPathInfo",
    "Sf3InitPathInitializeRole": "MovementGobjBasicInit",
    "Sf3CameraGlobal0": "CameraGlobal0",
    "Sf3CameraBuffer2": "gCameraList",
    "Sf3CameraClearRole": "EGSMiscMemset",
    "Sf3CameraSmallClearRole": "memset",
    "D_80168AA8": "D_8016EDC8",
    "D_801706F0": "gLevelAmbientObjectSounds",
    "InitCallee_800FB5B4": "strlen",
    "InitCallee_800F42AC": "LoadImage",
    "initObjectArray_80122204": "masterAnimTMDs",
    "initObjectArray2_80122220": "masterAnims",
    "sf3_egs_mem_malloc_role": "EGSMemMalloc",
    "sf3_find_master_anim_role": "FindMasterAnim",
    "sf3_egs_anim_init_box_role": "EGSAnimInitBox",
    "sf3_egs_anim_create_hmd_cache_role": "EGSAnimCreateHMDCache",
    # BEAM initializes offset 0x48 in the same 76-byte records that
    # LevelCreateGOBJ populates. SNEAKFAIL reads the halfword at 0x4A.
    "InitGlobal_8012237C": "gSneakFailObjID",
    "InitGlobal_801222C0": "gObjectives",
    "InitGlobal_801222F0": "sneakFailObjective",
    "InitCallee_8002B608": "SysPostMessage",
    "Sf3InitLookupObjectRole": "LevelCreateGOBJ",
    "Sf3InitAllocateRole": "EGSMemMalloc",
    "Sf3InitNpcDataRole": "LevelGetGameObjectMatrix",
    "Sf3InitNpcOptionsRole": "EGSFrameSetMatrix",
    "Sf3InitNpcFinishRole": "NPCResetToPathStart",
}
LEVEL_ALIASES = {
    "MOVIE": {"gNumDecodingBuffers": "D_8014AEEC", "movieStreamBufferSectorCount": "D_8014AF04",
              "gEndOfFrameFlag": "D_8014AF1A", "movieOpenFlag": "D_8014AF10"},
    **{menu: {"MenuCallee_30C8": "iMenuDeleteSlider",
              "menuPointerTable_8014FF60": "mMenuStringTable", "menuUpdateSliderPrimitive": "InterfacePlaceQuad",
              "menuState_00B80": "gPlayerInfo", "menuPlayerActor_8012D79C": "gPlayerInfo",
              "menuState_1F44": "gPlayerInfo", "menuDisplay": "gTextCamera",
              "menuDeletePrimitive": "EGSDisplayDeletePoly", "MenuCallee_1F44": "WeaponGetNextID",
              **specific}
       for menu, specific in (("MENU", {"MenuCallee_801479A8": "iSetTargetRect"}),
                              ("MENU2", {"MenuCallee_801479A8": "iSetSelection", "menuState_8012D79C": "gPlayerInfo",
                                         "menu2CurrentMapSection": "MenuFunction_00B80"}))},
    "AFRICA1": {
        "sf3_fog_africa1_gate_word": "gSaveContinueFlag",
        "sf3_fog_africa1_actor_slot": "gPlayerInfo",
        "sf3_fog_africa1_native_call": "CASRequestAction",
    },
    "AFRICA2": {
        "africaSmokeActive": "D_801511B0", "africaTriggerCount": "D_801511AC",
        "fixedShakeOrigin": "D_801511B4", "shakeOrigin": "D_80151158", "shakeParameters": "D_80151148",
        "africaObjectInfo": "InitGlobal_80121BFC", "africaObjects": "InitGlobal_80121C00",
        "firstCamera": "gPlayerCameraF8", "secondCamera": "sf3_pause_title_display", "isMultiplayer": "gMultiPlayerFlag",
        "sf3_fog_africa2_word_a": "D_801511AC",
        "sf3_fog_africa2_word_b": "D_801511B0",
        "sf3_fog_africa2_byte": "D_801511B4",
        "sf3_fog_africa2_smoke_direction": "gExploDir",
        "sf3_fog_africa2_shake": "D_80151168",
    },
    "ARENA1": {
        **arena1_bindings.VIEWS,
        "sf3_fog_arena1_word_1188": "D_80151AD8",
        "sf3_fog_arena1_word_118C": "D_80151ADC",
        "sf3_fog_arena1_word_1190": "D_80151AE0",
        "sf3_fog_arena1_actor_slot": "gPlayerInfo",
        "sf3_fog_arena1_second_actor_slot": "gPlayer2Info",
        "sf3_fog_arena1_native_call_160E8": "EGSCameraSetReferenceAnim",
        "sf3_fog_arena1_native_call_920DC": "CollisionGobjAllowSlidingFlag",
    },
    "JUNGLE3": jungle3_bindings.VIEWS,
}


AFRICA2_INIT = {"LevelCreateGOBJ", "PathSetupEX"}
BOULDER = "SF3FOG_Africa2BoulderDispatch"
ARENA_DAMAGE = "MultiPlayerDamageRadius"


def check_mission_imports(main, *, placements=None, level_base=0x80150950):
    flag = placements["gMultiPlayerFlag"] if placements is not None else 0x80122374
    for symbol, target, owner, start, site in (
            ("D_80150998", level_base + 0x48, "gDispatchFunctions", 0x8010F0F0, (".rel.data", 112 * 4, 2)),
            (ARENA_DAMAGE, level_base + 0xD30, "DamageExplosion", 0x8008EBFC, (".rel.text", 0x194, 4))):
        if placements is not None:
            start = placements[owner]
        callers = [obj for obj in main if symbol in obj.imports]
        if (len(callers) != 1 or callers[0].exports.get(owner) != start
                or callers[0].imports[symbol] != target):
            raise ValueError(f"Invalid mission import: {symbol}")
        elf = read_elf(callers[0].path)
        relocs = [(section["name"], offset, info & 255, elf["symbols"][info >> 8]["name"])
                  for section in elf["sections"] if section["type"] == 9
                  for offset, info in struct.iter_unpack("<II", section["data"])]
        sites = [r[:3] for r in relocs if r[3] == symbol]
        if sites != [site]:
            raise ValueError(f"Incorrect mission relocation: {symbol}")
        if symbol == ARENA_DAMAGE:
            text, = [s["data"] for s in elf["sections"] if s["name"] == ".text"]
            if (callers[0].imports.get("gMultiPlayerFlag") != flag
                    or (".rel.text", 0x154, 5, "gMultiPlayerFlag") not in relocs
                    or (".rel.text", 0x158, 6, "gMultiPlayerFlag") not in relocs
                    or struct.unpack_from("<I", text, 0x160)[0] != 0x10400010):
                raise ValueError("Missing multiplayer gate on ARENA1 call")


def check_texture_inputs(init):
    setup, = [o for o in init if "SetupTextures" in o.exports]
    refs = main_roles.relocations(read_elf(setup.path))
    for name, address, sites in (
        ("gINTRFACEHog", 0x80170728, [(0x30, 5), (0x34, 6)]),
        ("D_8018B338", 0x8018B338, [(0x40, 5), (0x44, 6)]),
        ("D_8016EB7C", 0x8016EB7C, [(0x1C0, 5), (0x1C8, 6)]),
        ("func_800142F4", 0x800142F4, [(0x250, 4)]),
        ("InitProgressLines_8016FA48", 0x8016FA48, [(0x2B0, 5), (0x2B8, 6), (0x2BC, 5), (0x2C4, 6)]),
    ):
        if (setup.imports.get(name) != address
                or [(p, k) for s, p, k, n in refs if n == name and s == ".rel.text"] != sites):
            raise ValueError(f"Incorrect INIT texture reference: {name}")


def check_level_inputs(main, init, image):
    """Check the demo pointer, distinct model count and paired briefing records."""
    count = "gLevelUniqueGameObjCount_801222B0"
    slots = {"D_801223EC": (0x801223EC, 4), count: (0x801222B0, 4),
             "mLevelBriefings": (0x8012B4C0, 2 * 24)}
    if any(RUNTIME.get(k) != v for k, v in slots.items()):
        raise ValueError("Invalid level input storage")
    # Both INIT objects iterate the model list separately from all placed objects.
    models = {"gLevelGameObjCount": 0x801222B4, "gameObjectsModelInfo": 0x801222EC}
    for bank, name, address, refs in (
        (main, "JoystickProcess", 0x80050D48, {"D_801223D4": 0x801223D4, "D_801223EC": 0x801223EC}),
        (init, "LevelLoadWorldBin", 0x8015EE9C, {**models, count: 0x801222B0}),
        (init, "InitFunction_036F8", 0x80162070, {**models, "D_801222B0": 0x801222B0}),
        (init, "iLevelLoadDatFileInit", 0x8015F200, {"gBriefings": 0x80122318, "mLevelBriefings_8012B4C0": 0x8012B4C0}),
        (init, "iLevFileBriefing", 0x8015F864, {"mLevelBriefings": 0x8012B4C0}),
    ):
        users = [o for o in bank if o.exports.get(name) == address]
        if len(users) != 1 or any(users[0].imports.get(k) != v for k, v in refs.items()):
            raise ValueError(f"Invalid level input references in {name}")
    if image is not None:
        # MainLoop clears the pointer, assigns the buffer, then passes its
        # address to SysLoadData. MainLoop itself earns no link credit here.
        for pc, words in (
            (0x8002A600, (0x3C028012, 0x904223D4, 0x3C018012, 0xAC2023EC)),
            (0x8002A638, (0x3C028015, 0x2442E950, 0x3C018012, 0xAC2223EC)),
            (0x8002A654, (0x3C058012, 0x24A523EC, 0x0C00AE94, 0x24061000)),
        ):
            offset = pc - 0x8000F800
            if image[offset:offset + 16] != struct.pack("<4I", *words):
                raise ValueError("Invalid MainLoop demo producer")


def check_display_lights(main):
    """Require matching references in both the GP writer and the absolute reader."""
    slots = {"D_801221FC": (GP + 0x8C4, 1), "D_80122230": (GP + 0x8F8, 4),
             "D_80122238": (GP + 0x900, 2), "D_80124050": (0x80124050, 16)}
    pool, length = RUNTIME["gDisplayInterruptPool"]
    base, size = slots["D_80124050"]
    if (any(RUNTIME.get(k) != v for k, v in slots.items())
            or pool + length != base or base + size > RUNTIME["lightVector"][0]):
        raise ValueError("Invalid display light storage")
    for name, address in (("EGSDisplaySort", 0x800142F4), ("SortGs", 0x80011508)):
        owners = [obj for obj in main if obj.exports.get(name) == address]
        if len(owners) != 1 or any(owners[0].imports.get(k) != v[0] for k, v in slots.items()):
            raise ValueError(f"Missing display light references in {name}")


def check_fog_records(image):
    """Check the writer's limit, stride, count update and last word of each record."""
    count, word = RUNTIME["D_80122224"]
    base, size = RUNTIME["D_801240A0"]
    instructions = {
        0xFBC0: 0x3C088012, 0xFBC4: 0x8D082224, 0xFBC8: 0x3C0B8012, 0xFBCC: 0x256B40A0,
        0xFBD8: 0x2901005F, 0xFBDC: 0x1020FECA, 0xFBE0: 0x00085140, 0xFBE8: 0x016A5820,
        0xFC0C: 0x25080001, 0xFC10: 0x3C018012, 0xFC14: 0xAC282224, 0xFC18: 0xAD640000,
        0xFC3C: 0xAD68001C, 0xFC4C: 0xAD68001C,
    }
    if ((count, word, base, size) != (0x80122224, 4, 0x801240A0, 95 * 32)
            or any(image[offset:offset + 4] != struct.pack("<I", value)
                   for offset, value in instructions.items())):
        raise ValueError("Invalid fog record producer")


def check_hmd_lists(image):
    for address, count in ((0x80115FD8, 165), (0x80116270, 20)):
        names = struct.unpack_from(f"<{count + 1}I", image, address - 0x8000F800)
        if names[-1] or not all(0x8010B510 <= name < GP + 0x8A0 for name in names[:-1]):
            raise ValueError(f"Invalid LevelLoadHMD name list at {address:#x}")


INIT_FIELDS = {"D_8016FA38": {"InitProgressLines_8016FA48": 16}}


def init_runtime_symbols():
    runtime = OVERLAY_RUNTIME["INIT"]
    if runtime["D_8016FA38"] != (0x8016FA38, 5 * 24):
        raise ValueError("Invalid INIT progress line storage")
    symbols = {k: v[0] for k, v in runtime.items()}
    for owner, fields in INIT_FIELDS.items():
        symbols.update({name: symbols[owner] + offset for name, offset in fields.items()})
    return symbols


def init_imports(main, init, resident, aliases, africa2=(), arena1=(), *, playback=None, level_entries=None,
                 gp=GP, init_storage=None, boulder=0x80150998, arena_entries=arena1_bindings.ENTRIES):
    """Keep reverse edges only when all participating images close together."""
    def exports(group):
        return {name: address for obj in group for name, address in obj.exports.items()}

    requested = {name for obj in main for name in obj.imports}

    def imports(group):
        symbols = exports(group)
        return {name: symbols[owner] for name, owner in INIT_IMPORTS.items()
                if owner in symbols and (name not in INIT_CALLS or name in requested)}

    edges = imports(init)
    if exports(africa2).get(BOULDER) == boulder:
        edges["D_80150998"] = boulder
    edges.update(arena1_bindings.imports(exports(arena1), entries=arena_entries))
    while edges:
        group = closed(main, {**resident, **(playback or {}), **edges}, aliases, gp=gp)
        providers = {**resident, **exports(group)}
        providers.update({alias: providers[owner] for alias, owner in aliases.items() if owner in providers})
        runtime = init_runtime_symbols() if init_storage is None else init_storage
        linked = closed(init, {**providers, **runtime, **(level_entries or {})}, INIT_ALIASES, gp=gp)
        available = imports(linked)
        if arena1_bindings.IMPORTS.keys() & edges.keys():
            views = (arena1_bindings.fields(arena1, providers)
                     if arena1_bindings.CUE in edges or "sub_801515F4" in edges else {})
            arena = closed(arena1, {**providers, **views}, LEVEL_ALIASES["ARENA1"], gp=gp)
            available.update(arena1_bindings.imports(exports(arena), group, entries=arena_entries))
        if "D_80150998" in edges and "gDispatchFunctions" in providers:
            providers.update({k: v for k, v in exports(linked).items() if k in AFRICA2_INIT})
            mission = closed(africa2, providers, LEVEL_ALIASES["AFRICA2"], gp=gp)
            if exports(mission).get(BOULDER) == edges["D_80150998"]:
                available["D_80150998"] = edges["D_80150998"]
        if available == edges:
            return edges
        edges = available
    return {}


def check_text_storage(image):
    ranges = json.loads((ROOT / "config/main_code_exclusions.json").read_text())["ranges"]
    for name, (start, size) in TEXT_STORAGE.items():
        row, = [r for r in ranges if int(r["start"], 16) == start]
        offset = start - 0x8000F800
        if (int(row["end"], 16) != start + size or row["size"] != size
                or row["sha256"] != hashlib.sha256(bytes(size)).hexdigest()
                or (image is not None and image[offset:offset + size] != bytes(size))):
            raise ValueError(f"Incorrect text storage: {name}")


def runtime_symbols(runtime=RUNTIME, fields=RUNTIME_FIELDS):
    definitions = {k: v[0] for k, v in runtime.items()}
    for owner, views in fields.items():
        for name, delta in views.items():
            if not 0 <= delta < runtime[owner][1] or name in definitions:
                raise ValueError(f"Invalid runtime field {name}")
            definitions[name] = definitions[owner] + delta
    return definitions


LEVEL_ALIASES["MOVIE"].update(movie_card_tables.VIEWS)
for bank, allocations in standalone_link_bindings.RUNTIME.items():
    OVERLAY_RUNTIME.setdefault(bank, {}).update(allocations)
for bank, views in standalone_link_bindings.ALIASES.items():
    LEVEL_ALIASES.setdefault(bank, {}).update(views)


def check_overlay_runtime(target, base, sections, image):
    if target not in OVERLAY_RUNTIME:
        return
    end = base + max(int(s["end"], 16) for s in sections)
    for address, size in sorted(OVERLAY_RUNTIME[target].values()):
        if size <= 0 or address < end:
            raise ValueError(f"Overlapping runtime storage in {target}")
        end = address + size
        if image is not None and (end > base + len(image) or any(image[address-base:end-base])):
            raise ValueError(f"Invalid runtime storage in {target}")
    if target in ("MENU", "MENU2") and image is not None and end != base + len(image):
        raise ValueError(f"Incorrect string table extent in {target}")


def check_title_selection(image):
    """The two loader names and the two animation calls use the same byte."""
    loader = (0x93820240, 0x3C048011, 0x2484BDC0, 0x10400003, 0, 0x3C048011, 0x2484BDB4,
              0x3C058015, 0x24A50950, 0x0C00AF9B, 0x24060004)
    animate = (0x3C028012, 0x90421B78, 0, 0x14400006, 0, 0x8E05004C, 0x0C0544A5, 0x02202021,
               0x080189CA, 0x304200FF, 0x8E05004C, 0x0C054851, 0x02202021)
    for address, expected in ((0x8002C3F8 + 0x1FC, struct.pack("<11I", *loader)),
                              (0x800626C0 + 0x30, struct.pack("<13I", *animate)),
                              (0x8010BDB4, b"TITLE2.OVL\0\0TITLE.OVL\0")):
        pos = address - 0x8000F800
        if image[pos:pos + len(expected)] != expected:
            raise ValueError("Unexpected title selection")


def title_animation_import(main, bank, objects, exports):
    name, owner, target, offset = {
        "TITLE": ("AnimateTitleMode", "TitleFunction_00944", 0x80151294, 0x48),
        "TITLE2": ("AnimateAltTitleMode", "Title2Function_017F4", 0x80152144, 0x5C),
    }[bank]
    caller, = [o for o in main if name in o.imports]
    provider, = [o for o in objects if owner in o.exports]
    if (caller.exports.get("iAnimateTitle") != 0x800626C0 or caller.imports[name] != target
            or provider.section != ".text" or provider.exports[owner] != target or exports.get(owner) != target
            or not any(r["file"] == f"BIN/{bank}.OVL" and r.get("function") == owner
                       and r["address"] == target for r in provider.units)):
        raise ValueError(f"Incorrect title animation provider for {bank}")
    elf = read_elf(caller.path)
    calls = [(s["name"], pos, info & 255) for s in elf["sections"] if s["type"] == 9
             for pos, info in struct.iter_unpack("<II", s["data"])
             if elf["symbols"][info >> 8]["name"] == name]
    if calls != [(".rel.text", offset, 4)]:
        raise ValueError(f"Unexpected animation call to {bank}")
    return {name: exports[owner]}


def playback_imports(main, movie, *, callers=None, movie_base=0x80146950):
    """Constrain only the direct playback calls, never export MOVIE to other banks."""
    edges = {}
    for name, target, caller, start, offset in (
            ("MovieClose", 0x80147CE0, "SysStopMovie", 0x8002C930, 0x98),
            ("MoviePlayNextFrame", 0x80147960, "EGSDisplayDraw", 0x800152AC, 0xF0),
            ("MovieOpen", 0x80147660, "iSysStartMovie", 0x8002CC50, 0xEC),
            ("MovieSetStreamBufferNumSectors", 0x80147650, "iSysStartMovie", 0x8002CC50, 0x28),
            ("MovieSetDoubleDecodeBuffers", 0x8014762C, "iSysStartMovie", 0x8002CC50, 0x30)):
        if callers is not None:
            start = callers[caller]
        target = movie_base + (target - 0x80146950)
        users = [o for o in main if name in o.imports]
        owners = [o for o in movie if name in o.exports]
        if (len(users) != 1 or users[0].exports.get(caller) != start or users[0].imports[name] != target
                or len(owners) != 1 or owners[0].section != ".text" or owners[0].exports[name] != target
                or not any(u["file"] == "BIN/MOVIE.OVL" and u.get("function") == name
                           and u["address"] == target for u in owners[0].units)):
            raise ValueError(f"Invalid MAIN playback import: {name}")
        elf = read_elf(users[0].path)
        sites = [(s["name"], pos, info & 255) for s in elf["sections"] if s["type"] == 9
                 for pos, info in struct.iter_unpack("<II", s["data"])
                 if elf["symbols"][info >> 8]["name"] == name]
        if sites != [(".rel.text", start - users[0].start + offset, 4)]:
            raise ValueError(f"Incorrect playback call relocation: {name}")
        edges[name] = owners[0].exports[name]
    return edges


def check_playback_exports(playback, exports):
    for name, target in playback.items():
        if exports.get(name) != target:
            raise ValueError(f"MAIN import missing from final MOVIE link: {name}")


def loop_imports(main, bank, objects, exports, *, pal_cache=None, loop_start=0x80029FB8):
    """Expose only final bank entries used by the resident state machine."""
    calls = {
        "TITLE": (("TitleFunction_061D4", 0x80156B24, (0x448,)),),
        "TITLE2": (("Title2OptionsChanged_6688", 0x80156FD8, (0x140,)),
                   ("Title2Function_09680", 0x80159FD0, (0x154, 0x164)),
                   ("Title2Function_09498", 0x80159DE8, (0x438,))),
        "MENU": (("MenuExecute", 0x8014F51C, (0x480,)),),
        "MENU2": (("MenuExecute", 0x8014F07C, (0x470,)),),
    }
    fields = {
        "MOVIE": {"D_8014AF10": ("gMovieOpenFlag", 0x8014AF10, (0x2D0,))},
        "INIT": {"gLoadingString": ("D_8016EB74", 0x8016EB74, (0x5F4, 0x62C, 0x704)),
                 "D_8016FEE0": ("D_8016FEE0", 0x8016FEE0, (0x6DC,))},
    }
    if bank not in calls and bank not in fields:
        return {}
    loop, = [o for o in main if o.exports.get("MainLoop") == loop_start]
    shift = 0
    if pal_cache is not None:
        # MENU gains another 12 bytes after MenuExecute. TITLE2 ends 32 bytes earlier.
        shift = pal_cache - 0x80146950 + {"MENU": 60, "TITLE2": -32, "INIT": -32}.get(bank, 0)

    def site(pos):
        return pos + 12 if pal_cache is not None and pos >= 0x2D0 else pos

    imports = {}
    for owner, address, sites in calls.get(bank, ()):
        role = f"sf_func_{address:X}"
        address += shift
        message_link.require(loop, role, address, [(site(pos), 4) for pos in sites])
        message_link.entry(objects, owner, address, bank)
        if exports.get(owner) != address:
            raise ValueError(f"Missing {bank} state entry: {owner}")
        imports[role] = exports[owner]
    for role, (owner, address, sites) in fields.get(bank, {}).items():
        address += shift
        message_link.require(loop, role, address, [(site(pos) + i * 4, 5 + i) for pos in sites for i in range(2)])
        if exports.get(owner) != address:
            raise ValueError(f"Missing {bank} state field: {owner}")
        imports[role] = exports[owner]
    return imports


def controller_import(main, movie, *, start=0x80021FF4, movie_base=0x80146950):
    callers = [obj for obj in main if "MemCardInit" in obj.imports]
    if (len(callers) != 1 or callers[0].exports.get("EGSDeviceControllerInit") != start
            or callers[0].imports["MemCardInit"] != movie_base + 0x18C0 or movie.get("MemCardInit") != movie_base + 0x18C0):
        raise ValueError("Invalid MAIN controller to MOVIE dependency")
    return {"MemCardInit": movie["MemCardInit"]}


def load_boundaries(layout, images, original=None):
    """Link address and size roles, not the objects occupying those addresses."""
    scope = json.loads((ROOT / "config/overlay_code_scope.json").read_text())["overlays"]
    excluded = json.loads((ROOT / "config/main_data_scope.json").read_text())["excluded"]
    bss, = [r for r in excluded if r["start"] == "0x801221D8"]
    region, = [r for r in excluded if r["start"] == bss["end"]]
    cache = int(bss["end"], 16)
    sizes, bases = {}, {}
    for row in scope:
        file, name = row["file"], row["name"]
        entry = layout["files"][file]
        sizes[name] = row["size"]
        bases[name] = int(entry["load_address"], 16)
        if (row["sha256"] != entry["sha256"] or (images is not None and
                (len(images[file]) != sizes[name] or hashlib.sha256(images[file]).hexdigest() != row["sha256"]))):
            raise ValueError(f"Incorrect overlay extent: {name}")
    title = bases["TITLE"]
    heap = title + sizes["TITLE2"]
    end = heap + sizes["INIT"]
    hud, = [r for r in excluded if r["start"] == region["end"]]
    effects, = [r for r in excluded if r["start"] == hud["end"]]
    xload, = [r for r in excluded if r["start"] == effects["end"]]
    for entry, count, names, data, tail in ((hud, 97, 0x19C, 0x5D8, 4), (effects, 118, 0x1F0, 0x750, 0),
                                            (xload, 8, 0x38, 0x8C, 124)):
        start = int(entry["start"], 16)
        length = int(entry["end"], 16) - start
        if length != entry["size"]:
            raise ValueError("Invalid texture archive extent")
        if original is not None:
            offset = start - 0x8000F800
            archive = original[offset:offset + length]
            if (hashlib.sha256(archive).hexdigest() != entry["sha256"]
                    or struct.unpack_from("<4I", archive, 4) != (count, 20, names, data)
                    or data + struct.unpack_from("<I", archive, 20 + count * 4)[0] + tail != length):
                raise ValueError("Invalid texture archive boundary")
    if (any(bases[n] != cache or cache + sizes[n] > title for n in ("MENU", "MENU2", "MOVIE"))
            or title != bases["TITLE2"] or title - cache != 0xA000 or sizes["TITLE"] > sizes["TITLE2"]
            or heap != bases["INIT"] or end != int(region["end"], 16)):
        raise ValueError("Inconsistent overlay load boundaries")
    return {
        "snClearStart": (int(bss["start"], 16), "D_801221D4 + 4"),
        "snCtors": (int(bss["start"], 16), "ADDR(.ctors)"),
        "snCtorCount": (0, "SIZEOF(.ctors) / 4"),
        "D_8014E950": (cache + 0x8000, "sf3_stream_texture_cache_base + 0x8000"),
        "sf3_stream_texture_cache_base": (cache, f"{bss['start']} + {cache - int(bss['start'], 16):#x}"),
        "sf3_stall_selected_texture_cache": (cache, "sf3_stream_texture_cache_base"),
        "_SN_OVL_title_org": (title, "sf3_stream_texture_cache_base + 0xA000"),
        "sf_sys_alt_title_org_80150950": (title, "_SN_OVL_title_org"),
        "sf3_texture_cache_stream_size": (title - cache, "_SN_OVL_title_org - sf3_stream_texture_cache_base"),
        "sf_sys_title_overlay_end_80159188": (title + sizes["TITLE"], f"_SN_OVL_title_org + {sizes['TITLE']:#x}"),
        "sf3_heap_origin": (heap, f"_SN_OVL_title_org + {sizes['TITLE2']:#x}"),
        "gINTRFACEHog": (end, f"sf3_heap_origin + {sizes['INIT']:#x}"),
        "D_8018B338": (int(effects["start"], 16), f"gINTRFACEHog + {hud['size']:#x}"),
        "sf_hog_base_801AB4A0": (int(xload["start"], 16), f"D_8018B338 + {effects['size']:#x}"),
        "sf3_init_overlay_size": (sizes["INIT"], "gINTRFACEHog - sf3_heap_origin"),
    }


def title_storage(resident):
    end = resident["sf_sys_title_overlay_end_80159188"]
    for address, size in sorted(standalone_link_bindings.TITLE_RUNTIME_TAIL.values()):
        if size <= 0 or address < end or address + size > resident["sf3_heap_origin"]:
            raise ValueError("Invalid shared TITLE runtime extent")
        end = address + size
    return {**OVERLAY_RUNTIME["TITLE"], **standalone_link_bindings.TITLE_RUNTIME_TAIL}


def link(target, objects, resident, image, base, boundaries=None, *, gp=GP, module_storage=None,
         regional_layout=None, pools=POOLS, regional_fragments=()):
    if target == "JUNGLE3":
        jungle3_bindings.check(objects)
    runtime = RUNTIME if target == "MAIN" else OVERLAY_RUNTIME.get(target, {})
    if target == "TITLE":
        runtime = title_storage(resident)
    if module_storage is not None:
        if not target.startswith("BNR_") or gp != base or runtime:
            raise ValueError("Invalid module storage domain")
        runtime = module_storage
    fields = RUNTIME_FIELDS if target == "MAIN" else {}
    aliases = {**ALIASES, **main_views(objects)} if target == "MAIN" else LEVEL_ALIASES.get(target, {})
    if target == "INIT":
        aliases = INIT_ALIASES
        fields = INIT_FIELDS
    if regional_layout is not None:
        if not target.startswith("pal-") or module_storage is not None:
            raise ValueError("Invalid regional link domain")
        runtime, fields, aliases = regional_layout
    definitions = runtime_symbols(runtime, fields) if target == "MAIN" or regional_layout is not None else {
        k: v[0] for k, v in runtime.items()}
    if target == "INIT":
        definitions = init_runtime_symbols()
    if target == "ARENA1" or (regional_layout is not None and target.endswith("_ARENA1")):
        fields = arena1_bindings.FIELDS
        definitions.update(arena1_bindings.fields(objects, resident))
    if target == "MOVIE":
        fields = {"movieCardEvents": movie_card_tables.FIELDS}
        definitions.update(movie_card_tables.fields(runtime))
    if target == "TITLE2":
        fields = standalone_link_bindings.TITLE2_FIELDS
        definitions.update(standalone_link_bindings.title2_fields(runtime))
        aliases = {**aliases, **title_leave.mode_callbacks(objects)}
    if target == "TITLE":
        fields = title_save_fields.corners(target, objects, runtime)
    if target in ("MENU", "MENU2"):
        fields = standalone_link_bindings.menu_fields(target, runtime)
        aliases = {**aliases, **title_leave.mode_callbacks(objects, target)}
    if target in ("TITLE", "TITLE2"):
        standalone_link_bindings.check_queries(target, objects)
        fields = {**fields, **standalone_link_bindings.title_fields(runtime, target),
                  **standalone_link_bindings.query_text_fields(target, runtime)}
    if target in ("MENU", "MENU2", "TITLE", "TITLE2"):
        for owner, parts in fields.items():
            definitions.update({n: runtime[owner][0] + offset for n, offset in parts.items()})
    if boundaries:
        definitions.update({name: value for name, (value, _) in boundaries.items()})
    providers = {**resident, **definitions}
    group = closed(objects, providers, aliases, gp=gp)
    # INIT literals are selected before solving the two-image callback cycle.
    fragments = [part for part in regional_fragments if any(
        o.start == part.start and o.size == part.size and o.section == ".rodata" for o in group)]
    if target in standalone_rodata.TABLES:
        inputs, fragments = standalone_rodata.prepare(target, objects)
    else:
        inputs = objects if target == "INIT" else overlay_literals.independent_leaves(target, objects, group)
    if target in ("TITLE", "TITLE2"):
        title_card_start.check_pointers(target, objects)
        inputs = title_leave.prepare(target, objects, inputs, runtime)
        if target == "TITLE2":
            title2_names.check(objects)
    if inputs is not objects:
        group = closed(inputs, providers, aliases, gp=gp)
    if target == "INIT":
        setup, = [o for o in objects if "SetupTextures" in o.exports]
        if setup not in group:
            available = {**providers, **{n: a for o in group for n, a in o.exports.items()}}
            missing = [n for n, a in setup.imports.items() if available.get(aliases.get(n, n)) != a]
            raise ValueError(f"Unlinked INIT texture providers: {missing}")
    if target in standalone_rodata.TABLES and len(group) != len(inputs):
        raise ValueError(f"Incomplete {target} link: {[hex(o.start) for o in inputs if o not in group]}")
    if target in ("MENU", "MENU2"):
        standalone_link_bindings.check_selection(target, group)
    if target == "MAIN":
        cas_link.check_group(group)
    if not group:
        return set(), {}
    folder = BUILD / target
    folder.mkdir(parents=True, exist_ok=True)
    script = folder / "combined.ld"
    output = folder / "combined.elf"
    # MIPS ld --just-symbols can rebase section-relative imports to zero.
    # Import only the symbols consumed here. Check reverse edges against the final INIT link.
    used = {name for obj in group for name in obj.imports if name in resident}
    used.update(owner for owner in aliases.values() if owner in resident)
    used.update(owner for owner in fields if owner in resident)
    lines = [f"{name} = {resident[name]:#x};" for name in sorted(used)]
    if not any("_gp" in obj.exports for obj in group):
        lines.append(f"_gp = {gp:#x};")
    lines.append("SECTIONS {")
    placements = []
    for obj in group:
        path = folder / f"u{obj.start:X}.o"
        path.write_bytes(trimmed(obj))
        placements.append((obj.start, obj.size, path, obj.section, obj.units))
        if obj.table:
            placements.append((obj.table.start, obj.table.size, path, ".rodata", []))
        if obj.pool:
            owner, delta, _ = pools[obj.pool]
            lines.append(f"pool_{obj.pool:X} = {owner} + {delta};")
        for field, (owner, delta) in (obj.module_fields or {}).items():
            if ((not target.startswith("BNR_") and not (regional_layout is not None and target.endswith("_MENU")))
                    or owner not in obj.exports
                    or obj.exports.get(field) != obj.exports[owner] + delta):
                raise ValueError("Invalid local module data field")
            lines.append(f"{field} = {owner} + {delta};")
        for owner in obj.exports.keys() & DATA_FIELDS.keys():
            for name, delta in DATA_FIELDS[owner].items():
                if regional_layout is not None and name == "snConstructed":
                    delta += 32  # PAL COUNTER precedes SNMAIN within CD_read_dma_mode.
                lines.append(f"{name} = {owner} + {delta};")
        definitions.update(obj.exports)
    end = 0
    for start, size, path, section, _ in sorted(placements):
        if start < end:
            raise ValueError(f"Overlapping link inputs at {start:#x}")
        end = start + size
        lines.append(f".u{start:X} {start:#x} : SUBALIGN(1) "
                     f"{{ {path.relative_to(ROOT).as_posix()}({section}) }}")
    if "mTitleModeTable" in definitions:
        bank = target.split("_")[-1] if regional_layout is not None else target
        shift = 0 if regional_layout is None else base - 0x80150950 - (32 if bank == "TITLE2" else 0)
        lines.append(title_leave.assignment(bank, definitions, shift=shift))
    for name, (address, size) in runtime.items():
        lines.append(f".bss.{name} {address:#x} (NOLOAD) : {{ {name} = .; . += {size}; }}")
    for owner, views in fields.items():
        lines.extend(f"{name} = {owner} + {delta};" for name, delta in views.items())
    for alias, owner in aliases.items():
        if owner in definitions or owner in resident:
            lines.append(f"{alias} = {owner};")
            definitions[alias] = definitions[owner] if owner in definitions else resident[owner]
    if target == "MAIN" or (regional_layout is not None and boundaries and "snCtors" in boundaries):
        lines.append(".ctors (D_801221D4 + 4) : { *(.ctors) }")
    lines.append("/DISCARD/ : { *(.reginfo .MIPS.abiflags .pdr .comment .gnu.attributes) }\n}")
    for name, (value, expr) in (boundaries or {}).items():
        lines.append(f"{name} = ABSOLUTE({expr});")
        lines.append(f'ASSERT({name} == {value:#x}, "Invalid {name}")')
    script.write_text("\n".join(lines) + "\n", encoding="ascii")
    command = ["mipsel-linux-gnu-ld", "-T", script.relative_to(ROOT).as_posix(),
               "-o", output.relative_to(ROOT).as_posix()]
    linux_run(command)
    result = read_elf(output)
    sections = {s["address"]: s for s in result["sections"] if s["flags"] & 2 and s["size"]}
    for name, (address, size) in runtime.items():
        bss = sections.pop(address)
        if (bss["type"], bss["size"], bss["flags"]) != (8, size, 3):
            raise ValueError(f"Incorrect BSS allocation: {name}")
    if set(sections) != {p[0] for p in placements}:
        raise ValueError(f"Unexpected sections in {target}")
    symbols = {s["name"]: s["value"] for s in result["symbols"] if s["binding"]}
    if boundaries and not boundaries.keys() <= {s["name"] for s in result["symbols"] if s["section"] == 0xFFF1}:
        raise ValueError("Missing absolute load boundary")
    if (symbols.get("_gp") != gp or any(symbols.get(k) != v for k, v in definitions.items())
            or any(symbols.get(k) != resident[k] for k in used)):
        raise ValueError(f"Incorrect symbol placement in {target}")
    names = set()
    for start, size, path, section, units in placements:
        part = sections[start]
        if (part["size"] != size or part["type"] != 1
                or section == ".rodata" and part["flags"] != 2):
            raise ValueError(f"Invalid combined placement: {path}")
        if image is not None and part["data"] != image[start-base:start-base+size]:
            raise ValueError(f"Combined section differs from retail: {path}")
        for unit in units:
            offset = unit["address"] - start
            payload = part["data"][offset:offset + unit["size"]]
            if hashlib.sha256(payload).hexdigest() != unit["target_sha256"]:
                raise ValueError(f"Combined link mismatch: {unit['name']}")
            names.add(unit["name"])
    names.update(complete_tables([obj.table for obj in group if obj.table] + fragments, sections,
                                 regional=regional_layout is not None))
    for obj in group:
        if obj.pool:
            length = pools[obj.pool][2]
            owner, = [s for a, s in sections.items() if a <= obj.pool and obj.pool + length <= a + s["size"]]
            delta = obj.pool - owner["address"]
            if (symbols[f"pool_{obj.pool:X}"] != obj.pool
                    or hashlib.sha256(owner["data"][delta:delta + length]).hexdigest() != obj.units[0]["rdata_sha256"]):
                raise ValueError(f"Invalid shared constant: {obj.path}")
    print(f"{target}: linked {len(group)}/{len(inputs)} candidates, {len(names)} units")
    return names, {name: symbols[name] for name in definitions}


def build(matches, keys, data, overlays, overlay_root, original=None, images=None):
    check_text_storage(original)
    if original is not None:
        check_hmd_lists(original)
        check_fog_records(original)
        check_title_selection(original)
    layout = json.loads(match_overlay_data.MANIFEST.read_text())
    bases = {file: int(row["load_address"], 16) for file, row in layout["files"].items()
             if file.endswith(".OVL")}
    parts = {part["unit"]: row["name"] for row in layout["objects"]
             for part in match_overlay_data.parts_of(row)}
    grouped = defaultdict(lambda: defaultdict(list))
    for row in matches:
        if not row["source_path"].startswith("src/"):
            continue
        root = match_sdk.BUILD / "source" if row.get("sdk") else match_shared.BUILD
        address = int(row["address"], 16)
        path = root / source_units.stem(row) / "module.o"
        grouped["MAIN"][path].append(dict(row, address=address, kind="code", function=row["name"],
                                         name="core/" + keys[row["name"], address]))
    for row in data:
        if row["recovered"] and "address" in row and "sdk_tag" not in row:
            path = match_data.BUILD / Path(row["source_path"]).stem / "module.o"
            grouped["MAIN"][path].append(row)
    for row in overlays:
        file = row["file"]
        if file not in bases or not row["recovered"] or not row["source_path"].startswith("src/"):
            continue
        if row["kind"] == "data":
            name = parts[row["object"]]
            path = match_overlay_data.BUILD / name / (name + ".o")
        else:
            root = ROOT / "local/build/overlay_sdk_source" if row.get("sdk") else overlay_root(row)
            path = root / source_units.stem(row) / "module.o"
        grouped[file][path].append(dict(row, address=bases[file] + row["offset"]))

    def inputs(file):
        return [obj for path, rows in grouped[file].items() if (obj := candidate(path, rows, data))]

    sdk, interface, replay = sdk_inputs(matches, keys, data, original)
    packed, packed_interface = cas_link.private_inputs(original, BUILD / "private")
    interface.update(packed_interface)
    init_file, = [file for file in bases if Path(file).stem == "INIT"]
    init = inputs(init_file)
    main = main_roles.qualify(inputs("MAIN") + sdk, BUILD / "roles")
    check_display_lights(main)
    main = pickup_link.qualify(main, RUNTIME, BUILD / "roles")
    main = cas_link.qualify(main, RUNTIME, BUILD / "roles")
    main.extend(packed)
    init = main_roles.qualify(init, BUILD / "roles", init=True)
    init = init_player_bindings.qualify(init, main, RUNTIME, BUILD / "roles")
    check_level_inputs(main, init, original)
    check_texture_inputs(init)
    title_card_start.check_state(main, original)
    boundaries = load_boundaries(layout, images, original)
    movie_objects = inputs("BIN/MOVIE.OVL")
    playback = playback_imports(main, movie_objects)
    providers = {**interface, **runtime_symbols(), **{k: v for k, (v, _) in boundaries.items()}}
    possible = {**providers, **{k: v for obj in main for k, v in obj.exports.items()}, **init_runtime_symbols()}
    possible.update({k: possible[v] for k, v in {**ALIASES, **main_views(main)}.items() if v in possible})

    missions = {Path(file).stem: inputs(file) for file in bases if Path(file).stem in level_entry_link.BANKS}
    entries = level_entry_link.candidates(init, missions)
    level_callbacks = dict(entries.values())
    init = overlay_literals.independent_leaves("INIT", init, closed(init, {**possible, **level_callbacks}, INIT_ALIASES))
    # These calls are cyclic. Admit only the actual bank's candidate
    # exports and require them again after each final link below.
    save = {"TITLE": ("sf3_save_screen_default", "TitleSaveScreen"),
            "TITLE2": ("sf3_save_screen_selected", "Title2Function_09680")}
    # INIT calls EGSDisplaySort, whose state-4 branch needs the shared packet
    # slot. Require both allocations now and both final title producers below.
    slot = standalone_link_bindings.TITLE_RUNTIME_TAIL["mData"]
    if slot != OVERLAY_RUNTIME["TITLE2"]["mData"] or slot != (title_card_start.PACKET_SLOT, 4):
        raise ValueError("Inconsistent title packet slots")
    save_refs = {"irPacketBase": slot[0]}
    for bank, (role, target) in save.items():
        caller, = [o for o in main if role in o.imports]
        candidates = inputs(f"BIN/{bank}.OVL")
        address = {"TITLE": 0x80156D78, "TITLE2": 0x80159FD0}[bank]
        owner = message_link.entry(candidates, target, address, bank)
        if (caller.exports.get("SysSaveScreen") != 0x8002C764
                or caller.imports[role] != owner.exports[target] or owner.section != ".text"
                or owner.start != owner.exports[target]):
            raise ValueError(f"Incorrect save-screen call into {bank}")
        save_refs[role] = owner.exports[target]
        save_refs.update(title_animation_import(main, bank, candidates,
                                                {k: v for o in candidates for k, v in o.exports.items()}))
    message_link.check(main, init)
    check_mission_imports(main)
    arena1_bindings.check_main(main)
    arena1_bindings.check(missions["ARENA1"], RUNTIME)
    reverse = init_imports(main, init, providers, {**ALIASES, **main_views(main)},
                           missions["AFRICA2"], missions["ARENA1"], playback={**playback, **save_refs}, level_entries=level_callbacks)
    reverse.update(save_refs)
    reverse.update(playback)
    names, resident = link("MAIN", main, {**interface, **reverse}, original, 0x80010000 - 2048, boundaries)
    required = set(SDK_REFERENCES).union(SDK_CALLS, *SDK_CALLS.values(), PADIF_DATA, PADIF_CALLS)
    required.update(CDREAD_DATA, CDREAD_CALLS, {"CdRead", "CdReadSync"})
    required.update(GPU_DATA, GPU_CALLS, {"ResetGraph", "D_8010E518", "jtbl_8011A898"})
    for _, tables in SDK_REFERENCES.values():
        required.update(tables)
    if not required <= (resident.keys() | interface.keys()):
        raise ValueError("Missing linked SDK provider")
    first_main = names.copy()
    names.update(replay)
    resident.update(interface)
    movie = {}
    title_card = {}
    title_playback = {}
    mission_exports = {}
    loop = {}
    title = {}
    init_exports = {}
    for file in sorted(bases, key=lambda key: (key != init_file, key != "BIN/MOVIE.OVL")):
        base = bases[file]
        image = images[file] if images is not None else None
        check_overlay_runtime(Path(file).stem, base, layout["files"][file]["sections"], image)
        bank = Path(file).stem
        if bank == "MOVIE":
            objects = movie_objects
        elif bank == "INIT":
            objects = init
        else:
            objects = missions[bank] if bank in missions else inputs(file)
        imports = {**resident, **level_callbacks} if bank == "INIT" else resident
        if bank in ("TITLE", "TITLE2"):
            objects = title_card_start.qualify(bank, objects, title_card)
            imports = {**resident, **title_card}
            if bank == "TITLE":
                objects = main_roles.qualify(objects, BUILD / "roles", title=True)
                imports.update(title_card_start.playback(objects, title_playback))
        if bank == "AFRICA2":
            imports = {**resident, **{k: v for k, v in init_exports.items() if k in AFRICA2_INIT}}
        if file == "BIN/MOVIE.OVL":
            cards, local, card_replay = movie_card_inputs(overlays, base, image is not None)
            members, extra, spans, wrappers = movie_card_members(overlays, base, image is not None, resident)
            press, decoder, press_data, press_spans = movie_press_link.inputs(objects, base, image, resident, overlays)
            card_exports = {name: addr for card in cards for name, addr in card.exports.items()}
            events, callbacks, event_spans = movie_card_events.inputs(
                overlays, base, image, {**resident, **card_exports}, objects)
            objects.extend(cards + members + press + events)
            imports = {**resident, **local, **extra}
            if image is None:
                imports.update(decoder)
                imports.update(callbacks)
            names.update(card_replay | spans | event_spans | press_spans)
        linked, exports = link(Path(file).stem, objects, imports, image, base)
        if file == "BIN/MOVIE.OVL":
            if (any(exports.get(k) != v for k, v in press_data.exports.items())
                    or image is not None and any(exports.get(k) != v for k, v in decoder.items())):
                raise ValueError("Missing MOVIE decoder provider")
            if any(exports.get(k) != v for k, v in wrappers.items()):
                raise ValueError("Missing MOVIE memory card wrapper")
            if exports.get("D_80146A00") != 0x80146A00 or exports.get("D_80146B94") != 0x80146B94:
                raise ValueError("Missing MOVIE read-only dispatch tables")
            if image is not None and any(exports.get(k) != v for k, v in callbacks.items()):
                raise ValueError("Missing MOVIE card event provider")
            check_playback_exports(playback, exports)
            movie = controller_import(main, {**extra, **exports})
            title_card = title_card_start.services({**callbacks, **exports} if image is None else exports)
            title_playback = exports
        if bank in ("TITLE", "TITLE2"):
            title_card_start.check_packet_owner(bank, exports)
            title.update(title_animation_import(main, bank, objects, exports))
            role, target = save[bank]
            if exports.get(target) != save_refs[role]:
                raise ValueError("Missing final title save-screen export")
        loop.update(loop_imports(main, bank, objects, exports))
        if bank in missions:
            mission_exports[bank] = exports
        if file == init_file:
            if any(exports.get(INIT_IMPORTS[k]) != v for k, v in reverse.items() if k in INIT_IMPORTS):
                raise ValueError("MAIN import missing from final INIT link")
            init_exports = exports
        if bank == "AFRICA2" and "D_80150998" in reverse and exports.get(BOULDER) != reverse["D_80150998"]:
            raise ValueError("MAIN import missing from final AFRICA2 link")
        if bank == "ARENA1":
            arena1_bindings.verify_final(reverse, exports)
        names.update(linked)
    if (level_entry_link.imports(entries, mission_exports) != level_callbacks
            or init_exports.get("D_8015E9C0") != 0x8015E9C0):
        raise ValueError("INIT level callback table missing or using an unlinked bank")
    # Other overlays see only the first resident closure, never MOVIE's exports.
    if set(title) != {"AnimateTitleMode", "AnimateAltTitleMode"}:
        raise ValueError("Both title animation providers are required")
    final, exports = link("MAIN", main, {**interface, **reverse, **movie, **title, **loop},
                          original, 0x80010000 - 2048, boundaries)
    message_link.verify_final(exports, init_exports)
    if (exports.get("EGSDeviceControllerInit") != 0x80021FF4
            or any(exports.get(k) != v for k, v in resident.items() if k not in interface)):
        raise ValueError("Final MAIN link lost resident providers")
    if not first_main <= final or not {"core/SysPostMessage", "core/SysSaveScreen",
            "core/main", "core/MainLoop", "main_data/rdata/jtbl_8010B7EC",
            "main_data/data/gDispatchFunctions", "main_data/data/gameSysTable"} <= final:
        raise ValueError("Incomplete final MAIN dispatch units")
    if not {"core/__SN_ENTRY_POINT", "core/__main"} <= (final if original is not None else replay):
        raise ValueError("Missing SDK startup link")
    names.update(final)
    if (not {"core/SysInit", "core/iSndRegisterXA", "overlay/INIT/InitFunction_0479C",
             "overlay/INIT/InitCasRetailTables"} <= names
            or any(exports.get(name) != obj.start for obj in packed for name in obj.exports)):
        raise ValueError("Incomplete INIT startup or private CAS/XA providers")
    for symbol, (start, _, module, _, _) in sdk_tags.TAGS.items():
        if (f"main_data/sdk/{module}" not in names or f"core/{symbol}" not in names
                or (exports if original is not None else interface).get(symbol) != start + 8):
            raise ValueError(f"Signature lost SDK provider: {symbol}")
    from link_bnr import link_modules
    names.update(link_modules(images, ROOT / "local/build", resident, init_exports))
    return names


def verify_completion(report, names):
    units = report["units"]
    if {u["name"] for u in units if u["metadata"].get("complete")} != names:
        raise ValueError("Completion flags differ from combined links")

    def check(row, members):
        values = row["measures"]
        if values.get("complete_units", 0) != len(members):
            raise ValueError("Incorrect linked unit count")
        for kind in ("code", "data"):
            size = sum(int(u["measures"].get("total_" + kind, 0)) for u in members)
            total = int(values.get("total_" + kind, 0))
            if (int(values.get("complete_" + kind, 0)) != size
                    or size > int(values.get("matched_" + kind, 0))
                    or total and abs(values.get("complete_" + kind + "_percent", 0)
                                     - 100 * size / total) > 0.0001):
                raise ValueError(f"Invalid linked {kind} measures")

    complete = [u for u in units if u["name"] in names]
    check(report, complete)
    for category in report["categories"]:
        check(category, [u for u in complete if category["id"] in u["metadata"]["progress_categories"]])
    for unit in units:
        check(unit, [unit] if unit["name"] in names else [])
