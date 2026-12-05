/* iObjectSoundBlockLoopCallback: ported from SF2 src/recovered/sf2_sweep_round3.c (iObjectSoundBlockLoopCallback, SF2 0x800453C4, 888 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin. Name from the SF2 twin and the existing SF3 linker label. */
#include "sf2/recovered.h"

/* SYPHON.MAP iObjectSoundBlockLoopCallback. Starts the looping sound on the
 * live members of a sound block (all of them, or only the one nearest the
 * player) and re-queues itself every five ticks. */
void iObjectSoundBlockLoopCallback(uint8_t *block)
{
#define ALIVE(g) (*(int16_t *)(*(uint8_t **)((g) + 0x18) + 8) > 0 || (g)[0x26] == 7 || (g)[0x26] == 0x11 || (gameObjectsInfo + *(int16_t *)((g) + 2) * 0x4C)[0x2A] == 0x1F)
    extern uint8_t *gPlayerInfo;
    extern void ObjectIDGetPosition(int16_t id, int32_t *pos);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *a, int32_t *b, int32_t *dist);
    extern void ObjectSndGenStart(int32_t snd, int32_t arg, uint8_t *gobj);
    extern void ObjectSndGenStop(int32_t snd, uint8_t *gobj);
    extern void SysExeTickQueueTimer(void (*cb)(uint8_t *), int32_t ticks, uint8_t *arg);
    struct { int32_t v[4]; } pos;
    struct { int32_t v[4]; } player;
    int32_t dist;
    int32_t bestId;
    int32_t best;
    int32_t active;
    int32_t count;
    int32_t i;
    uint8_t *gobj;

    bestId = -1;
    if (*(int32_t *)(block + 4) == 0) return;
    best = 0x7FFFFFFF;
    player = *(typeof(player) *)*(uint8_t **)(gPlayerInfo + 0xC);
    active = 0;
    count = *(int32_t *)(block + 4);
    for (i = 0; i < count; i++) {
        gobj = (uint8_t *)gGobjArray[((int32_t *)(block + 8))[i]];
        ObjectIDGetPosition(((int32_t *)(block + 8))[i], pos.v);
        EGSGeometry_GetFuzzyXZDistancePoint2Point(player.v, pos.v, &dist);
        if ((gobj[0] & 0x40) && ALIVE(gobj)) {
            if (*(int32_t *)block >= 2) {
                if (active == *(int32_t *)block) continue;
                if (!(gobj[1] & 0x7F)) {
                    ObjectSndGenStart(*(int32_t *)(block + 0x38), *(int32_t *)(block + 0x3C), gobj);
                }
            } else if (dist < best) {
                bestId = ((int32_t *)(block + 8))[i];
                best = dist;
            }
            if (gobj[1] & 0x7F) {
                active++;
            }
        }
        if ((gobj[1] & 0x7F) && !(gobj[0] & 0x40) && ALIVE(gobj)) {
            ObjectSndGenStop(*(int32_t *)(block + 0x38), gobj);
        }
    }
    if (*(int32_t *)block == 1 && bestId != -1) {
        if (active > 0) {
            for (i = 0; i < count; i++) {
                gobj = (uint8_t *)gGobjArray[((int32_t *)(block + 8))[i]];
                if (*(int16_t *)(gobj + 2) != bestId && (gobj[1] & 0x7F)) {
                    ObjectSndGenStop(*(int32_t *)(block + 0x38), gobj);
                }
            }
        }
        gobj = (uint8_t *)gGobjArray[bestId];
        if (!(gobj[1] & 0x7F)) {
            ObjectSndGenStart(*(int32_t *)(block + 0x38), *(int32_t *)(block + 0x3C), gobj);
        }
    }
    SysExeTickQueueTimer(iObjectSoundBlockLoopCallback, 5, block);
#undef ALIVE
}
