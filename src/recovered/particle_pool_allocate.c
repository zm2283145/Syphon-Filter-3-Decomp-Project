#include "sf3/recovered.h"

/* ParticlePoolAllocate 0x8006F2F4 (968 bytes): SF2 prototype SYPHON.MAP name. Fresh C from the SF3
 * disassembly (copilot round 9). Takes a particle from the free pool and initialises it. Keys: the
 * packed colour/flags word is modelled with bitfields; built with -G8 for the gp-relative globals.
 * Field names are guesses. */
typedef struct SfPpPart {
    uint8_t pad00[0x1C];
    struct SfPpPart *link;
    uint32_t rgb : 24;
    uint32_t active : 1;
    uint32_t cameras : 2;
    uint32_t rest : 5;
    int16_t angle;
    int16_t life;
    uint8_t b28;
    uint8_t idx;
    uint8_t pad2a[76 - 0x2A];
} SfPpPart;
typedef struct {
    uint8_t pad00[0x1C];
    SfPpPart *link;
    uint32_t rgb : 24;
    uint32_t active : 1;
    uint32_t cameras : 2;
    uint32_t rest : 5;
    int16_t angle;
    int16_t life;
    uint8_t b28;
    uint8_t idx;
    uint8_t pad2a[116 - 0x2A];
} SfPpRec;
typedef struct {
    SfPpPart *first;
    uint8_t pad04[60 - 4];
} SfPpGroup;
uint8_t *ParticlePoolAllocate(int32_t count, int32_t flags, int32_t size)
{
    extern int32_t D_801224B4;
    extern int16_t numActiveGroups;
    extern int16_t numGroups;
    extern int16_t D_80122510;
    extern SfPpGroup *particleGroupPool;
    extern int32_t particleInitFlag;
    extern int16_t numActiveParticles;
    extern int32_t particleInitLife;
    extern int16_t D_80122550;
    extern SfPpRec D_801332C0[];
    extern void particleGroupAdd(uint8_t *group);
    SfPpGroup *found = 0;
    int32_t first = -1;
    SfPpPart *last = 0;
    SfPpPart *p;
    int32_t i;
    int32_t j;
    int32_t total;
    int32_t shift;
    uint32_t f;

    D_801224B4 = 0;
    if (flags == 0) {
        if (numActiveGroups < numGroups) {
            for (i = 0; i < numGroups; i++) {
                if (++D_80122510 >= numGroups)
                    D_80122510 = 0;
                if (particleGroupPool[D_80122510].first == 0) {
                    found = &particleGroupPool[D_80122510];
                    break;
                }
            }
        }
    } else {
        found = (SfPpGroup *)flags;
    }
    if (found != 0) {
        if (!(particleInitFlag & 0x200000) && count >= 4) {
            total = numActiveParticles + count;
            if (total >= 91) {
                shift = 1;
                if (count >= 9 && total >= 97)
                    shift = 2;
                count >>= shift;
                particleInitLife = (particleInitLife >> shift) | 1;
            }
        }
        for (i = D_80122550 & 0xFFFE; i < 119; i += 2) {
            if (D_801332C0[i].life != -0x8000 || D_801332C0[i].cameras != 0)
                continue;
            if (first < 0)
                first = i;
            else
                last->link = (SfPpPart *)&D_801332C0[i];
            if (size > 0 && count >= 3 && D_801332C0[i + 1].life == -0x8000) {
                p = (SfPpPart *)&D_801332C0[i];
                p->idx = i;
                p->active = 0;
                p->cameras = 3;
                for (j = 0; j < 2; j++) {
                    p->link = p + 1;
                    p = p + 1;
                    p->idx = i;
                    p->active = 1;
                    p->cameras = j + 1;
                }
                last = p;
                D_801224B4 += 2;
                count -= 3;
            } else {
                D_801332C0[i].active = 0;
                D_801332C0[i].cameras = 0;
                D_801332C0[i].idx = i;
                D_801224B4++;
                last = (SfPpPart *)&D_801332C0[i];
                if (--count <= 0)
                    break;
                if (D_801332C0[i + 1].life != -0x8000)
                    continue;
                last->link = (SfPpPart *)((uint8_t *)D_801332C0 + (i + 1) * 116);
                last = last->link;
                count--;
                D_801332C0[i + 1].active = 0;
                D_801332C0[i + 1].cameras = 0;
                D_801332C0[i + 1].idx = i + 1;
                D_801224B4++;
            }
            if (count <= 0)
                break;
        }
        if (first < 0)
            return 0;
        if (flags == 0) {
            last->link = 0;
            particleGroupAdd((uint8_t *)found);
        } else {
            last->link = found->first;
        }
        found->first = (SfPpPart *)&D_801332C0[first];
        if (D_80122550 < i)
            D_80122550 = i;
    }
    numActiveParticles += D_801224B4;
    return (uint8_t *)found;
}
