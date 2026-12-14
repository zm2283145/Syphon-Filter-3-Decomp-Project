/* DamageGasCloud (SYPHON.MAP): starts a gas-grenade cloud - initial radius damage, hiss sound,
 * smoke/fire particles - and queues iDamageGasCloudCB with the cloud state in mGasDamageInfo. */
#include "sf3/recovered.h"

/* DamageGasCloud: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x8008C8E8); symbols relocated to SF3 addresses. SF3 changes: multiplayer (gMultiPlayerFlag, lui-addressed via --absolute-externs) forces the non-poison damage, one colour 0x5EAAB0 for both kinds, hiss sound ids 45..47. */

void DamageGasCloud(int32_t owner, int32_t *position, uint8_t landed, int32_t poison)
{
    typedef struct { int32_t words[4]; } SfDamageVector;
    typedef struct SfGasCloudInfo {
        int32_t position_00[3];
        int32_t pad_0c;
        int32_t owner_10;
        uint32_t time_14;
        int32_t damage_18;
        int32_t poison_1c;
        uint8_t landed_20;
    } SfGasCloudInfo;
    extern SfGasCloudInfo mGasDamageInfo;
    extern const SfDamageVector D_8010D684;
    extern int32_t gasCloudSoundID;
    extern uint8_t gMultiPlayerFlag;
    extern void iDamageGasCloudCB(uint8_t *cloud);
    extern void DamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer,
                             int32_t type, int32_t flags);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    extern void ParticleExplosion(int32_t owner, int32_t *position, int32_t *velocity, int32_t size, int32_t flags);
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t size, uint32_t color, int32_t a, int32_t b,
                             int32_t c);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    SfDamageVector velocity = D_8010D684;
    uint32_t color;
    int32_t damage;

    if (gMultiPlayerFlag != 0 || poison == 0) {
        color = 0x5EAAB0;
        damage = 0x7FFF;
    } else {
        color = 0x5EAAB0;
        damage = -2;
    }
    DamageRadius(owner, position, damage, 384, 384, 19, 1);
    SysPlaySong(1, gasCloudSoundID, 0, position);
    gasCloudSoundID++;
    if (gasCloudSoundID >= 48) {
        gasCloudSoundID = 45;
    }
    NPCSoundGobj(1, owner, position, 960);
    ParticleExplosion(-1, position, velocity.words, 1024, 0);
    ParticleFire(-1, position, 5120, color, 0, 200, 0);
    mGasDamageInfo.position_00[0] = position[0];
    mGasDamageInfo.position_00[1] = position[1];
    mGasDamageInfo.position_00[2] = position[2];
    mGasDamageInfo.owner_10 = owner;
    mGasDamageInfo.time_14 = 195;
    mGasDamageInfo.damage_18 = damage;
    mGasDamageInfo.poison_1c = poison;
    mGasDamageInfo.landed_20 = landed;
    SysExeTickQueueTimer(iDamageGasCloudCB, 5, &mGasDamageInfo);
}
