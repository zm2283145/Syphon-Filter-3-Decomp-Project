#include "sf3/recovered.h"

/* DamageExplosion (SYPHON.MAP name; SF3 adds the type-666 big explosion and level-10 radius/height cases; rdata 0x8010D684 = velocity + shake initialisers; built with -fno-cse-skip-blocks: with it the level-10 constant and the big flag are re-loaded per test as in retail, plain -O2 keeps them in s7/s4) */

/* DamageExplosion (SYPHON.MAP; SF3 version of the SF2 matched source damage_explosion.c). SF3 additions: type 666
 * is a big explosion (radius 1600, the damage centre raised by 320 for the single-player DamageRadius call, then
 * treated as type 0); non-player owners get radius 640 on level 10 (gSysInfo) else 480; on level 10 the damage
 * centre is raised by 96 as well. Local names are authored. */

void DamageExplosion(int32_t owner, int32_t *position, int32_t type)
{
    typedef struct { int32_t words[4]; } SfDamageVector;
    extern const SfDamageVector D_8010D684, D_8010D694;
    extern uint8_t *gPlayerGobj1[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerGobj2[] __asm__("gPlayerInfo+0x594");
    extern uint8_t *gPlayerCamera1[] __asm__("gPlayerInfo+0xF8");
    extern uint8_t *gPlayerCamera2[] __asm__("gPlayerInfo+0x68C");
    extern uint32_t gExplosiveDamageBits[] __asm__("gWeaponInfo+0x474");
    extern int16_t gLevelNum __asm__("gSysInfo");
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t npcGrenadeLandedCheck;
    extern void WeaponDoFiredCallback(int32_t owner, int32_t event);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern void MultiPlayerDamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer,
                                        int32_t type, int32_t flags);
    extern int32_t DamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer,
                                int32_t type, int32_t flags);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    extern void ParticleExplosion(int32_t owner, int32_t *position, int32_t *velocity, int32_t size, int32_t flags);
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t size, int32_t color, int32_t a, int32_t b,
                             int32_t c);
    extern void GameCameraShakeStart(uint8_t *camera, int32_t a, int32_t b, int32_t c, int32_t *shake, int32_t d,
                                     int32_t *position);
    SfDamageVector velocity = D_8010D684;
    SfDamageVector shake = D_8010D694;
    int32_t hits;
    uint8_t big;
    int32_t inner;
    int32_t outer;
    int32_t damage;

    hits = 0;
    big = 0;
    if (type == 666) {
        inner = 1600;
        outer = 1600;
        big = 1;
        type = 0;
    } else {
        inner = 640;
        outer = 640;
    }
    if (type) {
        WeaponDoFiredCallback(owner, 31);
        if (owner != -1) {
            if (owner == ((int16_t *)gPlayerGobj1[0])[1] ||
                (gMultiPlayerFlag && owner == ((int16_t *)gPlayerGobj2[0])[1]) || gLevelNum == 10) {
                inner = 640;
                outer = 640;
            } else {
                inner = 480;
                outer = 480;
            }
        }
        SysPlaySong(1, 19, 0, position);
    }
    if (gMultiPlayerFlag) {
        damage = 0x7FFF;
        if (type == 3) damage = 1200;
        MultiPlayerDamageRadius(owner, position, damage, inner, outer, 18, 1);
    } else {
        if (big) position[1] += 320;
        if (gLevelNum == 10) position[1] += 96;
        damage = (gExplosiveDamageBits[0] >> 6) & 0x3FF;
        if (damage == 1022) damage = -2;
        hits = DamageRadius(owner, position, damage, inner, outer, 18, 1);
        if (big) position[1] -= 320;
        if (gLevelNum == 10) position[1] -= 96;
    }
    NPCSoundGobj(1, owner, position, 32000);
    if (hits > 0 || !type)
        ParticleExplosion(666, position, velocity.words, 4096, 1);
    else
        ParticleExplosion(-1, position, velocity.words, 4096, 1);
    if (hits > 0) ParticleFire(-1, position, 4096, -1, 0, 0, 20);
    GameCameraShakeStart(gPlayerCamera1[0], 0, 5, 1, shake.words, 0, position);
    if (gMultiPlayerFlag) GameCameraShakeStart(gPlayerCamera2[0], 0, 5, 1, shake.words, 0, position);
    if (type) {
        uint8_t check = npcGrenadeLandedCheck;
        if (owner == ((int16_t *)gPlayerGobj1[0])[1] ||
            (gMultiPlayerFlag && owner == ((int16_t *)gPlayerGobj2[0])[1])) {
            npcGrenadeLandedCheck = check & ~1;
        } else {
            npcGrenadeLandedCheck = check & ~2;
        }
    }
}