/* SF3 unit: sound_start_system | SysSoundStartSystem */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* SysSoundStartSystem: SYPHON.MAP name by position (before iSndRegisterXA) with the same SF2 references; SF3 also calls snd_SetXAPlayPad (0x800FC2CC) and clears mStereoModeFlag. */

/* SysSoundStartSystem: SYPHON.MAP name by position (between DamageGasCloud's module and iSndRegisterXA) with the same
 * SF2 references (snd_StartSoundSystem, snd_MIDIFunctionsNeeded, snd_AMEFunctionsNeeded, snd_XAFunctionsNeeded,
 * mXAScenesCDLoc, mXADisc, mXAScenes, mXATrash); SF3 also calls snd_SetXAPlayPad (0x800FC2CC) and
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
extern void snd_SetXAPlayPad(int32_t mode);

void SysSoundStartSystem(void)
{
    snd_StartSoundSystem(0);
    snd_MIDIFunctionsNeeded();
    snd_AMEFunctionsNeeded();
    snd_XAFunctionsNeeded();
    snd_SetXAPlayPad(4);
    mXAScenesCDLoc = -1;
    mXADisc = -1;
    mXAScenes = 0;
    mXATrash = 0;
    mStereoModeFlag = 0;
}
/* SF3 unit: sound_register_xa | iSndRegisterXA */
#include "sf3/recovered.h"

/* iSndRegisterXA: SYPHON.MAP name by position (between SysSoundStartSystem and SysSoundSetStereoFlag) with the same SF2 references; .rdata at 0x8010D724 holds the SCENES format string and the TRASH.XA name (static const union copied into the name buffer, word-aligned). */

/* iSndRegisterXA: SYPHON.MAP name by position (between SysSoundStartSystem and SysSoundSetStereoFlag) with the same SF2
 * references (gCurrentDisc, mXADisc, sprintf, gMultiPlayerFlag, mXAScenesCDLoc, EGSFileSearchCD, snd_CDPosToLong,
 * gXAScenes1/gXAScenes2, mXAScenes, mXATrash, gXATrash, snd_RegisterXABlockWithLoc). Registers the disc's SCENES<n>.XA
 * file and, once, TRASH.XA with the 989snd XA player. */
extern int8_t gCurrentDisc;
extern int32_t mXADisc;
extern int32_t mXAScenesCDLoc;
extern uint8_t *mXAScenes;
extern uint8_t *mXATrash;
extern uint8_t gXAScenes1[];
extern uint8_t gXAScenes2[];
extern uint8_t gXATrash[];

typedef union SfXaName {
    char s[12];
    int32_t align;
} SfXaName;

void iSndRegisterXA(void)
{
    char name[32];
    SfCdFileInfo file;
    int32_t disc = gCurrentDisc;

    if (mXADisc == disc && !gMultiPlayerFlag) {
        return;
    }
    mXADisc = disc;
    sprintf(name, "\\SCENES%d.XA;1", disc + 1);
    if (mXAScenesCDLoc == -1) {
        if (EGSFileSearchCD(&file, name)) {
            mXAScenesCDLoc = snd_CDPosToLong(file.location.byte);
        }
    }
    if (mXAScenesCDLoc != -1) {
        mXAScenes = gCurrentDisc ? gXAScenes2 : gXAScenes1;
        mXADisc = gCurrentDisc;
        snd_RegisterXABlockWithLoc(mXAScenes, mXAScenesCDLoc);
    }
    if (mXATrash == 0) {
        static const SfXaName trash = { "\\TRASH.XA;1" };

        *(SfXaName *)name = trash;
        if (EGSFileSearchCD(&file, name)) {
            mXATrash = gXATrash;
            snd_RegisterXABlockWithLoc(mXATrash, snd_CDPosToLong(file.location.byte));
        }
    }
}
/* SF3 unit: sys_sound_set_stereo_flag | SysSoundSetStereoFlag */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_master_stereo.c, SF2 retail 0x8008CC3C); names from the SF2 SYPHON.MAP. */

void SysSoundSetStereoFlag(int32_t flag)
{
    extern uint8_t mStereoModeFlag;
    extern void snd_SetPlaybackMode(int32_t);
    mStereoModeFlag = flag == 0;
    snd_SetPlaybackMode(mStereoModeFlag);
}

/* SF3 unit: sound_get_stereo_flag | SysSoundGetStereoFlag */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_stereo_flag_get.c); names from the SF2 SYPHON.MAP. */
int32_t SysSoundGetStereoFlag(void)
{
    extern uint8_t mStereoModeFlag;
    return mStereoModeFlag == 0;
}
/* SF3 unit: sys_sound_set_master_volume | SysSoundSetMasterVolume */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008CC70); names from the SF2 SYPHON.MAP. */

void SysSoundSetMasterVolume(int32_t index, int32_t volume)
{
    extern int8_t mMstrVol[];
    extern void snd_SetMasterVolume(int32_t, int32_t);
    if (volume <= 0)
        volume = 1;
    else if (volume >= 0x80)
        volume = 0x7F;
    mMstrVol[index] = volume;
    snd_SetMasterVolume(index, volume);
}

/* SF3 unit: sound_master_volume_get | SysSoundGetMasterVolume */
#include "sf3/recovered.h"

extern int8_t sf3_master_volume_bytes[];

int32_t SysSoundGetMasterVolume(uint32_t index)
{
    return sf3_master_volume_bytes[index];
}

/* SF3 unit: sound_xa_flush | SysFlushXA */
#include "sf3/recovered.h"

extern void sf3_unprepare_xa_call_view(void);

void SysFlushXA(void)
{
    sf3_unprepare_xa_call_view();
    UnpauseTerrainStream();
}

/* SF3 unit: sound_stop_sound | SysStopSound */
#include "sf3/recovered.h"

/* SysStopSound: SYPHON.MAP name by position (between SysFlushXA and iSndCalcVolPan) with the same SF2 references (mSoundSystemInitFlag, mSndBankList, snd_RemoveBank, mSndMMD/mMMD, snd_UnregisterMIDI, mLoopSongUpdateList, mLoopSongUpdateCounter); SF3 also clears mXATrash (SF2 MAP name, gp 0x80122668). */

/* mSoundSystemInitFlag, mSndBankList, mSndMMD, mMMD, mLoopSongUpdateList, mLoopSongUpdateCounter and mXATrash are SF2
 * prototype SYPHON.MAP counterpart names. */
typedef struct SfLoopSongView {
    int32_t bank_00;
    int32_t sound_04;
    int32_t word_08;
    int32_t word_0c[3];
    int32_t word_18;
} SfLoopSongView;

extern uint8_t mSoundSystemInitFlag;
extern SfAddress mSndBankList[];
extern SfAddress mSndMMD;
extern SfAddress mMMD;
extern SfLoopSongView mLoopSongUpdateList[];
extern int32_t mLoopSongUpdateCounter;
extern uint8_t *mXATrash;

void snd_RemoveBank(uint8_t *bank);
void snd_UnregisterMIDI(uint8_t *block);

void SysStopSound(void)
{
    int32_t i;

    if (mSoundSystemInitFlag) {
        for (i = 0; i < 4; i++) {
            snd_RemoveBank((uint8_t *)mSndBankList[i]);
        }
        if (mSndMMD) {
            snd_UnregisterMIDI((uint8_t *)mSndMMD);
        }
        if (mMMD) {
            snd_UnregisterMIDI((uint8_t *)mMMD);
        }
        for (i = 0; i < 8; i++) {
            mLoopSongUpdateList[i].bank_00 = -1;
            mLoopSongUpdateList[i].sound_04 = -1;
            mLoopSongUpdateList[i].word_08 = 0;
            mLoopSongUpdateList[i].word_18 = 0;
        }
        mLoopSongUpdateCounter = 0;
        mXATrash = 0;
        mSoundSystemInitFlag = 0;
    }
}
/* SF3 unit: snd_calc_vol_pan | iSndCalcVolPan */
#include "sf3/recovered.h"

/* iSndCalcVolPan: SYPHON.MAP name by position (SF2 prototype 0x800888E4 between SysStopSound and SysPlaySong; SF3 body larger). */

/* iSndCalcVolPan (SYPHON.MAP name; SF2 prototype 0x800888E4, 804 bytes - SF3's body is larger). Works out the
 * volume and pan of a positional sound: the source is the gobj's position (or its object position, or the given
 * point), the listener is the camera or the player; the volume falls off with distance (scale 3840, or the XA
 * callback's distance byte * 32 + 640 for bank 4) after a 640 (1280 for far sounds) dead zone, and the pan is the
 * source's angle relative to the camera heading in degrees. In multiplayer, or for player-attached sounds without a
 * point, bank 4 gets the master volume and centre pan, anything else -1/-1. mSndListenAtCamera (0x801223A0) and
 * mSndFarSoundsEnabled (0x80122428) are guessed names; field names are authored. */

typedef struct SfSvVec { int32_t x, y, z, pad; } SfSvVec;
typedef struct SfSvGobj {
    uint8_t pad_00[2];
    int16_t id_02;
    uint8_t pad_04[4];
    uint8_t *model_08;
} SfSvGobj;
typedef struct SfSvCamera { uint8_t pad_00[64]; SfSvVec rot_40; } SfSvCamera;
typedef struct SfSvObj { uint8_t pad_00[248]; SfSvCamera *camera_f8; } SfSvObj;
typedef struct SfSvPlayer { uint8_t pad_00[32]; SfSvObj *obj_20; } SfSvPlayer;
typedef struct SfSvCallback { int32_t state; int16_t a, b, id, pad; uint8_t c, distance_d; uint8_t pad2[2]; } SfSvCallback;

extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Info;
extern uint8_t mSndListenAtCamera;
extern uint8_t mSndFarSoundsEnabled;
extern int32_t mScriptedCamInUse;
extern uint32_t mSndBankList[];
extern SfSvCallback mSndCallbackInfo[];
extern int8_t mMstrVol[4];
extern void ObjectIDGetPosition(int32_t id, SfSvVec *out);
extern void EGSGeometryINT_GetDistancePointToPoint(SfSvVec *a, SfSvVec *b, int32_t *out);
extern int32_t snd_GetSoundVol(uint32_t bank, int32_t sound, int32_t voice);
extern int32_t ratan2(int32_t y, int32_t x);

void iSndCalcVolPan(int32_t bank, int32_t sound, SfSvGobj *gobj, int32_t *pos, int16_t *volOut, int16_t *panOut)
{
    SfSvVec cam;
    SfSvVec listener;
    SfSvVec src;
    SfSvVec d;
    SfSvVec rot;
    int32_t dist[2];
    uint8_t *player = gPlayerInfo;
    uint8_t far = 0;
    int32_t v;
    int32_t div;
    int16_t vol;
    int16_t pan;

    if (!gMultiPlayerFlag && ((gobj && (uint8_t *)gobj != player && (uint8_t *)gobj != gPlayer2Info) || pos)) {
        if (gobj) {
            if (gobj->model_08 == 0) {
                ObjectIDGetPosition(gobj->id_02, &src);
            } else {
                uint8_t *m = *(uint8_t **)(gobj->model_08 + 12);

                src.x = *(int32_t *)(m + 20);
                src.y = *(int32_t *)(m + 24);
                src.z = *(int32_t *)(m + 28);
                src.y = -src.y;
            }
        } else {
            src.x = pos[0];
            src.y = pos[1];
            src.z = pos[2];
        }
        if (mSndListenAtCamera) {
            uint8_t *c = ***(uint8_t ****)(*(uint8_t **)(player + 32) + 248);

            listener.x = *(int32_t *)(c + 20);
            listener.y = *(int32_t *)(c + 24);
            listener.z = *(int32_t *)(c + 28);
            listener.y = -listener.y;
        } else {
            listener = **(SfSvVec **)(player + 12);
        }
        EGSGeometryINT_GetDistancePointToPoint(&listener, &src, &dist[0]);
        {
            uint8_t *c = ***(uint8_t ****)(*(uint8_t **)(player + 32) + 248);

            cam.x = *(int32_t *)(c + 20);
            cam.y = *(int32_t *)(c + 24);
            cam.z = *(int32_t *)(c + 28);
            cam.y = -cam.y;
        }
        if (bank == 4)
            v = 127;
        else
            v = snd_GetSoundVol(mSndBankList[bank], sound, -1);
        if (mSndFarSoundsEnabled && bank == 0 && sound == 36)
            far = 1;
        if ((bank == 1 && sound != 23) || far)
            dist[0] -= 1280;
        else
            dist[0] -= 640;
        if (dist[0] < 0)
            dist[0] = 0;
        div = 3840;
        if (bank == 4)
            div = mSndCallbackInfo[0].distance_d * 32 + 640;
        vol = v - (int16_t)v * dist[0] / div;
        if (far && mScriptedCamInUse && vol < 42)
            vol = 42;
        else if (vol <= 0)
            vol = 0;
        d.x = src.x - cam.x;
        d.z = src.z - cam.z;
        /* stored through a plain int pointer: retail schedules the camera loads above this store */
        *(int32_t *)((uint8_t *)dist + 4) = ratan2(d.x, d.z);
        rot = ((SfSvPlayer *)player)->obj_20->camera_f8->rot_40;
        dist[1] = (-rot.y + dist[1]) & 0xFFF;
        if (dist[1] > 2048)
            dist[1] -= 4096;
        pan = dist[1] * 360 / 4096;
        if (pan < 0)
            pan += 360;
    } else if (bank == 4) {
        vol = mMstrVol[2];
        pan = 0;
    } else {
        vol = -1;
        pan = -1;
    }
    *volOut = vol;
    *panOut = pan;
}
/* SF3 unit: sys_play_song | SysPlaySong */
#include "sf3/recovered.h"

/* SysPlaySong: SYPHON.MAP prototype name (opcode shape 0.981; callers already link to SysPlaySong at 0x8008FA58).
 * Plays sound 'sound' of bank 'bank' and returns its voice id (or -1): bank 3 is played at once with default
 * volume/pan; otherwise a 5-entry throttle table (D_801389B0: bank, first/last sound, last play tick, minimum delay)
 * refuses a sound replayed too soon; volume and pan come from iSndCalcVolPan for the emitting object / position; a
 * silent non-looping sound is not started; a looping sound started for an object or position is entered into the first
 * free slot of mLoopSongUpdateList (position copied, its flag word set) and mLoopSongUpdateCounter is incremented.
 * Fresh C by claude match-main round 10; the throttle-table record and field names are authored. */

typedef struct SfSongPos { int32_t x, y, z, flag; } SfSongPos;
typedef struct SfLoopSong { int32_t bank; int32_t sound; void *gobj; SfSongPos pos; } SfLoopSong;
typedef struct SfSongThrottle { int8_t bank; int8_t first; int8_t last; int8_t pad; uint32_t time; uint32_t delay; } SfSongThrottle;

extern SfAddress mSndBankList[];
extern SfLoopSong mLoopSongUpdateList[8];
extern int32_t mLoopSongUpdateCounter;
extern SfSongThrottle D_801389B0[5];
extern int32_t snd_PlaySoundVolPan(SfAddress bank, int32_t sound, int32_t vol, int32_t pan);
extern uint32_t snd_IsSoundALooper(SfAddress bank, uint32_t sound);
extern void iSndCalcVolPan(int32_t bank, int32_t sound, void *gobj, SfSongPos *pos, int16_t *vol, int16_t *pan);

int16_t SysPlaySong(int32_t bank, int32_t sound, void *gobj, SfSongPos *pos)
{
    int16_t vol;
    int16_t pan;
    int16_t id;
    int32_t i;
    uint32_t now;
    SfSongThrottle *t;

    if (bank == 3) {
        snd_PlaySoundVolPan(mSndBankList[3], sound, -2, -2);
        return -1;
    }
    i = 0;
    now = gSystemTick[0];
    t = D_801389B0;
    for (; i < 5; i++) {
        if (t[i].bank == bank && sound >= t[i].first && sound <= t[i].last) {
            if (now - t[i].time <= t[i].delay)
                return -1;
            D_801389B0[i].time = now;
            break;
        }
    }
    iSndCalcVolPan(bank, sound, gobj, pos, &vol, &pan);
    if (vol == 0 && !snd_IsSoundALooper(mSndBankList[bank], sound))
        return -1;
    id = snd_PlaySoundVolPan(mSndBankList[bank], sound, vol, pan);
    if (id == -1)
        id = sound;
    if ((gobj != 0 || pos != 0) && snd_IsSoundALooper(mSndBankList[bank], id)) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank == -1) {
                mLoopSongUpdateList[i].bank = bank;
                mLoopSongUpdateList[i].sound = id;
                mLoopSongUpdateList[i].gobj = gobj;
                if (pos != 0) {
                    mLoopSongUpdateList[i].pos = *pos;
                    mLoopSongUpdateList[i].pos.flag = 1;
                }
                mLoopSongUpdateCounter++;
                break;
            }
        }
    }
    return id;
}

/* SF3 unit: sound_stop_song | SysStopSong */
#include "sf3/recovered.h"

/* mSndBankList, mLoopSongUpdateList and mLoopSongUpdateCounter are SF2
 * prototype SYPHON.MAP counterpart names; the 28-byte record view is authored. */
typedef struct SfLoopSongView {
    int32_t bank_00;
    int32_t sound_04;
    int32_t word_08;
    int32_t word_0c[3];
    int32_t word_18;
} SfLoopSongView;

extern SfAddress mSndBankList[];
extern SfLoopSongView mLoopSongUpdateList[];
extern int32_t mLoopSongUpdateCounter;

void snd_StopSound(SfAddress bank, uint32_t sound);
uint32_t snd_IsSoundALooper(SfAddress bank, uint32_t sound);

void SysStopSong(uint32_t bank, uint32_t sound)
{
    int32_t i;

    snd_StopSound(mSndBankList[bank], sound);
    if (snd_IsSoundALooper(mSndBankList[bank], sound)) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank_00 == bank && mLoopSongUpdateList[i].sound_04 == sound) {
                mLoopSongUpdateList[i].bank_00 = -1;
                mLoopSongUpdateList[i].sound_04 = -1;
                mLoopSongUpdateList[i].word_08 = 0;
                mLoopSongUpdateList[i].word_18 = 0;
                mLoopSongUpdateCounter--;
                return;
            }
        }
    }
}

/* SF3 unit: sys_stop_all_songs | SysStopAllSongs */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_song_control.c, SF2 retail 0x8008D59C); names from the SF2 SYPHON.MAP. */

void SysStopAllSongs(void)
{
    typedef struct { int32_t a; int32_t b; int32_t c; int32_t pad[3]; int32_t d; } SfLoopSong;
    extern uint8_t mSoundSystemInitFlag, mExciteShootFlag;
    extern int32_t mSndBankList[];
    extern int32_t mLoopSongUpdateCounter;
    extern SfLoopSong mLoopSongUpdateList[];
    extern void snd_StopAllSoundsInBank(int32_t);
    extern void iClearPeriodicSong(void);
    int32_t i;

    if (mSoundSystemInitFlag != 0) {
        for (i = 0; i < 6; i++) {
            if (i != 4 && mSndBankList[i] != 0)
                snd_StopAllSoundsInBank(mSndBankList[i]);
        }
        for (i = 0; i < 8; i++) {
            mLoopSongUpdateList[i].a = -1;
            mLoopSongUpdateList[i].b = -1;
            mLoopSongUpdateList[i].c = 0;
            mLoopSongUpdateList[i].d = 0;
        }
        mLoopSongUpdateCounter = 0;
        mExciteShootFlag = 0;
        iClearPeriodicSong();
        snd_SetGlobalExcite(0);
    }
}

/* SF3 unit: sys_set_song_vol_pan | SysSetSongVolPan */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_song_control.c, SF2 retail 0x8008D678); names from the SF2 SYPHON.MAP. */

void SysSetSongVolPan(int32_t bank, int32_t sound, int32_t a2, int32_t a3, int32_t vol_override, int32_t pan_override)
{
    extern uint8_t *mSndBankList[];
    extern void iSndCalcVolPan(int32_t, int32_t, int32_t, int32_t, int16_t *, int16_t *);
    extern void snd_AutoPan(uint8_t *, int16_t, int16_t, int16_t, int16_t, int16_t);
    extern void snd_SetSoundVolPan(uint8_t *, int32_t, int32_t, int32_t);
    int16_t vol, pan;
    iSndCalcVolPan(bank, sound, a2, a3, &vol, &pan);
    if (vol_override != -1)
        vol = vol_override;
    if (pan_override != -1)
        pan = pan_override;
    snd_AutoPan(mSndBankList[bank], (int16_t)sound, pan, 0, 30, 4);
    snd_SetSoundVolPan(mSndBankList[bank], sound, vol, -2);
}

/* SF3 unit: sound_song_vol_pan | SysSoundGetSongVolPan */
#include "sf3/recovered.h"

void iSndCalcVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);

void SysSoundGetSongVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t e, uint32_t f)
{
    iSndCalcVolPan(a, b, c, 0, e, f);
}

/* SF3 unit: sound_play_song_vol_pan | SysSoundPlaySongVolPan */
#include "sf3/recovered.h"

/* mSndBankList is the SF2 prototype SYPHON.MAP counterpart name. */
extern SfAddress mSndBankList[];

void snd_PlaySoundVolPan(SfAddress bank, uint32_t sound, int16_t volume, int16_t pan);

void SysSoundPlaySongVolPan(uint32_t bank, uint32_t sound, int16_t volume, int16_t pan)
{
    if (volume >= 0) {
        snd_PlaySoundVolPan(mSndBankList[bank], sound, volume, pan);
    }
}

/* SF3 unit: sound_pause | SysPauseSound */
#include "sf3/recovered.h"

/* mPeriodicDelay, mPeriodicSndBankIndex and mPeriodicSongIndex are SF2
 * prototype SYPHON.MAP counterpart names. */
extern int32_t mPeriodicDelay;
extern uint32_t mPeriodicSndBankIndex;
extern uint32_t mPeriodicSongIndex;

void SysStopSong(uint32_t bank, uint32_t song);
void snd_PauseAllSound(void);
void snd_UnpauseAllSound(void);

void SysPauseSound(uint8_t pause)
{
    if (mPeriodicDelay != -1) {
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
    }
    if (pause) {
        snd_PauseAllSound();
    } else {
        snd_UnpauseAllSound();
    }
}

/* SF3 unit: sound_xa_playing | SysSoundIsXAPlaying */
#include "sf3/recovered.h"

extern uint32_t snd_PlayingXA(void);

uint32_t SysSoundIsXAPlaying(void)
{
    return snd_PlayingXA() & 0xffu;
}

/* SF3 unit: xa_get_quip_id | SysXAGetQuipID */
#include "sf3/recovered.h"

extern int16_t sf3_xa_quip_id_halfword;

int32_t SysXAGetQuipID(void)
{
    return sf3_xa_quip_id_halfword;
}

/* SF3 unit: sound_xa_frame_cb | iSndXAFrameCB */
#include "sf3/recovered.h"

void iSndXAFrameCB(uint16_t frame)
{
    SysPostMessage(1, 2, 0xffff, 0xffff, frame | 0x240000, 0, 0, 0);
}

/* SF3 unit: xa_set_frame_callback | SysXASetFrameCB */
#include "sf3/recovered.h"

extern uint8_t sf3_xa_frame_callback_entry[];

void SysXASetFrameCB(uint32_t argument)
{
    snd_SetXACallbackFunction((SfAddress)(uintptr_t)sf3_xa_frame_callback_entry,
                             argument, 0);
}

/* SF3 unit: snd_xa_callback | iSndXACB */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* iSndXACB: SYPHON.MAP name by position (SF2 prototype 0x80089260, between SysXASetFrameCB and iSndQueueXACB; it re-queues itself via EGSDisplayQueueInterrupt). Display-interrupt XA monitor: while the current XA (mSndCallbackInfo[0]) plays it tracks the stream position, updates the XA volume/pan from the speaking gobj (iSndCalcVolPan, subtitle when quiet) and re-arms; when the stream ends or stalls for 61 ticks it stops it, posts the end messages and resets the record; resumes a paused stream (-6) and starts a queued one (mSndCallbackInfo[2], -2) via SysPlayXA. */

typedef struct SfSndCBInfo {
    int32_t state;
    int16_t a;
    int16_t b;
    int16_t id;
    int16_t pad;
    uint8_t c;
    uint8_t d;
    uint8_t pad2[2];
} SfSndCBInfo;

extern SfSndCBInfo mSndCallbackInfo[];
extern SfAddress gGobjArray_far[] __asm__("gGobjArray");
/* mXALastPos / mXAStallTicks: authored names (no SYPHON.MAP counterpart) for the last XA sector position and the
 * number of callbacks it has not moved (61+ = stalled stream, stopped). */
extern uint32_t mXALastPos;
extern uint32_t mXAStallTicks;
extern uint8_t sf3_terrain_stream_pause_far[] __asm__("sf3_terrain_stream_pause");
extern void snd_StopXA(void);
extern void snd_ContinueXA(void);
extern void snd_SetXAVolPan(int32_t vol, int32_t pan);
extern void SysFlushXAId(int32_t id) __asm__("SysFlushXA");
extern void iSndCalcVolPan(int32_t a, int32_t b, void *gobj, int32_t d, int16_t *vol, int16_t *pan);
extern void SubtitleRemove(int32_t id);
extern void SysPlayXA(int32_t id, void *gobj, int32_t a, int32_t b, int32_t c);

void iSndXACB(void)
{
    SfSndCBInfo *cb = mSndCallbackInfo;
    int16_t vol;
    int16_t pan;

    if (cb->state == -1 && mSndCallbackInfo[0].id != -1) {
        uint32_t pos = snd_GetXAPos();

        if (pos != mXALastPos) {
            mXAStallTicks = 0;
            mXALastPos = pos;
        } else {
            mXAStallTicks++;
        }
        if (!snd_PlayingXA() || mXAStallTicks > 60) {
            if (snd_PlayingXA() && mXAStallTicks > 60)
                snd_StopXA();
            if (cb->a != -1 && cb->b != -1)
                SysPostMessage((uint8_t)cb->a, 4, 0xFFFF, cb->b, 0, 0, 0, 0);
            SysFlushXAId(cb->id);
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (cb->id & 0xFFFF) | 0x50000, 0, 0, 0);
            cb->a = -1;
            cb->b = -1;
            cb->id = -1;
            cb->c = 0xFF;
            cb->d = 0x50;
        } else {
            if (cb->b != -1 && cb->id != -1) {
                iSndCalcVolPan(4, -1, (void *)((SfAddress *)gGobjArray_far[0])[cb->b], 0, &vol, &pan);
                snd_SetXAVolPan(vol, pan);
                if (vol < 20)
                    SubtitleRemove(cb->id);
            }
            cb->state = -1;
            EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
        }
    }
    if (cb->state == -6) {
        sf3_terrain_stream_pause_far[0] = 1;
        snd_ContinueXA();
        cb->state = -1;
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
    }
    if (mSndCallbackInfo[2].state == -2) {
        void *gobj = 0;

        if (mSndCallbackInfo[2].b != -1)
            gobj = (void *)((SfAddress *)gGobjArray_far[0])[mSndCallbackInfo[2].b];
        SysPlayXA(mSndCallbackInfo[2].id, gobj, 1, 0, 80);
    }
}



/* SF3 unit: snd_queue_xa_callback | iSndQueueXACB */
#include "sf3/recovered.h"

/* iSndQueueXACB: SYPHON.MAP name by position (SF2 prototype 0x80089434, between iSndXACB and SysPlayXA). Drops the queued XA request: posts the end-of-stream message for its id (if any) and resets the queued record mSndCallbackInfo[1] (state/ids -1, volume byte 0xFF, 0x50). Built with -G16 (compiler_extra_flags) so the 16-byte record view keeps per-store lui addressing like retail. */

typedef struct SfSndCBInfo {
    int32_t state;
    int16_t a;
    int16_t b;
    int16_t id;
    int16_t pad;
    uint8_t c;
    uint8_t d;
    uint8_t pad2[2];
} SfSndCBInfo;

/* mSndCallbackInfo1 = mSndCallbackInfo[1] (SYPHON.MAP array, 16-byte records), the queued-XA record, declared as
 * its own 16-byte object so that -G16 keeps every access a separate lui/at address (no address CSE). */
extern SfSndCBInfo mSndCallbackInfo1;

void iSndQueueXACB(void)
{
    if (mSndCallbackInfo1.id != -1) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (mSndCallbackInfo1.id & 0xFFFF) | 0x50000, 0, 0, 0);
    }
    mSndCallbackInfo1.id = -1;
    mSndCallbackInfo1.a = -1;
    mSndCallbackInfo1.b = -1;
    mSndCallbackInfo1.c = 0xFF;
    mSndCallbackInfo1.state = -1;
    mSndCallbackInfo1.d = 0x50;
}



/* SF3 unit: sys_play_xa | SysPlayXA */
#include "sf3/recovered.h"

/* SysPlayXA: SYPHON.MAP name by position (SF2 prototype 0x800894C4, between iSndQueueXACB and SysStopXA). Starts an XA line for a gobj: refuses while the player (or a dead NPC speaker) is down; when the stream can be taken (StreamLock, or priority 1 over a non-priority line) it stops the current XA, computes volume/pan, plays it from mXAScenes (mXATrash in multiplayer), fills mSndCallbackInfo[0], starts subtitles and pulls in a pending owner (-4) or drops a queued line (-2); otherwise it queues the line in mSndCallbackInfo[2] (or, in system state 7, stops XA and posts the end message). Re-arms iSndXACB. */

typedef struct SfSndCBInfo {
    int32_t state;
    int16_t a;
    int16_t b;
    int16_t id;
    int16_t pad;
    uint8_t c;
    uint8_t d;
    uint8_t pad2[2];
} SfSndCBInfo;

extern SfSndCBInfo mSndCallbackInfo[];
extern uint32_t mXALastPos;
extern uint32_t mXAStallTicks;
extern int32_t mXAScenes;
extern int32_t mXATrash;
extern int32_t gSystemState;
extern void CdReadyCallback(int32_t cb);
extern int32_t snd_PlayXAStream(int32_t file, int32_t id, int32_t vol, int32_t pan, int32_t a, int32_t b, int32_t c, int32_t d);
extern void SubtitleXAStart(int32_t id);
extern void SysStopXA(void);
extern void iSndXACB(void);
extern void iSndCalcVolPan(int32_t a, int32_t b, void *gobj, int32_t d, int16_t *vol, int16_t *pan);

void SysPlayXA(int32_t id, uint8_t *gobj, int32_t priority, int32_t unused, int32_t volume)
{
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t *gPlayerInfo[];
    extern int32_t gSystemState_far[] __asm__("gSystemState");
    SfSndCBInfo *cb = mSndCallbackInfo;
    int16_t vol;
    int16_t pan;

    if (!gMultiPlayerFlag_far[0] && *(int16_t *)(*(uint8_t **)(gPlayerInfo[0] + 24) + 8) <= 0)
        return;
    if (gPlayerInfo[0] == 0)
        return;
    if (gobj != 0 && gobj[38] == 2 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0
        && *(int32_t *)(*(uint8_t **)(gobj + 28) + 4) >= 0)
        return;
    if ((uint8_t)StreamLock() || (snd_PlayingXA() && cb->c != 1 && priority == 1)) {
        int32_t file;

        if (snd_PlayingXA())
            SysStopXA();
        cb->d = volume;
        iSndCalcVolPan(4, -1, gobj, 0, &vol, &pan);
        if (gMultiPlayerFlag_far[0])
            file = mXATrash;
        else
            file = mXAScenes;
        if (file == 0)
            return;
        CdReadyCallback(0);
        if (snd_PlayXAStream(file, id, vol, pan, 2, 1, 0, 100) != 0)
            return;
        cb->state = -1;
        cb->id = id;
        cb->a = -1;
        cb->c = priority;
        cb->d = volume;
        mXALastPos = snd_GetXAPos();
        mXAStallTicks = 0;
        if (vol >= 21)
            SubtitleXAStart(id);
        if (gobj != 0)
            cb->b = *(int16_t *)(gobj + 2);
        else
            cb->b = -1;
        if (mSndCallbackInfo[1].state == -4) {
            int16_t a;
            int16_t b;

            mSndCallbackInfo[1].state = -1;
            a = mSndCallbackInfo[1].a;
            b = mSndCallbackInfo[1].b;
            mSndCallbackInfo[1].id = -1;
            mSndCallbackInfo[1].a = -1;
            mSndCallbackInfo[1].b = -1;
            mSndCallbackInfo[1].c = 0xFF;
            mSndCallbackInfo[1].d = 0x50;
            cb->a = a;
            cb->b = b;
        }
        if (mSndCallbackInfo[2].state == -2) {
            mSndCallbackInfo[2].state = -1;
            mSndCallbackInfo[2].id = -1;
            mSndCallbackInfo[2].a = -1;
            mSndCallbackInfo[2].b = -1;
            mSndCallbackInfo[2].c = 0xFF;
            mSndCallbackInfo[2].d = 0x50;
        }
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 5, 0xE0C00000);
    } else {
        if (priority == 0)
            return;
        if (gSystemState_far[0] != 7) {
            mSndCallbackInfo[2].state = -2;
            mSndCallbackInfo[2].id = id;
            mSndCallbackInfo[2].a = -1;
            mSndCallbackInfo[2].c = priority;
            mSndCallbackInfo[2].d = volume;
            mSndCallbackInfo[2].b = gobj != 0 ? *(int16_t *)(gobj + 2) : -1;
            EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 5, 0xE0C00000);
        } else {
            SysStopXA();
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (id & 0xFFFF) | 0x50000, 0, 0, 0);
        }
    }
}



/* SF3 unit: sys_stop_xa | SysStopXA */
#include "sf3/recovered.h"

/* SysStopXA: SYPHON.MAP name (SF2 counterpart, same size; xs.py masked match 1.00). */

/* SysStopXA (SYPHON.MAP 0x8008C4B8, same 240-byte size): stops the playing XA stream - posts the end-of-stream
 * messages for its gobj and for its owner/target pair - then resets the first XA callback record. Field names
 * authored. SF3: the owner id is passed as a byte and the frame has 8 more bytes of locals (unused slot). */

void SysStopXA(void)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern void snd_StopXA(void);
    extern void SysFlushXAId(int32_t id) __asm__("SysFlushXA");
    SfSndCBInfo *cb = mSndCallbackInfo;
    int32_t unused[1];

    if (mSndCallbackInfo[0].id != -1) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (mSndCallbackInfo[0].id & 0xFFFF) | 0x50000, 0, 0, 0);
    }
    if (mSndCallbackInfo[0].a != -1 && mSndCallbackInfo[0].b != -1) {
        SysPostMessage((uint8_t)mSndCallbackInfo[0].a, 4, 0xFFFF, mSndCallbackInfo[0].b, 0, 0, 0, 0);
    }
    snd_StopXA();
    SysFlushXAId(cb->id);
    cb->state = -1;
    cb->id = -1;
    cb->a = -1;
    cb->b = -1;
    cb->c = 0xFF;
    cb->d = 0x50;
}

/* SF3 unit: sound_stop_gobj_xa | SysStopGobjXA */
#include "sf3/recovered.h"

/* mSndCallbackInfo is the SF2 prototype SYPHON.MAP counterpart name. */
typedef struct SfSndCallbackInfoView {
    uint8_t pad_00[6];
    int16_t gobj_06;
} SfSndCallbackInfoView;

extern SfSndCallbackInfoView mSndCallbackInfo;

void SysStopXA(void);

void SysStopGobjXA(int32_t gobj)
{
    if ((uint8_t)SysSoundIsXAPlaying()) {
        if (mSndCallbackInfo.gobj_06 == gobj) {
            SysStopXA();
        }
    }
}


/* SF3 unit: sys_pause_xa | SysPauseXA */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008E0A0); names from the SF2 SYPHON.MAP. */

void SysPauseXA(uint32_t value)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern void iSndXACB();
    extern void SysStopXA();
    extern void snd_PauseXA(int32_t);
    SfSndCBInfo *cb = &mSndCallbackInfo[0];
    uint8_t mode = value;
    if (mode == 2) {
        if (cb->state == -5)
            SysStopXA();
    } else if (mode != 0) {
        if ((uint8_t)SysSoundIsXAPlaying()) {
            cb->state = -5;
            snd_PauseXA(1);
        }
    } else if (cb->state == -5) {
        cb->state = -6;
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
    }
}

/* SF3 unit: sys_sound_clear_cbinfo | SysSoundClearCBINFO */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008E14C); names from the SF2 SYPHON.MAP. */

void SysSoundClearCBINFO(void)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    SfSndCBInfo *p;
    int32_t i;
    for (i = 0; i < 3; i++) {
        p = &mSndCallbackInfo[i];
        p->state = -1;
        p->id = -1;
        p->a = -1;
        p->b = -1;
        p->c = 0xFF;
        p->d = 0x50;
    }
}

/* SF3 unit: sys_sound_queue_xa | SysSoundQueueXA */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008E194); names from the SF2 SYPHON.MAP. */

void SysSoundQueueXA(int16_t id)
{
    extern uint8_t mSndCallbackInfo[];
    extern void iSndQueueXACB();
    *(int32_t *)(mSndCallbackInfo + 0x10) = -3;
    *(int16_t *)(mSndCallbackInfo + 0x14) = -1;
    *(int16_t *)(mSndCallbackInfo + 0x16) = -1;
    mSndCallbackInfo[0x1C] = 0xFF;
    *(int16_t *)(mSndCallbackInfo + 0x18) = id;
    mSndCallbackInfo[0x1D] = 0x50;
    EGSDisplayQueueInterrupt((SfAddress)iSndQueueXACB, 100, 0);
}

/* SF3 unit: sound_clear_queued_interrupt | SysSoundClearQueuedInterrupt */
#include "sf3/recovered.h"

void iSndQueueXACB(void);

void SysSoundClearQueuedInterrupt(void)
{
    EGSDisplayQueueInterrupt((SfAddress)iSndQueueXACB, 0, 0);
}

/* SF3 unit: sys_sound_play_queued_xa | SysSoundPlayQueuedXA */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_xa_queue.c, SF2 retail 0x8008E22C); names from the SF2 SYPHON.MAP. */

int32_t SysSoundPlayQueuedXA(int32_t gobj_id, int32_t index)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern SfAddress *gGobjArray_far;
    extern void SysPlayXA(int32_t, SfAddress, int32_t, int32_t, int32_t);
    if (mSndCallbackInfo[1].state != -3) {
        if (gobj_id != -1)
            SysPostMessage((uint8_t)gobj_id, 4, 0xFFFF, index, 0, 0, 0, 0);
        mSndCallbackInfo[1].a = -1;
        mSndCallbackInfo[1].b = -1;
        mSndCallbackInfo[1].c = 0xFF;
        mSndCallbackInfo[1].d = 0x50;
        return 0;
    }
    mSndCallbackInfo[1].state = -4;
    mSndCallbackInfo[1].a = gobj_id;
    mSndCallbackInfo[1].c = 1;
    mSndCallbackInfo[1].d = 0x50;
    mSndCallbackInfo[1].b = index;
    SysPlayXA(mSndCallbackInfo[1].id, gGobjArray_far[index], 1, 0, 0x50);
    return 1;
}

/* SF3 unit: sound_xa_queued | SysSoundIsXAQueued */
#include "sf3/recovered.h"

extern int32_t sf3_xa_queue_word;

int32_t SysSoundIsXAQueued(void)
{
    return sf3_xa_queue_word == -3;
}

/* SF3 unit: sound_reverb_depth | SysSoundSetReverbDepth */
#include "sf3/recovered.h"

extern void sf3_auto_reverb_call_view(int32_t first, int32_t second, uint32_t third);

void SysSoundSetReverbDepth(uint32_t depth, uint32_t value)
{
    sf3_auto_reverb_call_view((int16_t)depth, (int16_t)(value * 60u), 3);
}

/* SF3 unit: sys_play_wpn_snd | SysPlayWpnSnd */
#include "sf3/recovered.h"

/* SysPlayWpnSnd: name from the SF2 prototype SYPHON.MAP (same neighbour position after SysSoundSetReverbDepth and same 216-byte size as SF2 0x8008E370); plays a weapon sound with a random +-1 note detune. */

extern SfAddress mSndBankList[];
extern int32_t snd_GetSoundNote(SfAddress bank, int32_t sound, int32_t index);
extern void snd_SetSoundNoteFine(SfAddress bank, int32_t sound, int32_t note, int32_t index);
extern int rand(void);
extern void SysPlaySong(int32_t bank, int32_t sound, uint32_t volume, uint32_t d);

void SysPlayWpnSnd(int32_t bank, int32_t sound, uint32_t volume, int32_t offset)
{
    int32_t note, delta;
    int32_t s = sound + offset;
    note = snd_GetSoundNote(mSndBankList[bank], s, -1);
    delta = rand() % 3 - 1;
    snd_SetSoundNoteFine(mSndBankList[bank], s, note + delta, -2);
    SysPlaySong(bank, s, volume, 0);
    snd_SetSoundNoteFine(mSndBankList[bank], s, -1, -2);
}
/* SF3 unit: sys_music_excite | SysSetMusicExciteLevel SysUpdateMusicExciteLevel */
#include "sf3/recovered.h"

void SysSetMusicExciteLevel(uint8_t value)
{
    snd_SetGlobalExcite(value);
}

void SysUpdateMusicExciteLevel(int32_t target)
{
    int32_t current = snd_GetGlobalExcite();
    if (target < current)
        current = (int32_t)((uint32_t)current - 5u);
    if (current < target)
        current = target;
    snd_SetGlobalExcite((uint8_t)current);
}

/* SF3 unit: sound_process_threat | SoundProcessThreat */
#include "sf3/recovered.h"

/* SoundProcessThreat: SYPHON.MAP name by position (SF2 order SysUpdateMusicExciteLevel, SoundProcessThreat, iSndExciteShootCB; same callees npcGetActive, EGSGeometry_GetFuzzyDistancePoint2Point, SysUpdateMusicExciteLevel and table mExciteLevelModTable). Computes the music excite level from the active NPCs: the highest threat class picks a base from mExciteLevelModTable[5..9], each of up to five near NPCs (nearest first) adds weight[i] * max(0, ((3200 - distance) >> 5) / div) / div, plus mExciteConstant and the shoot bonus; clamped to 1..100. gMultiPlayerFlag (0x80122374) is a guessed name; the threat variable is reused for the base level as in retail register allocation. */

void SoundProcessThreat(uint8_t *gobj)
{
    extern uint8_t **sGobjArray __asm__("gGobjArray");
    extern uint8_t gMultiPlayerFlag;
    extern int8_t mExciteLevelModTable[];
    extern int32_t mExciteConstant;
    extern uint8_t mExciteShootFlag;
    extern int32_t npcGetActive(int32_t start, int32_t type);
    int32_t pos[4];
    int32_t npcpos[4];
    int32_t dists[4];
    int32_t dist = -1;
    int32_t count = 0;
    int32_t nearest = 21312;
    int32_t threat_max = 0;
    int32_t idx;
    int32_t threat;
    int32_t level;
    int32_t sum;
    int32_t i;
    uint8_t *npc;
    int32_t *frame;

    if (gMultiPlayerFlag) {
        SysUpdateMusicExciteLevel(mExciteConstant);
    } else {
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        pos[0] = frame[5];
        pos[1] = frame[6];
        pos[2] = frame[7];
        pos[1] = -pos[1];
        idx = npcGetActive(0, 11);
        while (idx >= 0) {
            uint8_t *g = sGobjArray[idx];

            frame = *(int32_t **)(*(uint8_t **)(g + 8) + 12);
            npcpos[0] = frame[5];
            npcpos[1] = frame[6];
            npcpos[2] = frame[7];
            npcpos[1] = -npcpos[1];
            threat = *(uint32_t *)(*(uint8_t **)(g + 20) + 232) & 0xFFFF3FFF;
            npc = *(uint8_t **)(g + 28);
            if (npc) {
                if ((*(uint32_t *)npc & 1) || (*(uint32_t *)(npc + 4) & 0x402)) {
                    threat = 2744;
                }
            } else if (threat) {
                threat = 2744;
            }
            if (threat_max < threat) {
                threat_max = threat;
            }
            if (threat > 0 && *(int16_t *)(*(uint8_t **)(g + 24) + 8) > 0) {
                EGSGeometry_GetFuzzyDistancePoint2Point(pos, npcpos, &dist);
                if (dist < nearest) {
                    dists[count] = dists[0];
                    nearest = dist;
                    dists[0] = nearest;
                } else {
                    dists[count] = dist;
                }
                if (count < 5) {
                    count++;
                }
            }
            idx = npcGetActive(-1, 11);
        }
        threat = 0;
        if (threat_max == 0) {
            threat = mExciteLevelModTable[5];
        } else if (threat_max == 1) {
            threat = mExciteLevelModTable[6];
        } else if (threat_max >= 1351 && threat_max < 2744) {
            threat = mExciteLevelModTable[7];
        } else if (threat_max >= 2744 && threat_max < 4096) {
            threat = mExciteLevelModTable[8];
        } else if (threat_max == 4096) {
            threat = mExciteLevelModTable[9];
        }
        sum = 0;
        for (i = 0; i < count; i++) {
            int32_t v = ((3200 - dists[i]) >> 5) / mExciteLevelModTable[4];
            int32_t m = -(v > 0);
            sum += mExciteLevelModTable[i] * (v & m) / mExciteLevelModTable[4];
        }
        level = threat + sum + mExciteConstant;
        if (mExciteShootFlag) {
            level += mExciteLevelModTable[10];
        }
        if (level > 100) {
            level = 100;
        } else if (level <= 0) {
            level = 1;
        }
        SysUpdateMusicExciteLevel(level);
    }
}
/* SF3 unit: shooting_excite_clear | iSndExciteShootCB */
#include "sf3/recovered.h"

void iSndExciteShootCB(void)
{
    sf3_shooting_excite_byte = 0;
}

/* SF3 unit: sound_shooting_excite | SysSoundSetShootingExciteLevel */
#include "sf3/recovered.h"

extern uint8_t sf3_shooting_excite_byte;
extern uint8_t sf3_shooting_excite_clear_entry[];

void SysSoundSetShootingExciteLevel(void)
{
    sf3_shooting_excite_byte = 1;
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)sf3_shooting_excite_clear_entry, 10, 0);
}

/* SF3 unit: sound_excite_constant | SysSoundSetExciteConstant */
#include "sf3/recovered.h"

extern uint32_t sf3_sound_excite_constant_word;

void SysSoundSetExciteConstant(uint32_t value)
{
    sf3_sound_excite_constant_word = value;
}

/* SF3 unit: sound_periodic_song | iSoundPlayPeriodicSongCB */
#include "sf3/recovered.h"

/* iSoundPlayPeriodicSongCB: SYPHON.MAP name (SF2 counterpart, ported from SF2 main-b). Periodic song callback. */

void iSoundPlayPeriodicSongCB(void)
{
    extern uint8_t mPeriodicSongFlag;
    extern int32_t mPeriodicSndBankIndex;
    extern int32_t mPeriodicSongIndex;
    extern int32_t mPeriodicGobj;
    extern int32_t mPeriodicPos;
    extern int32_t mPeriodicDelay;
    extern int32_t mPeriodicTick;
    extern int32_t tick_now __asm__("gSystemTick");
    extern void SysStopSong(int32_t bank, int32_t song);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t gobj, int32_t pos);
    extern int rand(void);
    int32_t delay, r;

    r = rand() % 12;
    delay = r + 6;
    if (mPeriodicSongFlag == 1) {
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
        if (rand() % 10 >= 6)
            delay = rand() % 5 + 1;
    } else {
        SysPlaySong(mPeriodicSndBankIndex, mPeriodicSongIndex, mPeriodicGobj, mPeriodicPos);
    }
    mPeriodicDelay = delay;
    mPeriodicTick = tick_now;
    mPeriodicSongFlag ^= 1;
}

/* SF3 unit: sound_sys_update | SysSoundUpdate */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_wrappers.c, SF2 retail 0x8008E990); names from the SF2 SYPHON.MAP. */

void SysSoundUpdate(void)
{
    typedef struct SfLoopSongView {
        int32_t bank;
        int32_t song;
        int32_t word_08;
        int32_t position_0c[3];
        int32_t word_18;
    } SfLoopSongView;
    extern SfLoopSongView mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern uint32_t mPeriodicDelay;
    extern uint32_t mPeriodicTick;
    extern void SoundProcessThreat(void);
    extern void SysSetSongVolPan(int32_t bank, int32_t song, int32_t gobj, int32_t *position, int32_t volume, int32_t pan);
    extern void iSoundPlayPeriodicSongCB(void);
    int32_t i;
    int32_t *position;
    SoundProcessThreat();
    if (mLoopSongUpdateCounter != 0) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank != -1) {
                position = 0;
                if (mLoopSongUpdateList[i].word_18) {
                    position = mLoopSongUpdateList[i].position_0c;
                }
                SysSetSongVolPan(mLoopSongUpdateList[i].bank, mLoopSongUpdateList[i].song, mLoopSongUpdateList[i].word_08, position, -1, -1);
            }
        }
    }
    if (mPeriodicDelay != (uint32_t)-1 && mPeriodicDelay < gSystemTick[0] - mPeriodicTick) {
        iSoundPlayPeriodicSongCB();
    }
}

/* SF3 unit: sound_periodic_reset | sf_sound_periodic_reset */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_periodic_song.c, SF2 retail 0x8008EA90); names from the SF2 SYPHON.MAP. */

/* Clear the periodic song and its delay together. */
void iClearPeriodicSong(void)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern int32_t mPeriodicPos, mPeriodicGobj, mPeriodicTick;
    extern uint8_t mPeriodicSongFlag;
    mPeriodicSndBankIndex = 0;
    mPeriodicSongIndex = 0;
    mPeriodicSongFlag = 0;
    mPeriodicDelay = -1;
    mPeriodicTick = 0;
    mPeriodicGobj = 0;
    mPeriodicPos = 0;
}

/* SF3 unit: sys_sound_play_periodic_song | SysSoundPlayPeriodicSong */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_periodic_song.c, SF2 retail 0x8008EAB8); names from the SF2 SYPHON.MAP. */

void SysSoundPlayPeriodicSong(int32_t bank, int32_t song, int32_t gobj, int32_t pos)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern int32_t mPeriodicPos, mPeriodicGobj, mPeriodicTick;
    extern uint8_t mPeriodicSongFlag;
    extern int32_t gSystemTick_far[];
    mPeriodicSndBankIndex = bank;
    mPeriodicSongIndex = song;
    mPeriodicSongFlag = 0;
    mPeriodicDelay = 6;
    mPeriodicGobj = gobj;
    mPeriodicPos = pos;
    mPeriodicTick = gSystemTick_far[0];
}

/* SF3 unit: sys_sound_stop_periodic_song | SysSoundStopPeriodicSong */
#include "sf3/main_names.h"
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_periodic_song.c, SF2 retail 0x8008EAE8); names from the SF2 SYPHON.MAP. */

void SysSoundStopPeriodicSong(void)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern uint8_t mPeriodicSongFlag;
    extern void SysStopSong(int32_t, int32_t);
    extern void iClearPeriodicSong(void);
    mPeriodicDelay = -1;
    if (mPeriodicSongFlag == 1)
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
    iClearPeriodicSong();
}

/* SF3 unit: sound_start_ambients_after_solm | SoundStartAmbientsAfterSOLM */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_wrappers.c, SF2 retail 0x8008EB2C); names from the SF2 SYPHON.MAP. */

void SoundStartAmbientsAfterSOLM(void)
{
    extern int32_t gLevelSOLMSounds[];
    extern void SysPlaySong(uint32_t bank, int32_t song, uint32_t c, uint32_t d);
    extern void SysSoundPlayPeriodicSong(uint32_t bank, int32_t song, uint32_t c, uint32_t d);
    int32_t count = gLevelSOLMSounds[0];
    int32_t i;
    for (i = 0; i < count; i++) {
        if (((uint8_t *)gLevelSOLMSounds)[0x1C + i] == 0) {
            SysPlaySong(((uint8_t *)gLevelSOLMSounds)[0x14 + i], ((int16_t *)&gLevelSOLMSounds[1])[i], 0, 0);
        } else {
            SysSoundPlayPeriodicSong(((uint8_t *)gLevelSOLMSounds)[0x14 + i], ((int16_t *)&gLevelSOLMSounds[1])[i], 0, 0);
        }
    }
}

/* SF3 unit: sound_stop_ambients_before_eolm | SoundStopAmbientsBeforeEOLM */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/sound_wrappers.c, SF2 retail 0x8008EBD8); names from the SF2 SYPHON.MAP. */

void SoundStopAmbientsBeforeEOLM(void)
{
    extern int32_t gLevelEOLMSounds[];
    extern void SysStopSong(uint32_t bank, int32_t song);
    int32_t count = gLevelEOLMSounds[0];
    int32_t i;
    for (i = 0; i < count; i++) {
        SysStopSong(((uint8_t *)gLevelEOLMSounds)[0x14 + i], ((int16_t *)&gLevelEOLMSounds[1])[i]);
    }
}

