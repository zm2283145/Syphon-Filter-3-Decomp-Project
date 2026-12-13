#include <stdint.h>

/* ParticleUpdateTaser (SF3 0x80070938, 2712 bytes): per-frame update of the taser arc particle chain.
 * Name from the SF2 counterpart (SF2 0x8006B4A8 ParticleUpdateTaser; SF2 has no matched source for it).
 * Fresh SF3 C, finished from a Copilot draft (codex-aim-round26 particle_update_taser_draft-v14.c).
 * Natural C, no forcing. KEY: the wave magnitude is stored first and waveX is read back from it
 * ('SfTaserWaveMagnitude = segments * 2; waveX = SfTaserWaveMagnitude;'), which gives retail's v1 copy
 * and register numbering. Flags: --dont-force-G0 --expand-div, absolute externs gTaserGobjID, gGobjArray,
 * gSystemTick, gPlayerInfo. */

typedef struct { int32_t x, y, z, pad; } TaserVector;
typedef struct TaserParticle TaserParticle;
typedef struct {
    uint8_t pad00[4];
    int16_t depth;
    uint8_t pad06[6];
    uint32_t color0, xy0, color1, xy1;
} TaserLine;
struct TaserParticle {
    uint8_t pad00[28];
    TaserParticle *next;
    uint8_t pad20[6];
    int16_t life;
    uint8_t pad28[8];
    TaserLine line;
};
typedef struct {
    TaserParticle *first;
    uint8_t pad04[42];
    int8_t depthBias;
} TaserGroup;

extern int16_t particleTaserState;
extern uint8_t *taserShooterGobj;
extern int16_t gTaserGobjID;
extern uint8_t **gGobjArray;
extern uint8_t *gPlayerInfo[];
extern TaserVector SfTaserTip, SfTaserTipStart;
extern int32_t SfTaserDirection[4];
extern uint8_t D_80136974[];
extern TaserGroup *SfTaserGroup;
extern int16_t SfTaserLength, SfTaserLengthStart, SfTaserSegments;
extern int32_t SfTaserWaveMagnitude, SfTaserWaveDrift, SfTaserWavePhase;
extern int32_t gSystemTick;
extern uint8_t SfTaserPlayerAnim;
extern int16_t numActiveParticles;

extern void ParticleTaserGetDestination(uint8_t *target, TaserVector *out);
extern void GTEMath_VectorNormal(TaserVector *input, TaserVector *out);
extern int32_t rand(void);
extern void EGSDisplayPointSourceParams(void *light, int32_t radius, int32_t color);
extern void NPCSoundGobj(int32_t sound, int32_t id, int32_t arg, int32_t arg2);
extern int32_t rsin(int32_t angle);
extern int32_t rcos(int32_t angle);
extern void ParticleFree(TaserGroup *group, TaserParticle *particle, TaserParticle *previous);
extern void EGSDisplayTransformWorldToScreen(TaserVector *point, TaserVector *out);
extern void *ParticleHitWall(int32_t id, TaserVector *point, int32_t *direction, int32_t color);

void ParticleUpdateTaser(uint8_t *unusedGroup)
{
    TaserParticle *previous = 0;
    uint8_t *target = 0;
    int32_t color = 100;
    int32_t index = 0;
    TaserVector screen;
    TaserVector last;
    TaserVector point;
    TaserVector direction;
    TaserParticle *particle;
    TaserLine *line;
    int16_t remaining;
    int32_t x, y, z;
    int32_t arcPhase, arcStep;
    int32_t waveX, waveY;
    int32_t wavePhase, spiralPhase, waveStep;
    int32_t xAmplitude, yAmplitude;
    int32_t vertical, ripple, verticalRipple;
    int32_t oldDepth, depth, brightness;

    if (particleTaserState != 3 && *(int16_t *)(*(uint8_t **)(taserShooterGobj + 24) + 8) <= 0)
        particleTaserState = 3;
    if (gTaserGobjID >= 0)
        target = gGobjArray[gTaserGobjID];
    if (particleTaserState != 3)
        ParticleTaserGetDestination(target, &SfTaserTipStart);
    direction.x = SfTaserTip.x - SfTaserTipStart.x;
    direction.y = SfTaserTip.y - SfTaserTipStart.y;
    direction.z = SfTaserTip.z - SfTaserTipStart.z;
    GTEMath_VectorNormal(&direction, &direction);
    SfTaserDirection[0] = -direction.x >> 4;
    SfTaserDirection[1] = -direction.y >> 4;
    SfTaserDirection[2] = -direction.z >> 4;
    EGSDisplayPointSourceParams(D_80136974, rand() % 64 + 90, ((rand() & 127) + 127) << 16);
    particle = SfTaserGroup->first;
    point = SfTaserTip;
    remaining = SfTaserLengthStart;
    if (remaining > 0) {
        int32_t segments;
        remaining--;
        arcPhase = 512;
        arcStep = ((SfTaserLength - remaining) << 5) / SfTaserLength;
        segments = SfTaserSegments;
        SfTaserLengthStart = remaining;
        waveY = 0;
        SfTaserWaveMagnitude = segments * 2;
        waveX = SfTaserWaveMagnitude;
        SfTaserWaveDrift = 0;
        SfTaserWavePhase = 0;
        SfTaserTipStart.x = remaining * SfTaserTip.x / SfTaserLength + (SfTaserLength - remaining) * SfTaserTipStart.x / SfTaserLength;
        SfTaserTipStart.y = remaining * SfTaserTip.y / SfTaserLength + (SfTaserLength - remaining) * SfTaserTipStart.y / SfTaserLength;
        SfTaserTipStart.z = remaining * SfTaserTip.z / SfTaserLength + (SfTaserLength - remaining) * SfTaserTipStart.z / SfTaserLength;
        if (particleTaserState == 3) {
            SfTaserLengthStart = 0;
        } else if (remaining <= 0) {
            int32_t playerId;
            SfTaserWaveDrift = waveX + segments;
            if ((rand() & 3) == 0)
                SfTaserWaveDrift = -SfTaserWaveDrift;
            playerId = *(int16_t *)(gPlayerInfo[0] + 2);
            particleTaserState = 2;
            NPCSoundGobj(1, playerId, (int32_t)&SfTaserTipStart, 480);
        }
    } else {
        if (particleTaserState == 1) {
            int32_t playerId;
            playerId = *(int16_t *)(gPlayerInfo[0] + 2);
            particleTaserState = 2;
            NPCSoundGobj(1, playerId, (int32_t)&SfTaserTipStart, 480);
        }
        arcPhase = 512;
        arcStep = 32;
        if (SfTaserWaveMagnitude > 0)
            SfTaserWaveMagnitude -= SfTaserWaveMagnitude >> 4;
        if (SfTaserWaveDrift > 0)
            SfTaserWaveDrift -= SfTaserWaveMagnitude >> 4;
        waveX = SfTaserWaveMagnitude * rsin(SfTaserWavePhase) >> 12;
        waveY = SfTaserWaveDrift * rsin(SfTaserWavePhase) >> 12;
        SfTaserWavePhase += ((SfTaserSegments >> 1) << 12) / 360;
    }
    wavePhase = (gSystemTick & 127) * (128 - (SfTaserSegments >> 1));
    spiralPhase = wavePhase;
    waveStep = ((SfTaserSegments >> 2) << 12) / 360;
    while (particle != 0) {
        TaserParticle *next = particle->next;
        if (particleTaserState == 3) {
            if (--particle->life == 0) {
                ParticleFree(SfTaserGroup, particle, previous);
                SfTaserWaveDrift = 256;
            } else {
                previous = particle;
            }
        }
        if (particle->life != -32768) {
            line = &particle->line;
            if (index < 8) {
                xAmplitude = waveX;
                yAmplitude = waveY / (8 - index);
            } else if (index >= 30 && particleTaserState == 2) {
                xAmplitude = waveX >> ((index - 29) * 2);
                yAmplitude = waveY >> ((index - 29) * 2);
            } else {
                xAmplitude = waveX;
                yAmplitude = waveY;
            }
            last = point;
            x = (31 - index) * SfTaserTip.x / 31 + index * SfTaserTipStart.x / 31;
            y = (31 - index) * SfTaserTip.y / 31 + index * SfTaserTipStart.y / 31;
            z = (31 - index) * SfTaserTip.z / 31 + index * SfTaserTipStart.z / 31;
            arcPhase += arcStep;
            point.x = x + ((yAmplitude / 16) * rsin(spiralPhase) >> 12);
            point.z = z + ((yAmplitude / 16) * rcos(spiralPhase) >> 12);
            vertical = xAmplitude * (rsin(arcPhase) - rsin(512)) >> 12;
            ripple = yAmplitude * rsin(wavePhase) >> 12;
            verticalRipple = ripple / 16;
            wavePhase += waveStep;
            spiralPhase += waveStep * 2;
            point.y = y + (vertical + verticalRipple);
            line->color0 = ((color << 16) + (color << 8) + color) | 0x50000000;
            brightness = vertical + ripple;
            if (brightness <= 0) {
                color = (brightness >> 1) + 100;
            } else {
                color = brightness + 100;
                if (color >= 201)
                    color = 255;
            }
            if (color < 0)
                color = 0;
            line->color1 = (color << 16) + (color << 8) + color;
            EGSDisplayTransformWorldToScreen(&last, &screen);
            oldDepth = screen.z;
            if (oldDepth > 0) {
                line->xy0 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                EGSDisplayTransformWorldToScreen(&point, &screen);
                if (screen.z > 0) {
                    int32_t depthSum, depthBias;
                    line->xy1 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                    depthSum = screen.z + oldDepth;
                    depthBias = SfTaserGroup->depthBias - 16;
                    depth = depthSum >> 3;
                    depth -= depthSum >> 5;
                    depth += depthBias;
                    if (depth < 0)
                        depth = 0;
                    line->depth = depth;
                } else {
                    line->xy0 = line->xy1 = 0x04000400;
                }
            } else {
                line->xy0 = line->xy1 = 0x04000400;
            }
            previous = particle;
        }
        particle = next;
        index++;
    }
    if (SfTaserGroup->first == 0)
        particleTaserState = 0;
    else if (particleTaserState == 2 && SfTaserPlayerAnim != 25 && numActiveParticles < 96)
        ParticleHitWall(-1, &point, SfTaserDirection, 0xFFC8C8);
}
