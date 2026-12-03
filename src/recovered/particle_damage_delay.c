#include "sf3/recovered.h"

/* ParticleDamageDelay: SF2 SYPHON.MAP name by position (ParticleStart, ParticleDamageDelay, ParticleTaserRetract in both
 * games; SF3 484 vs SF2 480 bytes). Returns the hit delay (in frames) for game object id from the distance between its
 * weapon tip (WeaponGetTip) and pos: (distance - 512) >> 9, or distance >> 7 for object types 24 and 27, clamped at 0.
 * Returns 0 for type 16, for objects not in states 1/2 (+38), for non-player objects without bit 7 of their first
 * collision word, and for players in a vehicle/override mode (+540) using types 11, 20, 21, 22 or 38. */
/* Inline helper (name is a guess): weapon/damage types a player in mode +540 ignores. */
static inline uint8_t iParticleTypeIsShielded(int32_t type)
{
    return type == 22 || (uint32_t)(type - 20) < 2 || type == 11 || type == 38;
}

int32_t ParticleDamageDelay(int32_t id, int32_t *pos)
{
    extern uint8_t **gGobjArrayP __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info; /* name is a guess (second player info pointer) */
    extern void WeaponGetTip(uint8_t *gobj, int32_t *tip);
    uint8_t *gobj = gGobjArrayP[id];
    int32_t type;
    int32_t tip[4];
    int32_t dist;
    int32_t delay;

    if (gobj == gPlayerInfo || gobj == gPlayer2Info)
        type = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    else
        type = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
    if ((gobj == gPlayerInfo || gobj == gPlayer2Info) && *(int32_t *)(*(uint8_t **)(gobj + 32) + 540) != 0) {
        if (iParticleTypeIsShielded(type))
            return 0;
    }
    if (type == 16)
        return 0;
    if ((uint32_t)(gobj[38] - 1) >= 2)
        return 0;
    if (gobj != gPlayerInfo && gobj != gPlayer2Info && !(**(uint32_t **)(gobj + 28) & 0x80))
        return 0;
    WeaponGetTip(gobj, tip);
    EGSGeometry_GetFuzzyDistancePoint2Point(tip, pos, &dist);
    if (type != 24 && type != 27)
        delay = (dist - 512) >> 9;
    else
        delay = dist >> 7;
    if (delay < 0)
        delay = 0;
    return delay;
}