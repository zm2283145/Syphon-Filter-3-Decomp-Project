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
