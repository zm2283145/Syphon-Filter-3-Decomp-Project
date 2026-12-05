/* SF3 TITLE2 +0x3F3C: ported from SF2 src/recovered/overlay_sweep_round6.c (sf_func_8014F5EC) by normalized-shape twin search over the re-split sweep pieces; SF3 call and data addresses relinked.
 * Renamed SF2-address labels: D_8014BF80->D_801510E8, D_80157118->D_8015E328, D_80157370->D_8015E5F8, D_80157372->D_8015E588, D_80157378->D_8015E320. */
#include "sf2/recovered.h"

void sf_func_8014F5EC(void) {
    extern uint8_t D_8015E5F8;
    extern uint8_t mNumSyphonFiles;
    extern int16_t D_8015E588;
    extern uint8_t mSettingsExist;
    extern uint32_t D_8015E320;
    extern uint8_t *mData;
    extern char D_801510E8[];
    extern char titleCardGameFileTemplate[];
    extern char titleCardFileTemplate[];
    extern struct { char name[0xC]; char title[0xC]; int32_t size; uint8_t pad[0xC]; } D_8015E328[];
    extern char *strstr(const char *, const char *);
    extern int32_t MemCardGetDirentry(int32_t, char *, void *, uint32_t *, int32_t, int32_t);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t iCardCheckError(int32_t);
#define BFS(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    })
    uint32_t i;
    int32_t n;

    D_8015E5F8 = 0;
    mNumSyphonFiles = 0;
    D_8015E588 = 0;
    mSettingsExist = 0;
    if (!iCardWaitForCompletion()) {
        return;
    }
    if (!iCardCheckError(MemCardGetDirentry(0, D_801510E8, D_8015E328, &D_8015E320, 0, 0xF))) {
        return;
    }
    for (i = 0; i < D_8015E320; i++) {
        if (strstr(D_8015E328[i].name, titleCardGameFileTemplate) == D_8015E328[i].name) {
            if (!strcmp(D_8015E328[i].name, titleCardFileTemplate)) {
                mSettingsExist = 1;
            } else {
                strcpy(D_8015E328[i].name, D_8015E328[i].title);
                BFS(&D_8015E588, i);
                mNumSyphonFiles++;
            }
        }
        n = (D_8015E328[i].size + 0x1FFF) / 0x2000;
        D_8015E328[i].size = n;
        D_8015E5F8 += n;
    }
    *(int32_t *)(mData + 0x9A7C) = 0;
}
