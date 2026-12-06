/* SF3 retail BIN/INIT.OVL +0xE12C..+0xE3D0: EGSAnimCreateHMDCache (676 bytes); the assembler pads its .text to 688 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* EGSAnimCreateHMDCache (SF2 twin): HMD frame cache with one frame per node. Renamed labels: func_801666F4->EGSFrameLinkParent. */
/* SF2 include/sf/recovered.h type (not in the SF3 include tree): a short rotation matrix with translation. */
typedef struct SfSpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSpMatrix;

/* EGSAnimCreateHMDCache: Builds the HMD frame cache: allocates the cache header and n entries (or uses the animation itself when n is 0, with the player's HMD as fallback model and a new root frame), and for each entry creates one frame per HMD node from the node's transposed rotation and translation, then links every frame to its parent node frame or the root. */
void EGSAnimCreateHMDCache(struct HmdHdr { int32_t f0; int32_t count; int32_t off; int32_t fc; struct HmdCache { int32_t count; struct HmdCacheEntry { int32_t f0; SfFrame **frames; SfAddress f8; uint8_t pad0c[0x30]; } *entries; } *cache; uint8_t pad14[0x10]; int32_t data[1]; } *hdr, struct HmdAnim { uint8_t pad00[0xc]; SfFrame *root; uint8_t pad10[8]; SfFrame **frames; uint8_t pad1c[8]; SfAddress f24; } *anim, int32_t n)
{
    struct HmdNode { int32_t size; uint8_t pad04[0xc]; int16_t r[3][3]; int16_t t[3]; uint8_t pad28[0x10]; int16_t parent; int16_t pad3a; SfFrame *frame; };
    struct PI8 { uint8_t pad[0x10]; struct PI10 { uint8_t pad[0x20]; struct HmdHdr *hdr; } *p10; };
    struct PI { uint8_t pad[8]; struct PI8 *p8; };
    extern struct PI *gPlayerInfoP __asm__("gPlayerInfo");
    extern void EGSFrameCreateWithNode(SfFrame **frame, int32_t a);
    extern int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent);
    extern void EGSFrameSetMatrixParent(SfFrame *frame, SfSpMatrix *m);
    SfSpMatrix m;
    SfFrame *root;
    struct HmdCache *cache;
    struct HmdCacheEntry *entries;
    struct HmdNode *node;
    SfFrame **frames;
    int32_t i, j;

    cache = (struct HmdCache *)EGSMemMalloc(8);
    entries = (struct HmdCacheEntry *)EGSMemMalloc(n * sizeof(struct HmdCacheEntry));
    root = anim->root;
    if (n != 0) {
        cache->count = n;
        cache->entries = entries;
        hdr->cache = cache;
    }
    if (root == 0) {
        hdr = gPlayerInfoP->p8->p10->hdr;
        EGSFrameCreateWithNode(&root, 0);
    }
    for (i = 0; n != 0 ? i < n : i < 1; i++) {
        frames = (SfFrame **)EGSMemMalloc(hdr->count * 4);
        if (n != 0) {
            struct HmdCacheEntry *e = &entries[i];
            e->f0 = 0;
            e->frames = frames;
            e->f8 = EGSMemMalloc(hdr->count * 8);
        } else {
            anim->frames = frames;
            anim->f24 = EGSMemMalloc(hdr->count * 8);
        }
        { int32_t o = hdr->off * 4; node = (struct HmdNode *)(o + (int32_t)hdr + 0x24); }
        for (j = 0; j < hdr->count; j++) {
            m.m[0][0] = node->r[0][0];
            m.m[1][0] = node->r[0][1];
            m.m[2][0] = node->r[0][2];
            m.m[0][1] = node->r[1][0];
            m.m[1][1] = node->r[1][1];
            m.m[2][1] = node->r[1][2];
            m.m[0][2] = node->r[2][0];
            m.m[1][2] = node->r[2][1];
            m.m[2][2] = node->r[2][2];
            m.t[0] = node->t[0];
            m.t[1] = node->t[1];
            m.t[2] = node->t[2];
            EGSFrameCreateWithNode(&frames[j], 0);
            node->frame = frames[j];
            EGSFrameSetMatrixParent(frames[j], &m);
            node = (struct HmdNode *)((uint8_t *)node + node->size);
        }
        { int32_t o = hdr->off * 4; node = (struct HmdNode *)(o + (int32_t)hdr + 0x24); }
        for (j = 0; j < hdr->count; j++) {
            EGSFrameLinkParent(frames[j], node->parent >= 0 ? frames[node->parent] : root);
            node = (struct HmdNode *)((uint8_t *)node + node->size);
        }
    }
}
