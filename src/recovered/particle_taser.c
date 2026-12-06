#include "sf3/recovered.h"

/* SF3 MAIN 0x8007061C (796 bytes). ParticleTaser: SF2 prototype SYPHON.MAP name (0x8006B1C0, unique best opcode-shape twin,
 * ratio 0.894). Own SF3 reconstruction following the SF1 decomp's ParticleTaser (zm2283145 SF1 project,
 * src/recovered/counterpart_matches.c, SF1 0x8004D278). SF3 differences: the shooter gobj and the wire end point are
 * parameters; the target gobj comes from the gGobjArray pointer table; the target bone position only sets
 * taserTargetOffset (end point minus bone, zero without a target) and the wire is aimed and measured from the tip to
 * the end point; scope mode from the shooter's +0x20 record (+0x21C); particleInitFlag 0x2200020; ParticleStart(32, 4,
 * 1) returns the group (no separate pool allocation) with SF3's group fields (+47, +56, +36); the light switch also
 * sets mPointSrcLights; the player anim byte comes from shooter +0x14 (+0x48). Taser record names follow the SF1
 * placeholders (SfTaser*). */
void ParticleTaser(uint8_t *shooter, int32_t *pos)
{
    typedef struct SfTaserVec { int32_t x, y, z, pad; } SfTaserVec;
    typedef struct SfTaserBone { uint8_t pad_00[20]; int32_t x, y, z; } SfTaserBone;
    extern int16_t sfTaserTargetId[] __asm__("gTaserGobjID");
    extern uint8_t **sfTaserGobjs[] __asm__("gGobjArray");
    extern SfTaserVec SfTaserTip;
    extern SfTaserVec SfTaserTipStart;
    extern int32_t SfTaserDirection[4];
    extern int32_t taserTargetOffset[3];
    extern int16_t SfTaserLength;
    extern int16_t SfTaserLengthStart;
    extern int16_t SfTaserSegments;
    extern uint8_t *SfTaserGroup;
    extern uint8_t *taserShooterGobj;
    extern uint8_t SfTaserPlayerAnim;
    extern uint8_t taserScopeMode;
    extern uint8_t taserTargetBone;
    extern int16_t particleTaserState;
    extern int32_t particleInitFlag;
    extern int32_t D_80136974[];
    extern int32_t mPointSrcLights[];
    extern int32_t WeaponGetTip(uint8_t *gobj, int32_t *tip);
    extern int32_t sf_taser_fuzzy_distance(void *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void sf_taser_point_params(void *light, int32_t scale, int32_t color) __asm__("EGSDisplayPointSourceParams");
    extern void sf_taser_point_on(void *light) __asm__("EGSDisplayPointSourceOn");
    extern void sf_taser_set_position(int32_t frame, int32_t relative, void *pos) __asm__("EGSFrameSetPosition");
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitDirection(int32_t *dir, int32_t a1, int32_t a2);
    extern uint8_t *ParticleStart(int32_t count, int32_t kind, int32_t flags);
    SfTaserVec dir;
    SfTaserVec target;
    int32_t dist;
    uint8_t *gobj = 0;
    uint8_t *group;
    SfTaserBone *bone;
    int32_t mode;

    if (sfTaserTargetId[0] >= 0)
        gobj = sfTaserGobjs[0][sfTaserTargetId[0]];
    WeaponGetTip(shooter, &SfTaserTip.x);
    mode = *(int32_t *)(*(uint8_t **)(shooter + 0x20) + 0x21C);
    taserShooterGobj = shooter;
    taserScopeMode = mode;
    if (gobj != 0) {
        bone = (*(SfTaserBone ***)(*(uint8_t **)(gobj + 8) + 24))[taserTargetBone];
        target.x = bone->x;
        target.y = bone->y;
        target.z = bone->z;
        target.y = -target.y;
        taserTargetOffset[0] = pos[0] - target.x;
        taserTargetOffset[1] = pos[1] - target.y;
        taserTargetOffset[2] = pos[2] - target.z;
    } else {
        taserTargetOffset[0] = 0;
        taserTargetOffset[1] = 0;
        taserTargetOffset[2] = 0;
    }
    dir.x = SfTaserTip.x - pos[0];
    dir.y = SfTaserTip.y - pos[1];
    dir.z = SfTaserTip.z - pos[2];
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    sf_taser_fuzzy_distance(&SfTaserTip, pos, &dist);
    if (dist > 2560)
        SfTaserSegments = 128;
    else
        SfTaserSegments = dist / 20;
    SfTaserDirection[0] = -dir.x >> 4;
    SfTaserDirection[1] = -dir.y >> 4;
    SfTaserDirection[2] = -dir.z >> 4;
    SfTaserLength = dist >> 8;
    if (SfTaserLength < 0)
        SfTaserLength = 0;
    particleInitFlag = 0x2200020;
    SfTaserLengthStart = SfTaserLength;
    ParticleInitEmitterPoint(pos);
    ParticleInitLifeColor(1, 0xFFFFFF);
    ParticleInitDirection(SfTaserDirection, 0, 0);
    group = ParticleStart(32, 4, 1);
    if (group != 0) {
        group[47] = 0;
        *(int32_t *)(group + 56) = 5;
        *(int16_t *)(group + 36) = 0;
        SfTaserTipStart = SfTaserTip;
        particleTaserState = 1;
        SfTaserGroup = group;
        sf_taser_set_position(D_80136974[11], 0, &SfTaserTip);
        sf_taser_point_params(D_80136974, 100, 0xFF0000);
        if (D_80136974[0] == 0) {
            sf_taser_point_on(D_80136974);
            mPointSrcLights[0] = 1;
        }
    }
    SfTaserPlayerAnim = *(uint16_t *)(*(uint8_t **)(shooter + 0x14) + 0x48);
}
