/* EGSAnimHMDCreate: ported from SF2 src/recovered/overlay_sweep_round10.c (SF2 INIT 0x80166A70, 408 bytes; SF2 main 666d24b)
 * onto its normalized-shape SF3 INIT +0xE474 twin; SF3 starts the record at intensity
 * 143 (0x8F) instead of 128. */
#include "sf2/recovered.h"

/* EGSAnimHMDCreate: Allocates and initialises an animated HMD record: links it to its master animation, clears its state bitfields and creates its frame. */
int32_t EGSAnimHMDCreate(void *model, int32_t animations, int32_t unused, uint8_t shaded, void **out, int32_t link)
{
    typedef struct { int32_t x, y, z, pad; } SfHmdBoxCorner;
    typedef struct {
        SfHmdBoxCorner min;
        SfHmdBoxCorner max;
        uint32_t opaque20[2];
        uint32_t flags;
    } SfHmdMaster;
    typedef struct {
        uint32_t word0;
        int16_t scale[3];
        int16_t pad0a;
        int16_t rotation[3];
        int16_t pad12;
    } SfHmdState;
    typedef struct {
        uint32_t word0;
        uint32_t word4;
        uint8_t byte8;
        uint8_t intensity;
        uint8_t byte10;
        uint8_t byte11;
        void *frame;
        SfHmdMaster *master;
        uint32_t half20 : 16;
        uint32_t byte22 : 8;
        uint32_t bit24 : 1;
        uint32_t bits25 : 7;
        uint32_t word24;
        SfHmdState *hmd;
        uint32_t opaque20[2];
        uint32_t word40;
    } SfHmdAnim;
    extern SfHmdBoxCorner hmdMin;
    extern SfHmdBoxCorner hmdMax;
    extern SfHmdMaster *FindMasterAnim(void *model, SfHmdAnim *anim, int32_t flags);
    extern void EGSAnimHMDLink(SfHmdAnim *anim, void *model, int32_t animations, int32_t link);
    SfHmdAnim *anim;
    SfHmdState *hmd;
    SfHmdMaster *master;

    anim = EGSMemMalloc(sizeof(SfHmdAnim));
    hmd = EGSMemMalloc(sizeof(SfHmdState));
    master = FindMasterAnim(model, anim, 0x400000);
    if (!shaded)
        master->flags |= 0x2000000;
    master->min = hmdMin;
    master->max = hmdMax;
    EGSFrameCreateWithNode(&anim->frame, 0);
    anim->intensity = 143;
    anim->word0 = 0;
    anim->word4 = 0;
    anim->byte8 = 0;
    anim->byte10 = 0;
    anim->byte11 = 0;
    anim->master = master;
    anim->half20 = 0;
    anim->byte22 = 0;
    anim->bit24 = 0;
    anim->bits25 = 0;
    anim->word40 = 0;
    hmd->scale[2] = 500;
    hmd->scale[1] = 500;
    hmd->scale[0] = 500;
    hmd->pad0a = 0;
    hmd->rotation[2] = 0;
    hmd->rotation[1] = 0;
    hmd->rotation[0] = 0;
    hmd->word0 = 0;
    anim->hmd = hmd;
    EGSAnimHMDLink(anim, model, animations, link);
    *out = anim;
    return 0;
}
