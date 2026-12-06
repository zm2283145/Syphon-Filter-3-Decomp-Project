#include "sf3/recovered.h"

/* SF3 MAIN 0x800830B4 (792 bytes). NPCCheckGenerators: SF2 prototype SYPHON.MAP name (0x8007CE6C, opcode-shape ratio 1.000 with
 * the prototype body; unique best). Own SF3 reconstruction following the SF1 decomp's NPCCheckGenerators (zm2283145
 * SF1 project, src/recovered/counterpart_matches.c, SF1 0x8005F834). SF3 differences: first aborts the last generated
 * NPC (NPCAbortGenerator on gGobjArray[generatedID]) once 5 ticks have passed, and returns 0 while generatedID,
 * NPCPopRemoveID or NPCPopAddID is pending; sectors are 64 bytes and the player sector comes from the player camera
 * gobj (+0x1A0); a generator fires when its word has bit 0x8000 and a non-zero count and NPCGenerate returns >= 0 (no
 * count bookkeeping here). Walks the player sector and its neighbours, alternating direction after each spawn. */
int32_t NPCCheckGenerators(void)
{
    typedef struct SfGenLevel { uint8_t pad_00[144]; uint8_t adj[1][16]; } SfGenLevel;
    typedef struct SfGenActivation { int32_t count; uint8_t *gens; } SfGenActivation;
    extern uint32_t sfGenExeTick[] __asm__("gExeTick");
    extern int32_t sfGenSectorCount[] __asm__("gTerrSectorCount");
    extern uint8_t *sfGenTerrSector[] __asm__("gTerrSector");
    extern uint8_t *sfGenLevData[] __asm__("gLevData");
    extern SfGenActivation *sfGenActivation[] __asm__("generatorActivationList");
    extern uint8_t *sfGenInfo[] __asm__("generatorInfo");
    extern uint8_t **sfGenGobjs[] __asm__("gGobjArray");
    extern uint8_t **sfGenPlayerCamera[] __asm__("gPlayerCameraF8");
#define SF_GEN_GABE (*(int16_t *)(sfGenPlayerCamera[0][0] + 0x1A0))
#define SF_GEN_GET_SECTOR(id) ((id) < sfGenSectorCount[0] && (id) >= 0 ? sfGenTerrSector[0] + (id) * 64 : 0)
    extern int16_t generatedID;
    extern uint32_t generatedIDTick;
    extern int16_t NPCPopRemoveID;
    extern int16_t NPCPopAddID;
    extern uint8_t direction;
    extern int32_t NPCGenerate(int32_t generator);
    extern void NPCAbortGenerator(uint8_t *gobj);
    int32_t tried;
    int32_t n;
    uint8_t *adj;
    int32_t i;
    int32_t end;
    int32_t step;
    uint8_t *sector;
    uint8_t *terr;
    int32_t cnt;
    int32_t sectorId;
    SfGenActivation *act;
    int32_t j;
    int32_t g;
    int32_t bit;
    uint32_t w;
    uint8_t *gen;

    if (generatedID >= 0 && sfGenExeTick[0] - generatedIDTick >= 5) {
        NPCAbortGenerator(sfGenGobjs[0][generatedID]);
    }
    if (generatedID >= 0) {
        return 0;
    }
    if (NPCPopRemoveID >= 0) {
        return 0;
    }
    if (NPCPopAddID >= 0) {
        return 0;
    }
    tried = 0;
    i = 0;
    cnt = sfGenSectorCount[0];
    terr = sfGenTerrSector[0];
    adj = ((SfGenLevel *)sfGenLevData[0])->adj[SF_GEN_GABE];
    for (;;) {
        int32_t id = adj[i];
        if (id >= cnt || id < 0 || (uintptr_t)(terr + id * 64) == 0)
            break;
        i++;
    }
    if (!(direction & 1)) {
        n = -1;
        end = i;
        step = 1;
    } else {
        n = i - 1;
        end = -2;
        step = -1;
    }
    for (i = n; i != end; i += step) {
        if (i == -1) {
            sector = SF_GEN_GET_SECTOR(SF_GEN_GABE);
            sectorId = SF_GEN_GABE;
        } else {
            int32_t s = adj[i];
            sector = SF_GEN_GET_SECTOR(s);
            sectorId = adj[i];
        }
        if (sector == 0)
            break;
        act = &sfGenActivation[0][sectorId];
        for (j = 0; j < act->count; j++) {
            if (!(direction & 1))
                g = act->gens[j];
            else
                g = act->gens[act->count - j - 1];
            bit = 1 << (g & 0x1F);
            if (!(tried & bit)) {
                gen = sfGenInfo[0] + g * 16;
                w = *(uint32_t *)gen;
                tried |= bit;
                if ((w & 0x8000) && (w & 0x7FF) && NPCGenerate(g) >= 0) {
                    direction++;
                    return 1;
                }
            }
        }
    }
    return 0;
#undef SF_GEN_GABE
#undef SF_GEN_GET_SECTOR
}
