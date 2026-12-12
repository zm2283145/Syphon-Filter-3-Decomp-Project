#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x479C (2980 bytes): InitFunction_0479C. Placeholder offset name. Master level
 * initialisation: per mode it loads the common or level data, the level overlay, the VRAM page file and the
 * level hog, then initialises the level subsystems, the multiplayer model textures, scripts and the startup
 * text. Ported from SF2 InitFunction_04854 and adapted to the SF3 disassembly. */
typedef uint32_t SfAddress;

void InitFunction_0479C(int32_t mode)
{
    struct InitRect { int16_t x, y, w, h; };
    struct InitTex { uint8_t unk0[0x10]; int16_t x; int16_t y; uint8_t unk14[8]; int16_t cx; int16_t cy; uint8_t unk20[0x10]; };
    struct InitMpInfo { char name[8]; uint32_t flags; uint8_t unk0C[0x38]; };
    struct InitLevData { uint8_t unk0; uint8_t fogColour; int16_t fogDistance; uint8_t unk4[7]; uint8_t unkB; uint8_t unkC[0x80]; int32_t unk8C; };
    struct InitHog { void *header; };
    extern int16_t gSysInfo[];
    extern void InitResetLevelState_E790();
    extern int32_t rcos();
    extern int32_t rsin();
    extern void EGSLensFlareInitSystem();
    extern int32_t InitFunction_0F1BC();
    extern int32_t D_80121D54;
    extern int32_t D_80121D58;
    extern void TextInitialize();
    extern void func_8016B524();
    extern void InterfaceCreate();
    extern void SpriteInitTemporary();
    extern uint8_t D_80123840[];
    extern void EGSDisplayCameraMalloc();
    extern void SysStatePush();
    extern int32_t gSysMovieDoneCallback;
    extern uint8_t mScriptedCamInUse;
    extern int32_t gGobjArray;
    extern int32_t gScriptedCamEndCallback;
    extern void iLoadCommonDatFile();
    extern void SetupTextures();
    extern uint8_t D_8015EB84[];
    extern uint8_t D_8015EB98[];
    extern void func_8016E4DC();
    extern struct InitHog D_80122300[];
    extern uint8_t D_800C6168[];
    extern struct InitHog *gHanHogFile;
    extern void InitFunction_0A9B0();
    extern void SysSoundStartSystem();
    extern void SysInitMenuSoundBank();
    extern void func_80168638();
    extern SfAddress gLevelStartHeap;
    extern SfAddress EGSMemGetHeap();
    extern void iLevelLoadDatFile();
    extern void SysPlaySong();
    extern void EGSMemSetHeap();
    extern SfAddress gLevelRestartHeap;
    extern void InitStreamRequests();
    extern uint8_t gLevelReady;
    extern int32_t sprintf();
    extern char D_8015EB3C[];
    extern char *gLevelOverlayNames[];
    extern uint8_t sf_sys_alt_flag_80121B78;
    extern uint8_t _SN_OVL_title_org[];
    extern uint8_t _SN_OVL_title2_org[];
    extern void SysLoadOverlay();
    extern void iSndRegisterXA();
    extern SfAddress gLevelPostSoundHeap;
    extern void ClearHeapBelow();
    extern SfAddress D_80121C08;
    extern uint8_t gMultiPlayerFlag;
    extern void InitFunction_0F034();
    extern void InitFunction_04198();
    extern void EGSDeviceCounterSetPeriodicCallback();
    extern void LevelLoadCallback();
    extern void InitFunction_09E38();
    extern uint8_t D_80121F30;
    extern char D_8015EBB4[];
    extern char *gLevelNames[];
    extern void EGSFileOpen();
    extern void EGSFileGetBufferSize();
    extern void EGSFileRead();
    extern uint32_t gInitHeap;
    extern uint32_t gStaticChunkCurrent;
    extern struct InitRect D_8015EBC4;
    extern struct InitRect D_8015EBCC;
    extern int32_t LoadImage();
    extern int32_t DrawSync();
    extern uint8_t gTexturePageMap[];
    extern void EGSFileClose();
    extern char D_8015EBD4[];
    extern int32_t EGSHogOpen();
    extern int32_t *gLevelLoadHeader;
    extern void EGSMiscMemcpy();
    extern uint32_t gLevelMenuHogHeader;
    extern void InitFunction_030A8();
    extern struct InitHog D_801222A0[];
    extern SfAddress sf_level_permanent_hog_word;
    extern struct InitHog D_801222D4[];
    extern struct InitHog *gHanLvlHogFile;
    extern void EGSMemFree();
    extern int32_t gContinueLevel[];
    extern void iGameCameraHardModeMessageCB();
    extern struct InitLevData *gLevData;
    extern void EGSDisplaySetTerrainFog();
    extern int16_t D_8016EDC8;
    extern void LevelLoadWorldBin();
    extern uint32_t gWorldBin;
    extern void ParticleInit();
    extern void NPCInit();
    extern void func_8016ADA8();
    extern void SetupTerrain(int32_t sectorsPerBlock, uint8_t preload);
    extern void InitFunction_0C4B8();
    extern void DamageInit();
    extern void FixupTerrain();
    extern int16_t D_80123800;
    extern void CobjInit();
    extern void SysExeTickQueueInit();
    extern struct InitMpInfo gMpGameInfo[];
    extern char D_8015EBE4[];
    extern char D_8015EBF0[];
    extern char D_8015EBF4[];
    extern uint32_t D_8012240C[];
    extern char D_8015EC00[];
    extern char D_8015EC0C[];
    extern SfAddress D_8016EB60;
    extern void LoadHogFile();
    extern void EGSHogGetBlockByName();
    extern void EGSTextureCreate();
    extern void EGSTextureLoad();
    extern void InitFunction_0B35C();
    extern void AllocateGOBJ();
    extern void LevelSpecificInit();
    extern void InitFunction_036F8();
    extern void SetupMultiplayer();
    extern void LevelSetupLights();
    extern void CollisionInit();
    extern uint8_t D_801222C8;
    extern uint8_t gInEOLState;
    extern void AnimateInit();
    extern void StringInitMessages();
    extern uint8_t gLevelAlerted;
    extern uint8_t gMissionFailed;
    extern int32_t D_801223E0;
    extern void ScriptInit();
    extern void WeaponInit();
    extern void WeaponSetAmmo();
    extern SfAddress gPlayerInfo;
    extern void SysPostMessage();
    extern void iProgressSetValue();
    extern void EGSDeviceCounterUnsetPeriodicCallback();
    extern void SysStatePop();
    extern void InitCreateRecords_5340();
    extern uint8_t sf_sys_demo_flag_801223D4;
    extern uint8_t D_8012AB73;
    extern void SysStartLevel();
    extern void EGSDisplayQueueInterrupt();
    extern void InterfaceForceOff();
    extern void InterfaceSetMode();
    extern char *D_8013C32C[];
    extern int32_t strlen();
    extern void TextSpriteInitialize();
    extern int32_t TextAddPersistentString();
    extern int32_t D_8016EB74;
    extern void TextSetStringJustification();
    extern int32_t TextStringLength();
    extern void TextSetStringIntensity();
    extern int32_t EGSMemAvail();
    extern void EGSDisplayMalloc();
    extern void EGSDisplayRegisterLevel();
    char name[64];
    char path[80];
    SfAddress counter;
    SfAddress file;
    uint32_t size;
    uint32_t got;
    int32_t c;
    int32_t flag;

    counter = 0;
    if (mode != 1)
        InitResetLevelState_E790();
    c = rcos(0x19D);
    EGSLensFlareInitSystem(c * 192 / rsin(0x19D), 0x180);
    D_80121D54 = InitFunction_0F1BC();
    TextInitialize(1);
    func_8016B524();
    InterfaceCreate(0);
    SpriteInitTemporary();
    EGSDisplayCameraMalloc(D_80123840, 400);
    SysStatePush(1);
    gSysMovieDoneCallback = 0;
    mScriptedCamInUse = 0;
    gGobjArray = 0;
    gScriptedCamEndCallback = 0;
    if (mode == 1) {
        iLoadCommonDatFile();
        SetupTextures(D_8015EB84);
        SetupTextures(D_8015EB98);
        func_8016E4DC();
        D_80122300[0].header = D_800C6168;
        gHanHogFile = D_80122300;
        InitFunction_0A9B0(1);
        SysSoundStartSystem();
        SysInitMenuSoundBank();
        func_80168638();
        gLevelStartHeap = EGSMemGetHeap();
    } else if (mode == 3) {
        iLevelLoadDatFile(1);
        SysPlaySong(3, 0, 0, 0);
        EGSMemSetHeap(gLevelRestartHeap);
        InitStreamRequests();
        gLevelReady = 1;
    } else {
        uint32_t chunk;
        uint32_t mask;
        uint8_t *data;
        int32_t j;
        uint32_t step;
        int32_t *header;

        iLevelLoadDatFile(1);
        sprintf(path, D_8015EB3C, gLevelOverlayNames[gSysInfo[0]]);
        SysLoadOverlay(path, sf_sys_alt_flag_80121B78 ? _SN_OVL_title2_org : _SN_OVL_title_org, 1);
        iSndRegisterXA();
        EGSMemSetHeap(gLevelPostSoundHeap);
        ClearHeapBelow(gLevelPostSoundHeap);
        SysPlaySong(3, 0, 0, 0);
        D_80121C08 = EGSMemGetHeap();
        if (gMultiPlayerFlag) {
            D_80121D58 = InitFunction_0F1BC();
        } else {
            InitFunction_0F034();
            D_80121D58 = 0;
        }
        InitFunction_04198();
        EGSDeviceCounterSetPeriodicCallback((SfAddress)LevelLoadCallback, 3, &counter);
        InitFunction_09E38();
        D_80121F30 = 0;
        sprintf(name, D_8015EBB4, gLevelNames[gSysInfo[0]]);
        EGSFileOpen(name, &file);
        EGSFileGetBufferSize(file, &size);
        if (gInitHeap >= gStaticChunkCurrent - size)
            chunk = 0x20000;
        else
            chunk = size;
        EGSFileRead(file, gInitHeap, chunk, &got);
        {
        struct InitRect rect;
        struct InitRect last;
        SfAddress hog[1];
        size -= chunk;
        mask = *(uint32_t *)gInitHeap;
        if (!(mask & 0x20000000))
            D_80121F30 = 1;
        data = (uint8_t *)gInitHeap;
        j = 0;
        step = 0x8000;
        for (; j < 32; j++, mask >>= 1) {
            rect = D_8015EBC4;
            if (mask & 1) {
                int32_t slot = j;
                if ((j & 15) < 6)
                    slot = j + 6;
                rect.x = (slot & 15) << 6;
                if (slot >= 16)
                    rect.y = 256;
                else
                    rect.y = 0;
                LoadImage(&rect, data);
                DrawSync(0);
                chunk -= step;
                data += step;
                if (chunk == 0 && size != 0) {
                    EGSFileRead(file, gInitHeap, size, &got);
                    data = (uint8_t *)gInitHeap;
                    size = 0;
                }
                gTexturePageMap[j] = 1;
            }
        }
        last = D_8015EBCC;
        LoadImage(&last, data);
        DrawSync(0);
        EGSFileClose(&file);
        sprintf(name, D_8015EBD4, gLevelNames[gSysInfo[0]]);
        EGSHogOpen(name, 0, hog);
        header = *(int32_t **)hog[0];
        gLevelLoadHeader = (int32_t *)((uint8_t *)header + header[11]);
        EGSMiscMemcpy(gLevelLoadHeader, header, 0x2E);
        gLevelLoadHeader[12] = (int32_t)header;
        gLevelMenuHogHeader = (uint32_t)((uint8_t *)header + gLevelLoadHeader[26]);
        InitFunction_030A8();
        D_801222A0[0].header = (uint8_t *)header + header[0];
        sf_level_permanent_hog_word = (SfAddress)D_801222A0;
        if (header[1] != header[2]) {
            D_801222D4[0].header = (uint8_t *)header + header[1];
            gHanLvlHogFile = D_801222D4;
            InitFunction_0A9B0(0);
        }
        gLevelRestartHeap = gLevelLoadHeader[12] + gLevelLoadHeader[0];
        EGSMemFree(gLevelRestartHeap);
        if (gContinueLevel[0] == 0)
            gScriptedCamEndCallback = (int32_t)iGameCameraHardModeMessageCB;
        }
    }
    {
        int32_t fog = 0x7FF;
        if (gLevData->fogDistance != 0)
            fog = gLevData->fogDistance;
        EGSDisplaySetTerrainFog(fog, gLevData->fogColour);
    }
    D_8016EDC8 = 0;
    if (mode != 1) {
        if (mode == 3)
            ClearHeapBelow(gLevelRestartHeap);
        flag = mode != 3;
        LevelLoadWorldBin(flag);
        EGSMemFree(gWorldBin);
        ClearHeapBelow(gWorldBin);
        ParticleInit();
        NPCInit();
        func_8016ADA8();
        SetupTerrain(gLevData->unkB, flag);
        InitFunction_0C4B8(D_80121D54);
        InitFunction_0C4B8(D_80121D58);
        DamageInit();
        if (mode == 3)
            FixupTerrain();
        D_80123800 = gLevData->unk8C;
        CobjInit(0);
        SysExeTickQueueInit();
        if (sf_sys_alt_flag_80121B78) {
            int32_t k;
            int32_t n = gMultiPlayerFlag ? 2 : 1;
            for (k = 0; k < n; k++) {
                char mpName[16];
                struct InitTex tex;
                struct InitMpInfo *info = &gMpGameInfo[k];
                if (n == 1)
                    LoadHogFile(D_8015EBE4, info, &D_8012240C[k], 0);
                else {
                    sprintf(mpName, D_8015EBF0, info);
                    LoadHogFile(D_8015EBF4, mpName, &D_8012240C[k], 0);
                }
                EGSHogGetBlockByName(D_8012240C[k], D_8015EC00, &tex);
                EGSHogGetBlockByName(D_8012240C[k], D_8015EC0C, &D_8016EB60);
                EGSTextureCreate(&tex);
                tex.cx = 0x300;
                tex.y = 0;
                if (n == 2) {
                    tex.x = k ? 0x3C0 : 0x380;
                    if (k == 0)
                        tex.cy = 0x1EA;
                    else
                        tex.cy = 0x1FE;
                } else {
                    tex.x = 0x3C0;
                    tex.cy = 0x1FE;
                }
                EGSTextureLoad(&tex);
                if (!gMultiPlayerFlag)
                    EGSMemSetHeap(D_8016EB60);
                info->flags &= ~0x1000;
                if (gMultiPlayerFlag) {
                    uint8_t t = *(uint8_t *)&info->flags;
                    if (t == 1 || t == 3 || t == 7 || t == 13 || t == 24 || t == 25)
                        info->flags |= 0x1000;
                } else {
                    uint8_t t = *(uint8_t *)&info->flags;
                    if (t == 1 || t == 3 || t == 7 || t == 9 || t == 10)
                        info->flags |= 0x1000;
                }
            }
        }
        InitFunction_0B35C();
        AllocateGOBJ();
        LevelSpecificInit(8);
        InitFunction_036F8();
        SetupMultiplayer();
        LevelSetupLights();
        CollisionInit();
        D_801222C8 = 0;
        gInEOLState = 0;
        AnimateInit();
        StringInitMessages();
        gLevelAlerted = 0;
        gMissionFailed = 0;
        D_801223E0 = -1;
        ScriptInit(gContinueLevel[0]);
        WeaponInit();
        WeaponSetAmmo(gPlayerInfo, 0x22, 0);
        LevelSpecificInit(mode);
        SysPostMessage(1, 5, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    }
    if (counter != 0) {
        iProgressSetValue(100);
        EGSDeviceCounterUnsetPeriodicCallback(counter);
        counter = 0;
    }
    SysStatePop();
    if (mode != 1) {
        InitCreateRecords_5340();
        if (mode != 3 && !sf_sys_demo_flag_801223D4) {
            D_8012AB73 = 0;
            EGSDisplayQueueInterrupt((SfAddress)SysStartLevel, 2, 0);
        } else {
            if (sf_sys_demo_flag_801223D4)
                gLevelReady = 1;
            InterfaceForceOff(0, 1);
            InterfaceSetMode(0, 1);
        }
    }
    if (mode != 1 && mode != 3) {
        uint32_t heap = gInitHeap;
        TextSpriteInitialize((uint8_t *)heap, strlen(D_8013C32C[0]));
        D_8016EB74 = TextAddPersistentString(D_8013C32C[0], heap, 0xAA, 0x55);
        TextSetStringJustification(D_8016EB74, 1);
        heap += TextStringLength(D_8016EB74, 1) << 4;
        gInitHeap = heap;
        TextSetStringIntensity(D_8016EB74, 0, 0, 0);
        SysStatePush(8);
    } else {
        EGSDisplayMalloc(EGSMemAvail(), mode == 1);
        D_8016EB74 = -1;
    }
    if (mode == 3)
        InterfaceSetMode(0, 1);
    else
        InterfaceSetMode(0, 0);
    EGSDisplayRegisterLevel(gSysInfo[0]);
}
