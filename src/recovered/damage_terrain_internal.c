#include "sf3/recovered.h"

/* iDamageTerrain: SYPHON.MAP name by position (after DamageDeathCAS) with the SF2 callees; 0x8008EBFC (new weapon-type-18 case) is named iDamageTerrainType18 as a GUESS. */

/* iDamageTerrain: SYPHON.MAP name by position (after DamageDeathCAS) with the SF2 callees ParticleGrenadeLauncher,
 * ParticleTearGasLauncher, ParticleTracer, iDamagePacketAlloc, ParticleDamageDelay and iDamageShowParticle; SF3 adds
 * a weapon-type-18 case calling 0x8008EBFC (iDamageTerrainType18, GUESSED name). The packet view matches
 * damage_packet_alloc.c (byte +0x1C is the delay/used count). */
typedef struct SfDamageTerrainPacket {
    int32_t x_00;
    int32_t z_04;
    int16_t y_08;
    int16_t dir_0a[3];
    int16_t gobj_10;
    int16_t pad_12;
    int16_t index_14;
    int16_t pad_16;
    int32_t effect_18;
    uint32_t delay_1c : 8;
    uint32_t next_1d : 8;
    uint32_t pending : 1;
    uint32_t rest : 15;
} SfDamageTerrainPacket;

extern void iDamageTerrainType18(int32_t index, int32_t *point, int32_t c);
extern short *ParticleGrenadeLauncher(int32_t index, int32_t *point);
extern void ParticleTearGasLauncher(int32_t index, int32_t *point);
extern void ParticleTracer(uint8_t *gobj, int32_t *point, int32_t c);
extern SfDamageTerrainPacket *iDamagePacketAlloc(void);
extern int32_t ParticleDamageDelay(int32_t index, int32_t *point);
extern void iDamageShowParticle(int32_t index, int32_t b, int32_t effect, int32_t *point, int32_t *dir);

void iDamageTerrain(int32_t index, uint8_t *gobj, int32_t type, int32_t *point, int32_t unused, int32_t *dir, int32_t effect)
{
    SfDamageTerrainPacket *packet;

    if (type == 18) {
        iDamageTerrainType18(index, point, 0);
    } else if (type == 24) {
        ParticleGrenadeLauncher(index, point);
    } else if (type == 27) {
        ParticleTearGasLauncher(index, point);
    } else if (effect == 25) {
        ParticleTracer(gobj, point, 0);
    } else {
        packet = iDamagePacketAlloc();
        if (packet != 0 && index >= 0) {
            packet->delay_1c = ParticleDamageDelay(index, point) + 1;
            packet->pending = 0;
            packet->effect_18 = effect;
            packet->gobj_10 = -1;
            packet->index_14 = index;
            packet->x_00 = point[0];
            packet->y_08 = point[1];
            packet->z_04 = point[2];
            packet->dir_0a[0] = dir[0];
            packet->dir_0a[1] = dir[1];
            packet->dir_0a[2] = dir[2];
            ParticleTracer(gobj, point, 0);
        } else {
            iDamageShowParticle(index, 0, effect, point, dir);
        }
    }
}