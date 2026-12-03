#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_system.c, SF2 retail 0x800F877C); names from the SF2 SYPHON.MAP. */

void snd_PrepareMovieSound(int32_t volume, int32_t reverb)
{
    typedef struct SfSpuVolume { int16_t left, right; } SfSpuVolume;
    typedef struct SfSpuExtAttr { SfSpuVolume volume; int32_t reverb; int32_t mix; } SfSpuExtAttr;
    typedef struct SfSpuCommonAttr {
        uint32_t mask;
        SfSpuVolume mvol;
        SfSpuVolume mvolmode;
        SfSpuVolume mvolx;
        SfSpuExtAttr cd;
        SfSpuExtAttr ext;
    } SfSpuCommonAttr;
    void SpuSetCommonAttr(SfSpuCommonAttr *attr);
    SfSpuCommonAttr attr;
    int16_t level;
    attr.mask = 0x3c0;
    attr.cd.reverb = reverb != 0;
    attr.cd.mix = 1;
    level = volume * 0x7fff / 127;
    attr.cd.volume.left = level;
    attr.cd.volume.right = level;
    SpuSetCommonAttr(&attr);
}
