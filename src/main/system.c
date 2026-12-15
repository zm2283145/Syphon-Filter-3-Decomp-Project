/* SF3 unit: sys_reloc_init | SYSRelocInit */
#include "sf3/recovered.h"

void SYSRelocInit(void)
{
    int32_t index;

    for (index = 0; index < 133; index++) {
        SfDispatchWord20View *entry =
            (SfDispatchWord20View *)(uintptr_t)gDispatchFunctions[index];
        if (entry->word_14 == 1)
            entry->word_14 = 0;
    }
}

/* SF3 unit: reloc_dispatch | __relocDispatch */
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
        format = (const char *)(gp + 0x244);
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

/* SF3 unit: i_sys_display_windows | iSysDisplayWindows */
#include "sf3/recovered.h"

/* iSysDisplayWindows: SYPHON.MAP name by position (between __relocDispatch and iSysCloseWindows; SF2 1156 bytes, SF3
 * keeps only the demo window). In demo mode opens the "DEMO" text window once (mDemoWin), then every 8th system tick
 * blinks the string: off (empty text), or back on with a random colour. The sf_sys_* names are guesses. */
extern uint8_t sf_sys_demo_flag_801223D4;
extern char sf_sys_demo_text_80121BA8[8];
extern char sf_sys_empty_text_80121BB0[8];
extern int32_t sf_sys_demo_string_8012227C;
extern uint8_t sf_sys_demo_blink_80122280;
extern uint8_t sf_sys_demo_sprites_8012AB20[];
extern int32_t TextAddString(int32_t window, const char *text, int32_t mode, uint8_t *sprites);
extern int32_t TextReplaceString(int32_t string, const char *text);
extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
extern int rand(void);

void iSysDisplayWindows(void)
{
    char *text;

    if (!sf_sys_demo_flag_801223D4)
        return;
    text = sf_sys_demo_text_80121BA8;
    if (mDemoWin == -1) {
        mDemoWin = TextAddWindow(-20, -90, 50, 45);
        TextSpriteInitialize(sf_sys_demo_sprites_8012AB20, 5);
        sf_sys_demo_string_8012227C = TextAddString(mDemoWin, text, -1, sf_sys_demo_sprites_8012AB20);
        TextSetStringIntensity(sf_sys_demo_string_8012227C, 255, 96, 160);
    } else {
        int32_t r;
        int32_t g;

        if (gSystemTick[0] & 7)
            return;
        if (sf_sys_demo_blink_80122280) {
            sf_sys_demo_blink_80122280 = 0;
            sf_sys_demo_string_8012227C = TextReplaceString(sf_sys_demo_string_8012227C, sf_sys_empty_text_80121BB0);
            return;
        }
        sf_sys_demo_string_8012227C = TextReplaceString(sf_sys_demo_string_8012227C, text);
        r = (uint8_t)(rand() % 255);
        g = (uint8_t)(rand() % 255);
        TextSetStringIntensity(sf_sys_demo_string_8012227C, r, g, (uint8_t)(rand() % 255));
    }
    sf_sys_demo_blink_80122280 = 1;
}
/* SF3 unit: sys_close_windows | iSysCloseWindows */
#include "sf3/recovered.h"

void iSysCloseWindows(void)
{
    if (mDemoWin != -1) {
        TextRemoveWindow(mDemoWin);
        mDemoWin = -1;
    }
}

/* SF3 unit: sys_change_level | SysChangeLevel */
#include "sf3/recovered.h"

void SysChangeLevel(int32_t level, uint32_t no_continue, uint32_t pushing)
{
    SfRectangleView rectangle = sf3_change_clear_rectangle;
    char sound_name[32];
    uint8_t sound_result[32];
    char fog_name[80];
    SfAddress heap;

    ClearImage(&rectangle, 0, 0, 0);
    DrawSync(0);
    if ((uint32_t)level >= 39)
        level = 0;
    gContinueLevel[0] = 0;
    sf3_level_index[0] = (int16_t)level;
    if (level >= 29)
        sf3_change_multiplayer[0] = 1;
    else
        sf3_change_multiplayer[0] = 0;
    sprintf(fog_name, sf3_change_fog_format,
            sf3_level_index[0] >= 19 ?
                &sf3_change_fog_secondary : &sf3_change_fog_primary,
            (const char *)(uintptr_t)sf3_level_names[sf3_level_index[0]]);
    EGSFileOpenFog(fog_name);
    SysLoadOverlay(sf3_change_overlay_name, sf3_heap_origin, 0);
    EGSMemSetHeap(gLevelStartHeap[0]);
    sprintf(sound_name, sf3_change_sound_format,
            (const char *)(uintptr_t)sf3_level_names[sf3_level_index[0]]);
    sf3_change_init_sound(sound_name, 0, sound_result, 0);
    heap = EGSMemGetHeap();
    gLevelPostSoundHeap[0] = heap;
    sf3_change_clear_heap(heap);
    if (pushing)
        SysStatePush(12);
    else
        SysHalt(4);
    gContinueLevel[0] = !no_continue;
}

/* SF3 unit: sys_script_event | SysScriptEvent */
#include "sf3/recovered.h"

void SysScriptEvent(SfSystemMessageSlotView *message)
{
    uint32_t event = message->argument0;
    ScriptEvent(event >> 16, event & 0xffffu);
}

/* SF3 unit: sys_init | SysInit */
#include "sf3/init_names.h"
#include "sf3/main_names.h"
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
        EGSDeviceGraphicsInit(384, 240, 0);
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

/* SF3 unit: sf3_game_frame_update | sf_func_8002B138 */
#include "sf3/main_names.h"
typedef int int32_t; typedef short int16_t; typedef unsigned short uint16_t; typedef unsigned char uint8_t;
#include "sf3/scratchpad.h"

typedef struct { char s[7]; } Name7;
typedef struct { uint16_t id; uint16_t pad2; int32_t f4; int32_t owner; uint8_t padC[0x10]; } Task;
typedef struct { int32_t n; Task t[1]; } TaskList;
typedef struct { void (*fn)(Task *); uint8_t pad4[8]; } TaskDef;
typedef struct { uint8_t pad0[4]; void (*fn)(Task *); uint8_t pad8[4]; } TaskDef2;
typedef struct { uint8_t pad0[0x2A]; uint8_t kind; uint8_t pad2B[0x21]; } XEnt;
typedef void (*KindFn)(Task *, int32_t, int32_t, int32_t);

extern uint8_t D_80122378;
extern int32_t D_80122354;
extern int32_t D_80121F84;
extern int32_t D_80121B88;
extern int32_t D_80121BC4;
extern Name7 D_80121BC8;
extern Name7 D_80117DA8[];
extern uint8_t D_80122374;
extern uint8_t D_801222FC;
typedef struct { int32_t h; uint8_t pad4[0xF4]; int32_t k; uint8_t padFC[0x594 - 0xFC]; } Plr;
extern Plr D_8012D79C[2];
extern int32_t D_8012D894[];
extern int32_t D_8012DE28[];
extern uint8_t D_80129520[];
extern TaskList D_8012A020;
extern TaskDef D_8010F340[];
extern TaskDef2 *D_8012E2C8;
extern KindFn D_8010F0F0[];
extern XEnt *D_80121BFC;
extern int32_t *D_80121C00;

void func_8002B608(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void func_80031B18(void);
void func_800BC8C4(int32_t a);
void func_800A8138(void);
void func_8006B964(void);
void func_80022A98(void);
void func_80050D48(int32_t p);
void func_80033700(int32_t p);
void func_800319F0(void);
void func_8006B9E0(void);
void func_800BC960(void);
void func_80044C54(void);
void func_8002D17C(void);
void func_8002B924(void *a, TaskList *b);
void func_8002AAD8(void);
void func_8002D828(void);
void func_8006B7C0(void);
void func_8002D9E0(void);
void func_80086DFC(void);
void func_8004B438(int32_t p);
void func_8003F190(int32_t p);
void func_800B5AF8(void);
void func_800B6AE0(int32_t a, int32_t b);
void func_8005DC60(void);
void func_800357D4(int32_t p);
void func_80031A48(void);
void func_800B1F94(void);

void GameUpdateFrameTasks(void)
{
    int32_t i;
    int32_t n;
    int32_t t;
    Task *task;
    int32_t owner;
    uint8_t kind;
    KindFn fn;
    int32_t obj;
    TaskList *l;

    if (D_80122378 == 1) {
        D_80122378 = 2;
        func_8002B608(1, 2, 0xFFFF, 0xFFFF, 0x1C0000, 0, 0, 0);
    }
    D_80122354++;
    SF_SCRATCHPAD_CALL(func_80031B18());
    func_800BC8C4(1);
    if (D_80121F84 != 0)
        func_800A8138();
    func_8006B964();
    func_80022A98();
    SF_SCRATCHPAD_STACK_ENTER();
    func_80050D48(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_80050D48(D_8012D79C[1].h);
    SF_SCRATCHPAD_STACK_LEAVE();
    SF_SCRATCHPAD_STACK_ENTER();
    func_80033700(D_8012D894[0]);
    if (D_80122374 != 0)
        func_80033700(D_8012DE28[0]);
    SF_SCRATCHPAD_STACK_LEAVE();
    func_800319F0();
    func_8006B9E0();
    func_800BC960();
    func_80044C54();
    if (D_80121B88 == 0 || D_80121B88 == 5) {
        t = D_80121BC4;
        if (t != 0) {
            D_80121BC4 = t + 1;
            if (t > 60)
                D_80121BC4 = 0;
            else
                D_80117DA8[0] = D_80121BC8;
        }
        func_8002D17C();
        func_8002B924(D_80129520, &D_8012A020);
        n = D_8012A020.n;
        for (i = 0; i < n; i++) {
            task = &D_8012A020.t[i];
            owner = task->owner;
            if (D_8012A020.n == 0)
                break;
            if (owner == 0xFFFF) {
                D_8010F340[task->id].fn(task);
            } else if (owner == 0xFFFE) {
                D_8012E2C8[task->id].fn(task);
            } else {
                kind = D_80121BFC[owner].kind;
                obj = D_80121C00[owner];
                fn = D_8010F0F0[kind];
                if (fn != 0)
                    fn(task, 0, obj, kind);
            }
        }
    }
    func_8002AAD8();
    func_800BC8C4(0);
    SF_SCRATCHPAD_CALL(func_8002D828());
    func_8006B7C0();
    func_8002D9E0();
    func_800BC960();
    if (D_801222FC == 0)
        func_80086DFC();
    func_8004B438(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_8004B438(D_8012D79C[1].h);
    func_8003F190(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_8003F190(D_8012D79C[1].h);
    if (D_80121B88 == 0) {
        func_800B5AF8();
        func_800B6AE0(0, 0);
    }
    SF_SCRATCHPAD_CALL(func_8005DC60());
    SF_SCRATCHPAD_STACK_ENTER();
    func_800357D4(D_8012D894[0]);
    if (D_80122374 != 0)
        func_800357D4(D_8012DE28[0]);
    SF_SCRATCHPAD_STACK_LEAVE();
    SF_SCRATCHPAD_CALL(func_80031A48());
    SF_SCRATCHPAD_CALL(func_800B1F94());
    SF_LOAD_DELAY_NOP();
}

/* SF3 unit: sys_post_message | SysPostMessage */
#include "sf3/recovered.h"

void SysPostMessage(uint32_t type_word, uint32_t priority_word, uint32_t first,
                    uint32_t second, uint32_t argument0, uint32_t argument1,
                    uint32_t argument2, uint32_t argument3)
{
    uint8_t type = (uint8_t)type_word;
    uint8_t priority = (uint8_t)priority_word;
    SfSystemMessageSlotView *message;
    int32_t count, index;

    if (!type || ((SfSystemMessageQueueView *)sysMsgQueue)->count >= 100)
        return;
    count = ((SfSystemMessageQueueView *)sysMsgQueue)->count;
    message = (SfSystemMessageSlotView *)(sysMsgQueue + 4 + (uint32_t)count * 28u);
    message->argument0 = argument0;
    message->argument1 = argument1;
    message->argument2 = argument2;
    message->argument3 = argument3;
    if (first == 0xffffu) {
        if (sysTable[type].prepare)
            sysTable[type].prepare(message, argument0, argument1,
                                   argument2, argument3);
    } else if (first == 0xfffeu) {
        SfSystemDispatchView *entry =
            (SfSystemDispatchView *)(uintptr_t)(type * 12u +
                ((SfSystemTablePointerView *)sf3_level_index)->table);
        if (entry->prepare)
            entry->prepare(message, argument0, argument1, argument2, argument3);
    }
    if (priority == 5) {
        if (second == 0xffffu) {
            message->argument0 = argument0;
            sysTable[type].dispatch(message);
        } else if (second == 0xfffeu) {
            ((SfSystemDispatchView *)(uintptr_t)
                ((SfSystemTablePointerView *)sf3_level_index)->table)
                [type].dispatch(message);
        } else {
            uint32_t kind = gameObjectsInfo[second * 76u + 42u];
            SfAddress object = gGobjArray[second];
            SfSystemMessageObjectDispatch dispatch = gDispatchFunctions[kind];
            SfSystemMessageSlotView local;
            local.type = type;
            local.priority = priority;
            local.first = first;
            local.second = second;
            local.argument0 = argument0;
            local.argument1 = argument1;
            local.argument2 = argument2;
            local.argument3 = argument3;
            if (dispatch)
                dispatch(&local, 0, object, kind);
        }
    } else {
        for (index = 0; index < ((SfSystemMessageQueueView *)sysMsgQueue)->count; index++) {
            if (sf3_sys_messages[index].type == type &&
                sf3_sys_messages[index].first == first &&
                sf3_sys_messages[index].second == second &&
                second != 0xfffeu && second != 0xffffu)
                return;
        }
        message->type = type;
        message->priority = priority;
        message->first = first;
        message->second = second;
        message->argument0 = argument0;
        ((SfSystemMessageQueueView *)sysMsgQueue)->count =
            (int32_t)((uint32_t)((SfSystemMessageQueueView *)sysMsgQueue)->count + 1u);
    }
}

/* SF3 unit: sys_copy_msg_queue | SysCopyMsgQueue */
#include "sf3/recovered.h"

void SysCopyMsgQueue(uint8_t *input, uint8_t *output)
{
    uint32_t copied = 0;
    int32_t priority = 0;
    int32_t count = ((SfSystemMessageQueueView *)input)->count;
    int32_t index;

    for (; priority < 5; priority++) {
        if (!count)
            break;
        for (index = 0; index < count; index++) {
            SfSystemMessageCursorView *message =
                (SfSystemMessageCursorView *)(input + (uint32_t)index * 28u);
            uint16_t type;
            if (message->priority != priority)
                continue;
            type = message->type;
            if (!type)
                continue;
            if (gInEOLState && (type == 9 || type == 15))
                continue;
            EGSMiscMemcpy(output + 4 + copied++ * 28u,
                          input + 4 + (uint32_t)index * 28u, 7);
            message->type = 0;
        }
    }
    ((SfSystemMessageQueueView *)input)->count = 0;
    ((SfSystemMessageQueueView *)output)->count = (int32_t)copied;
}

/* SF3 unit: sys_load_data | SysLoadData */
/* SF3 MAIN 0x8002BA50: ported from SF2 src/recovered/sf2_claude_main_r6.c (SysLoadData) by normalized-shape twin search; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_80109058->D_8010BD6C, D_80109068->D_8010BD7C. */
#include "sf2/recovered.h"

/* SysLoadData: loads a data file: when a load hog is open and no size is given it first tries SysLoadFromLoadHog; otherwise up to six tries copy the name, open it as given, from the common-path format or the current level directory, allocate a buffer of the file size when none is supplied (a negative size is a minimum), read the file and close it. Returns the size read, or 0 after six failures. Ported from the SF1 decomp (SysLoadData, counterpart_matches.c) with SF2's load-hog shortcut and file API */
int32_t SysLoadData(const char *name, void **buf, int32_t size)
{
    extern const char D_8010BD6C[16];
    extern const char D_8010BD7C[12];
    extern char *gLevelNames[];
    extern uint16_t gSysInfo[];
    extern SfAddress gLoadHogFile;
    extern int32_t SysLoadFromLoadHog(const char *name, void **buf, int32_t flag);
#define SF_SLD_SPRINTF1(out, format, a) sprintf(out, format, a)
#define SF_SLD_SPRINTF2(out, format, a, b) sprintf(out, format, a, b)
    char path[56];
    SfAddress file;
    uint32_t len;
    uint32_t nread;
    int32_t err;
    int32_t tries;

    tries = 0;
    if (gLoadHogFile != 0 && size == 0) {
        int32_t loaded = SysLoadFromLoadHog(name, buf, 1);

        if (loaded != 0) {
            return loaded;
        }
    }
retry:
    if (tries++ >= 6) {
        return 0;
    }
    strcpy(path, name);
    if (EGSFileOpen(path, &file) != 0) {
        SF_SLD_SPRINTF1(path, D_8010BD6C, name);
        if (EGSFileOpen(path, &file) != 0) {
            SF_SLD_SPRINTF2(path, D_8010BD7C, gLevelNames[(int16_t)gSysInfo[0]], name);
            if (EGSFileOpen(path, &file) != 0) {
                SysIsPaused();
                goto retry;
            }
        }
    }
    if (size < 0) {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &len);
        if (len < (uint32_t)(size < 0 ? -size : size)) {
            len = size < 0 ? -size : size;
        }
        *buf = (void *)EGSMemMalloc(len);
    } else if (size != 0) {
        len = size;
    } else {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &len);
        *buf = (void *)EGSMemMalloc(len);
    }
    if (*buf == 0) {
        EGSFileClose(&file);
        goto retry;
    }
    err = EGSFileRead((SfFileSlot *)(uintptr_t)file, *buf, len, &nread);
    EGSFileClose(&file);
    if (err != 0) {
        *buf = 0;
        goto retry;
    }
    return len;
#undef SF_SLD_SPRINTF1
#undef SF_SLD_SPRINTF2
}

/* SF3 unit: sys_stream_texture_cache_overlay | SysStreamTextureCacheOverlay */
#include "sf3/recovered.h"

extern int strcmp(const char *left, const char *right);
extern char sf3_bin_overlay_path_format[]; /* "\\BIN\\%s;1" in retail .rdata (guessed name) */
extern uint8_t sf3_texture_cache_stream_size[]; /* absolute 0xA000, reached with lui/addiu like a linker symbol (guessed name) */

/* SysStreamTextureCacheOverlay: SF2 prototype SYPHON.MAP name (prototype prototype in recovered.h).
 * Streams \BIN\<name>;1 into the texture cache; the cached name is cleared until the stream's
 * completion callback runs (first character zeroed, the rest copied). */
void SysStreamTextureCacheOverlay(const char *name, SfAddress callback)
{
    char path[56];

    DrawSync(0);
    sprintf(path, sf3_bin_overlay_path_format, name);
    if (!strcmp(name, sf3_texture_overlay_name)) {
        ((void (*)(int))callback)(0);
        return;
    }
    StreamOverlay(path,
                  sf3_hog_store_cd_footer ? sf3_stall_selected_texture_cache
                                          : sf3_stream_texture_cache_base,
                  (uint32_t)sf3_texture_cache_stream_size, (uint8_t)name[0] | 0xFF000000, callback);
    strcpy(sf3_texture_overlay_name + 1, name + 1);
    sf3_texture_overlay_name[0] = 0;
}

/* SF3 unit: sys_load_texture_cache | SysLoadTextureCacheOverlay */
#include "sf3/recovered.h"

extern int strcmp(const char *left, const char *right);

void SysLoadTextureCacheOverlay(char *name, uint32_t flags)
{
    if (!name) {
        sf3_texture_overlay_name[0] = 0;
    } else if (strcmp(name, sf3_texture_overlay_name)) {
        SysLoadOverlay(name,
                       sf3_hog_store_cd_footer ? sf3_stall_selected_texture_cache
                                               : sf3_stream_texture_cache_base,
                       (uint8_t)flags);
        strcpy(sf3_texture_overlay_name, name);
    }
}

/* SF3 unit: sys_load_from_load_hog | SysLoadFromLoadHog */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_sys_load_from_load_hog.c; names from the SF2 SYPHON.MAP. */

int SysLoadFromLoadHog(char *path, SfAddress *dest, unsigned char alloc)
{
    extern SfHog *gLoadHogFile;
    SfHog *hog = gLoadHogFile;
    char *p;
    char *name = path;
    int id;
    uint32_t size;
    SfAddress block;
    p = strrchr(name, '\\');
    if (p)
        name = p + 1;
    p = strrchr(name, ';');
    if (p)
        *p = 0;
    id = EGSHogGetIdByName(hog, name);
    if (id >= 0) {
        EGSHogGetBlockSize(hog, id, &size);
        EGSHogGetBlock(hog, id, &block);
        if (alloc)
            *dest = EGSMemMalloc(size);
        EGSMiscMemcpy(alloc ? (void *)*dest : (void *)dest, (void *)block, (int)size >> 2);
        return size;
    }
    return 0;
}

/* SF3 unit: sys_load_overlay | SysLoadOverlay */
/* SF3 MAIN 0x8002BE6C SysLoadOverlay: hand-ported from SF2 src/recovered/sf2_sweep_round6.c (sf_func_8002B4C4, 468 B; SF2 637040a)
 * and extended against SF3 retail. Loads an overlay from the load hog or (up to six tries) from the BIN path, reading kind 0/4
 * overlays straight to their destination and kind 1 overlays through the texture-cache buffer, which is clamped to the room below
 * the heap origin and copied to the destination. SF3 adds a TITLE/TITLE2 selector (the gp byte at 0x80121B78): the overlay end is
 * the heap origin or 0x80159188, and the kind 1 org has one symbol per arm. The per-arm MIN/end-register calls are what gcc
 * cross-jumps into the retail tails.
 * Name: SF2 prototype SYPHON.MAP (disc4) SysLoadOverlay 0x8002B15C, the function after SysLoadFromLoadHog in both images.
 * Authored guess names (no MAP counterpart): sf_sys_alt_flag_80121B78, sf_sys_alt_title_org_80150950 (same address as
 * _SN_OVL_title_org) and sf_sys_title_overlay_end_80159188. */
#include <stdint.h>
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef uint32_t SfAddress;
typedef struct SfHog { SfAddress header; } SfHog;
typedef struct SfFileSlot SfFileSlot;
int32_t DrawSync(int32_t mode);
int32_t sprintf(char *destination, const char *format, ...);
int32_t EGSFileOpen(const char *name, SfAddress *file);
uint32_t EGSFileGetBufferSize(const uint8_t *file, uint32_t *size);
int32_t EGSFileRead(SfFileSlot *file, void *buffer, uint32_t size, uint32_t *read);
int32_t EGSFileClose(SfAddress *file);
void EGSMiscMemcpy(void *destination, const void *source, uint32_t words);
void EGSMemRegisterVariableOverlayEnd(SfAddress end);

int32_t SysLoadOverlay(char *path, SfAddress *dest, uint8_t kind) {
    extern SfHog *gLoadHogFile;
    extern uint8_t sf_sys_alt_flag_80121B78;
    extern int SysLoadFromLoadHog(char *, SfAddress *, unsigned char);
    extern uint8_t _SN_OVL_title_org[];
    extern uint8_t sf_sys_alt_title_org_80150950[];
    extern uint8_t sf_sys_title_overlay_end_80159188[];
    extern uint8_t sf3_heap_origin[];
    extern uint8_t sf3_stream_texture_cache_base[];
    extern char sf3_bin_overlay_path_format[];
    extern uint8_t tcOv[] __asm__("tcOverlay");
    char name[56];
    SfAddress file;
    int32_t size;
    uint32_t nread;
    int32_t tries;
    int32_t got;

    DrawSync(0);
    tries = 0;
    if (gLoadHogFile != 0) {
        got = SysLoadFromLoadHog(path, dest, 0);
        if (got != 0) {
            if (kind == 4) {
                EGSMemRegisterVariableOverlayEnd((SfAddress)(sf_sys_alt_flag_80121B78 ? sf3_heap_origin : sf_sys_title_overlay_end_80159188));
            }
            return got;
        }
    }
retry:
    if (tries++ >= 6) {
        return 0;
    }
    sprintf(name, sf3_bin_overlay_path_format, path);
    if (EGSFileOpen(name, &file) != 0) {
        goto retry;
    }
    EGSFileGetBufferSize((const uint8_t *)file, (uint32_t *)&size);
    if (EGSFileRead((SfFileSlot *)file, (kind == 0 || kind == 4) ? (void *)dest : (void *)sf3_stream_texture_cache_base, size, &nread) != 0) {
        EGSFileClose(&file);
        goto retry;
    }
    if (kind == 4) {
        if (sf_sys_alt_flag_80121B78) {
            EGSMemRegisterVariableOverlayEnd((SfAddress)sf3_heap_origin);
        } else {
            EGSMemRegisterVariableOverlayEnd((SfAddress)sf_sys_title_overlay_end_80159188);
        }
    } else if (kind == 1) {
        size = (size + 3) & ~3;
        if (sf_sys_alt_flag_80121B78) {
            size = MIN(size, sf3_heap_origin - sf_sys_alt_title_org_80150950);
        } else {
            size = MIN(size, sf3_heap_origin - _SN_OVL_title_org);
        }
        EGSMiscMemcpy(dest, sf3_stream_texture_cache_base, (uint32_t)size >> 2);
        if (sf_sys_alt_flag_80121B78) {
            EGSMemRegisterVariableOverlayEnd((SfAddress)(size + sf_sys_alt_title_org_80150950));
        } else {
            EGSMemRegisterVariableOverlayEnd((SfAddress)(size + _SN_OVL_title_org));
        }
        tcOv[0] = 0;
    }
    EGSFileClose(&file);
    return size;
}

/* SF3 unit: sys_finally_pause | iSysFinallyPause */
#include "sf3/recovered.h"

extern SfAddress sf3_joystick_actor_0;

void iSysFinallyPause(void)
{
    InterfaceForceOff(0, 0);
    if (sf3_pause_camera.flags & 0x10) {
        EGSDisplayInfraredOff(gCameraArray);
        sf3_pause_camera.flags |= 0x100;
    }
    if (gMultiPlayerFlag) {
        SfCameraFlagsView *camera = (SfCameraFlagsView *)(uintptr_t)*
            (SfAddress *)(uintptr_t)sf3_pause_title_display;
        camera->flags &= 0xfffe;
    } else {
        uint16_t flags = sf3_pause_second_camera.flags;
        if (flags & 1)
            sf3_pause_second_camera.flags = (flags | 0x400) & 0xfffe;
    }
    if (!gMultiPlayerFlag)
        WeaponTaser(sf3_joystick_actor_0, 0);
    SysStatePop();
}

/* SF3 unit: sys_stall_overlay_callback | StallOverlayCallback */
#include "sf3/recovered.h"

void StallOverlayCallback(void)
{
    gStallLoaded = 1;
}

/* SF3 unit: stall_fade_callback | StallFadeCallback */
#include <stdint.h>

/* SF2 SYPHON.MAP names the callback. sf3_first_camera_flags is a local
 * linker name for the halfword six bytes into gCameraArray[0]. */
extern volatile uint8_t gStallFaded;
extern uint8_t gCameraArray[8];
extern volatile uint16_t sf3_first_camera_flags;
extern void EGSDisplayInfraredOff(uint8_t *display);

void StallFadeCallback(void)
{
    gStallFaded = 1;
    if (sf3_first_camera_flags & 0x10) {
        EGSDisplayInfraredOff(gCameraArray);
        sf3_first_camera_flags |= 0x100;
    }
}

/* SF3 unit: sys_stall | SysStall SysStallCheck */
#include "sf3/recovered.h"

void SysStall(const char *name, uint32_t unused, SfAddress callback)
{
    char buffer[24];

    if (sf3_system_state != 9) {
        SysStatePush(9);
        gStallLoaded = 0;
        InterfaceSetMode(0, 12);
        if (sf3_system_state - 11u < 2u) {
            gStallFaded = 1;
        } else {
            InterfaceSetDoneCallback(0, (SfAddress)(uintptr_t)StallFadeCallback);
            gStallFaded = 0;
        }
        gStallCallback = callback;
        gStallTicks = 0;
        SysPauseXA(1);
        if (name) {
            sprintf(buffer, &sf3_stall_name_format, name);
            strcpy(gStallName, buffer);
            SysStreamTextureCacheOverlay(buffer,
                                        (SfAddress)(uintptr_t)StallOverlayCallback);
        } else {
            gStallLoaded = 1;
        }
    }
}

void SysStallCheck(void)
{
    gStallTicks = (int16_t)((uint16_t)gStallTicks + 1u);
    if (!gStallFaded && gStallTicks > 30) {
        gStallFaded = 1;
    } else if (gStallTicks > 75) {
        SysLoadOverlay(gStallName,
                       sf3_hog_store_cd_footer ? sf3_stall_selected_texture_cache
                                               : sf3_stream_texture_cache_base,
                       0);
        gStallLoaded = 1;
    }
    if (gStallLoaded && gStallFaded) {
        ((void (*)(void))(uintptr_t)gStallCallback)();
    }
}

