/* SF3 retail BIN/INIT.OVL +0xFC94..+0xFFC4: SysInitSound (816 bytes); its .text is exactly the retail allocation. retained_unused_local_evidence: the 32-byte vhName buffer at sp+0x10 is an unreferenced local kept from the original routine (see the row's evidence). */
#include "sf2/recovered.h"

/* SysInitSound (SF2 twin): sound system init - opens the sound hog, loads the four banks to sound RAM, registers the MIDI data, resolves bank cross references, resets the sound state, voice slots and excite records, and restores volumes, stereo mode and excite level. Renamed labels: D_8011F1A5->D_80121ED9, D_8011F1A6->D_80121EDA, D_8011F904->D_80122654, D_80134D4C->D_801388D0, D_80134E2C->D_801389B0, D_80158D94->D_8015EDF0, D_80158D9C->D_8015EDF8, D_80158DA0->D_8015EDFC, D_80158DA4->D_8015EE00, D_80158DA8->D_8015EE04, gLevelFlag_8011F6D8->gLevelFlag_80122428, sf_camera_fade_flag_8011f650->sf_camera_fade_flag_801223A0. */
/* SysInitSound: Sound system init: opens (SF3 drops SF2's per-level reverb selection) the sound hog, loads the four sound banks to sound RAM, registers the MIDI data (hog block and the bank's own), resolves the bank cross references, resets the sound state words, the eight voice slots and the five music-excite records (with the fixed excite table), and restores the master volumes, stereo mode and excite level. */
void SysInitSound(const char *name, uint32_t parameter)
{
    struct SndT1 { int32_t f0; int32_t f4; int32_t f8; uint8_t pad0c[0xc]; int32_t f18; };
    struct SndT2 { int8_t b0; int8_t b1; int8_t b2; uint8_t pad3; int32_t f4; int32_t f8; };
    extern int32_t *D_80122654[];
    extern int32_t mSndHogFile;
    extern SfAddress mSndMMD;
    extern int32_t *mMMD;
    extern char D_8015EDF0[];
    extern char D_8015EDF8[];
    extern char D_8015EDFC[];
    extern char D_8015EE00[];
    extern char D_8015EE04[];
    extern uint8_t mSoundSystemInitFlag;
    extern uint8_t mExciteShootFlag;
    extern int32_t mExciteConstant;
    extern int32_t mLoopSongUpdateCounter;
    extern int32_t mPeriodicTick;
    extern int32_t mPeriodicDelay;
    extern uint8_t sf_camera_fade_flag_801223A0;
    extern uint8_t gLevelFlag_80122428;
    extern struct SndT1 D_801388D0[];
    extern struct SndT2 D_801389B0[];
    extern int8_t mMstrVol;
    extern int8_t D_80121ED9;
    extern int8_t D_80121EDA;
    extern uint8_t mStereoModeFlag;
    extern int32_t EGSHogGetBlockByName(int32_t hog, char *name, SfAddress *out);
    extern void snd_RegisterMIDI(SfAddress mmd);
    extern void snd_ResolveBankXREFS(void);
    extern void snd_SetMasterVolume(int32_t which, int32_t vol);
    extern void snd_SetPlaybackMode(int32_t mode);
    extern void SysSoundClearCBINFO(void);
    /* Block-name buffer of the original routine. The SF1 prototype SysInitSound (SCUS_942.40, 0x8006A100) uses a
     * char[32] at sp+0x10 to turn each X.VB hog block name into X.VH (strcpy, strlen, buf[len-1] = 'H'), with the hog
     * handle right after it at sp+0x30. SF2 (and SF3 retail INIT 0x8016E60C) moved that per-bank loop into
     * iSndLoadToSoundRam, but SysInitSound keeps the same frame: 32 untouched bytes at sp+0x10, hog at sp+0x30. */
    char vhName[32];
    SfAddress hog;
    int32_t *data;
    int32_t i;
    int32_t count;

    if (name != 0) {
        EGSHogOpen(name, parameter, &hog);
        data = *(int32_t **)hog;
        D_80122654[0] = data + *data;
        iSndLoadToSoundRam(3, D_8015EDF0, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(0, D_8015EDF8, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(1, D_8015EDFC, mSndHogFile, (SfHog *)hog);
        iSndLoadToSoundRam(2, D_8015EE00, mSndHogFile, (SfHog *)hog);
        EGSMemFree((SfAddress)D_80122654[0]);
        mSndMMD = 0;
        if (EGSHogGetBlockByName(mSndHogFile, D_8015EE04, &mSndMMD) == 0)
            snd_RegisterMIDI(mSndMMD);
        count = *D_80122654[0];
        mMMD = 0;
        if (count != 0) {
            mMMD = D_80122654[0] + count;
            snd_RegisterMIDI((SfAddress)mMMD);
        }
        snd_ResolveBankXREFS();
        mSoundSystemInitFlag = 1;
        mExciteShootFlag = 0;
        mExciteConstant = 0;
        mLoopSongUpdateCounter = 0;
        mPeriodicTick = 0;
        mPeriodicDelay = -1;
        sf_camera_fade_flag_801223A0 = 0;
        gLevelFlag_80122428 = 0;
        for (i = 0; i < 8; i++) {
            D_801388D0[i].f0 = -1;
            D_801388D0[i].f4 = -1;
            D_801388D0[i].f8 = 0;
            D_801388D0[i].f18 = 0;
        }
        for (i = 0; i < 5; i++) {
            D_801389B0[i].b0 = -1;
            D_801389B0[i].b1 = -1;
            D_801389B0[i].b2 = -1;
            D_801389B0[i].f4 = 0;
            D_801389B0[i].f8 = 0;
        }
        D_801389B0[0].b0 = 1;
        D_801389B0[0].b1 = 27;
        D_801389B0[0].b2 = 31;
        D_801389B0[0].f8 = 10;
        D_801389B0[1].b0 = 2;
        D_801389B0[1].b1 = 0;
        D_801389B0[1].b2 = 7;
        D_801389B0[1].f8 = 5;
        D_801389B0[2].b0 = 2;
        D_801389B0[2].b1 = 12;
        D_801389B0[2].b2 = 15;
        D_801389B0[2].f8 = 5;
        D_801389B0[3].b0 = 2;
        D_801389B0[3].b1 = 37;
        D_801389B0[3].b2 = 41;
        D_801389B0[3].f8 = 5;
        snd_SetMasterVolume(0, mMstrVol);
        snd_SetMasterVolume(1, D_80121ED9);
        snd_SetMasterVolume(2, D_80121EDA);
        snd_SetPlaybackMode(mStereoModeFlag);
        SysSetMusicExciteLevel(1);
        SysSoundClearCBINFO();
    }
}
