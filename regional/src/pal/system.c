/* SF3 unit: wait_for_scanlines | palWaitForScanlines */
#include <stdint.h>

/* PAL frame pacing. Authored name. EGSDisplaySort passes its run flag,
 * but the counter loop reads the display interval directly. */
extern uint32_t GetRCnt(uint32_t counter);
extern uint32_t palLastCounter;
extern int16_t palDisplayInterval;

void palWaitForScanlines(uint8_t run)
{
    while ((GetRCnt(0xf2000001) & 0xffff) - palLastCounter <= palDisplayInterval * 250u) {
    }
    palLastCounter = GetRCnt(0xf2000001);
}

/* SF3 unit: reloc_dispatch | __relocDispatch */
/* PAL adaptation of src/recovered/reloc_dispatch.c. Address notes below refer to US. */
#include "sf3/recovered.h"

typedef struct {
    SfAddress target;
    volatile uint32_t flags;
    char name[1];
} RelocEntry;

typedef struct {
    uint8_t reserved[48];
    SfAddress base;
    uint8_t reserved52[56];
    uint32_t offset;
} RelocHog;

struct SfHogHandleView4 {
    SfAddress address;
};

extern const RelocHog *relocHog;
extern int sprintf(char *destination, const char *format, ...);

#define BIND(value) __asm__ ("" : "=r"(value) : "0"(value))

SfAddress __relocDispatch(void *owner, RelocEntry *module, SfAddress arg, SfAddress extra)
{
    typedef SfAddress (*Callback)(void *, int, SfAddress, SfAddress);
    char name[32];
    SfHogHandleView4 handle;
    register void *object __asm__("$16") = owner;
    register RelocEntry *entry __asm__("$23") = module;
    register SfAddress parameter __asm__("$17") = arg;
    register SfAddress context __asm__("$18") = extra;
    register SfAddress target __asm__("$2");

    BIND(object);
    BIND(entry);
    BIND(parameter);
    if (!(entry->flags & 1)) {
        register char *filename __asm__("$4") = name;
        register const RelocHog *info __asm__("$3") = relocHog;
        register uint32_t base __asm__("$2");
        register uint32_t relative __asm__("$3");
        register uintptr_t gp __asm__("$28");
        register const char *format __asm__("$5");
        BIND(filename);
        BIND(info);
        format = (const char *)(gp + 0x24c);
        BIND(format);
        base = info->base;
        relative = info->offset;
        __asm__ ("" : "=r"(base), "=r"(relative) : "0"(base), "1"(relative));
        handle.address = base + relative;
        sprintf(filename, format, entry->name);
        EGSHogGetBlockByName(&handle, name, &entry->target);
        entry->flags |= 1;
    }

    target = entry->target;
    BIND(target);
    entry = (RelocEntry *)target;
    __asm__ volatile ("" : : "r"(entry));
    return ((Callback)target)(object, 0, parameter, context);
}

/* SF3 unit: sys_init | SysInit */
#include "sf3/init_names.h"
#include "sf3/main_names.h"
/* PAL adaptation of src/recovered/sys_init.c. Address notes below refer to US. */
#include "sf3/recovered.h"

/* SF3 MAIN 0x8002AEAC (652 bytes). SysInit: SF2 prototype SYPHON.MAP name (0x8002A1F0, unique best opcode-shape twin,
 * ratio 0.924). Own SF3 reconstruction following the SF1 decomp's SysInit (zm2283145 SF1 project,
 * src/recovered/counterpart_matches.c, SF1 0x80014D6C). SF3 differences: clears the hog-file pointer (gp+0x288) first;
 * the mode-3 timer quieting walks the gGobjArray pointer table (gobj +8 model, +16 anim);
 * EGSHMDSetAnimationFinishedCallback(0) after it; mode 1 clears mSaveEOLLock, brings up graphics, display and CD,
 * points gLoadHogFile at its hog entry (0x801AB4A0), loads MOVIE.OVL and the clock/controller, and clears
 * gCurrentDisc; other modes pause/unpause the terrain stream before reinitializing the display; after INIT.OVL it runs
 * SYSRelocInit, SYSCasInit, SYSCameraInit (INIT.OVL), SYSMovementInit, SYSGameInit, SYSPlayerInit, the
 * INIT.OVL routine at 0x8016E2D8 and SysJoystickInit; it clears gPlayerInfo (0xB28 bytes) unless mode is 3, and stores
 * -1 in mDemoWin. gLevelGameObjCount, gGobjArray, gLevelReady, mSaveEOLLock and gCurrentDisc are reached with
 * lui/absolute addressing (--absolute-externs). */
void SysInit(uint8_t mode)
{
    typedef struct SfSysInitEntry { int16_t type; uint8_t pad_02[26]; } SfSysInitEntry;
    typedef struct SfSysInitQueue { int32_t count; SfSysInitEntry entries[100]; } SfSysInitQueue;
    typedef struct SfSysInitTimer { uint8_t pad_00[16]; int32_t active; } SfSysInitTimer;
    typedef struct SfSysInitAnim { uint8_t pad_00[32]; SfSysInitTimer *timer; uint8_t pad_24[4]; uint32_t flags; } SfSysInitAnim;
    typedef struct SfSysInitModel { uint8_t pad_00[16]; SfSysInitAnim *anim; } SfSysInitModel;
    typedef struct SfSysInitGobj { uint8_t pad_00[8]; SfSysInitModel *model; } SfSysInitGobj;
    extern SfSysInitQueue sfSysInitQueue __asm__("sysMsgQueue");
    extern int32_t mSaveEOLLock;
    extern uint8_t gCurrentDisc;
    extern uint8_t sfSysInitPlayerInfo[] __asm__("gPlayerInfo");
    extern uint32_t *gLoadHogFile;
    extern uint32_t sf_hog_entry_80122288;
    extern uint8_t sf_hog_base_801AB4A0[];
    extern char D_8010BD44[];
    extern char D_8010BD60[];
    extern uint8_t sf3_heap_origin[];
    extern void EGSDeviceGraphicsInit(int32_t w, int32_t h, int32_t mode);
    extern void EGSDisplayInit(void);
    extern void EGSDeviceControllerInit(void);
    extern void EGSDeviceRender(void);
    extern void BreakDraw(void);
    extern void SYSCasInit(void);
    extern void SYSCameraInit(void);
    extern void SYSMovementInit(void);
    extern void SYSPlayerInit(void);
    extern void ShadowInit(void);
    extern void SysJoystickInit(void);
    extern void *memset(void *dst, int32_t value, uint32_t size);
    extern void sf_init_entry_80163114(uint8_t mode);
    extern void TerrainUpdateActivation(int32_t on);
    int32_t i;
    int32_t offset;

    gSystemTick[0] = 0;
    gLoadHogFile = 0;
    EGSDebugInit(0);
    EGSMemInit(0x801FF000);
    EGSDebugInit(0);
    if (mode == 3) {
        for (i = 0; i < gLevelGameObjCount; i++) {
            SfSysInitGobj *gobj = ((SfSysInitGobj **)gGobjArray)[i];
            SfSysInitAnim *anim = 0;

            if (gobj != 0) {
                if (gobj->model != 0) {
                    anim = gobj->model->anim;
                }
                if (anim != 0 && (anim->flags & 0x400000)) {
                    anim->timer->active = 0;
                }
            }
        }
    }
    EGSHMDSetAnimationFinishedCallback(0);
    if (mode == 1) {
        mSaveEOLLock = 0;
        EGSDeviceGraphicsInit(384, 255, 0);
        EGSDisplayInit();
        EGSDeviceCdInit();
        gLoadHogFile = &sf_hog_entry_80122288;
        sf_hog_entry_80122288 = (uint32_t)sf_hog_base_801AB4A0;
        if (mSystemStateDepth != mode) {
            mSystemStateDepth = mode;
        }
        SysLoadTextureCacheOverlay(D_8010BD60, 0);
        EGSDeviceCounterInitSystemClock();
        EGSDeviceControllerInit();
        gCurrentDisc = 0;
    } else {
        PauseTerrainStream();
        UnpauseTerrainStream();
        EGSDisplayInit();
        EGSDeviceRender();
        EGSDeviceRender();
        BreakDraw();
    }
    SysLoadOverlay(D_8010BD44, sf3_heap_origin, 0);
    SYSRelocInit();
    SYSCasInit();
    SYSCameraInit();
    SYSMovementInit();
    SYSGameInit();
    SYSPlayerInit();
    ShadowInit();
    SysJoystickInit();
    if (mode != 3) {
        memset(sfSysInitPlayerInfo, 0, 0xB28);
    }
    for (offset = 99 * 28; offset >= 0; offset -= 28) {
        *(int16_t *)((uint8_t *)sfSysInitQueue.entries + offset) = 0;
    }
    sfSysInitQueue.count = 0;
    GameSysTableHook();
    gLevelReady = 0;
    sf_init_entry_80163114(mode);
    if (mode != 1) {
        TerrainUpdateActivation(1);
    } else {
        SysStatePush(4);
    }
    mDemoWin = -1;
}

