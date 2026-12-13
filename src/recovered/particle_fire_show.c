#include "sf3/recovered.h"

/* ParticleFireShow 0x80072DF4 (924 bytes): fresh C from the SF3 disassembly (copilot round 10), after the
 * SF2 ParticleFire port. Emits a fire particle at a position for an object: random grey life color,
 * blue tint and half size for objects linked to a type 0x43 object, size scaled by the object's
 * +0x4A scale, and direction along the object's path segment for kind 16/5 objects (otherwise a
 * random upward drift, downward for type 12). Keys: built with -G8 (particleInitFlag is gp-relative);
 * the other globals are unsized array aliases so retail's lui addressing is kept. */

typedef struct SfPfVec { int32_t x, y, z, w; } SfPfVec;
typedef struct SfPfPath { uint8_t pad_0[4]; int16_t *points; } SfPfPath;
typedef struct SfPfGobj { uint8_t pad_0[2]; int16_t id; uint8_t pad_4[34]; uint8_t kind; } SfPfGobj;
typedef struct SfPfInfo { uint8_t pad_0[42]; uint8_t type; uint8_t pad_2b[5]; int32_t link; uint8_t pad_34[22]; int16_t scale; } SfPfInfo;

extern SfPfInfo *sfPfInfo[] __asm__("gameObjectsInfo");
extern SfPfGobj **sfPfGobjs[] __asm__("gGobjArray");
extern int32_t sfPfCount[] __asm__("gLevelGameObjCount");
extern int16_t sfPfTaser[] __asm__("gTaserGobjID");
extern int32_t particleInitFlag;
extern SfPfVec sf_particle_fire_direction_8010a820;
extern int rand(void);
extern void ParticleInitEmitterPoint(int32_t *position);
extern int32_t sf3_level_get_path_info_role(int16_t id, int32_t *length, SfPfPath **path);
extern int32_t particleMakeMask(int32_t size);
extern void ParticleInitDirection(SfPfVec *dir, int32_t a, int32_t b);
extern void ParticleInitEffectTexture(int32_t type, int32_t size, int32_t life);

void ParticleFireShow(int16_t id, int32_t *position, int32_t size, int32_t type)
{
    SfPfVec dir;
    SfPfVec a;
    SfPfVec b;
    int32_t length;
    SfPfPath *path = 0;
    int32_t flags = 0;
    int32_t c;
    int32_t m;
    int32_t scale;
    SfPfGobj *gobj;
    SfPfGobj *link;

    dir = sf_particle_fire_direction_8010a820;
    c = (rand() & 0x7F) + 0x40;
    ParticleInitLifeColorNoInfrared(16, ((c << 16) + (c << 8)) | c);
    ParticleInitEmitterPoint(position);
    if (id > 0) {
        if (id < sfPfCount[0]) {
            gobj = sfPfGobjs[0][id];
            scale = sfPfInfo[0][id].scale;
            if (sfPfInfo[0][gobj->id].link >= 0) {
                link = sfPfGobjs[0][sfPfInfo[0][gobj->id].link];
                if (link != 0 && sfPfInfo[0][link->id].type == 0x43) {
                    ParticleInitLifeColorNoInfrared(16, 0x404080);
                    type = 10;
                    size >>= 1;
                }
            }
            if (type != 2 && scale != 0)
                size = (scale * size) >> 3;
            if ((gobj->kind == 16 || gobj->kind == 5) && sfPfInfo[0][gobj->id].type != 0xD) {
                sf3_level_get_path_info_role(id, &length, &path);
                if (path != 0) {
                    if (length == 0)
                        length = size >> 5;
                    a.x = path->points[0];
                    a.y = path->points[1];
                    a.z = path->points[2];
                    b.x = path->points[4];
                    b.y = path->points[5];
                    b.z = path->points[6];
                    dir.x = b.x - a.x;
                    dir.y = b.y - a.y;
                    dir.z = b.z - a.z;
                    GTEMath_VectorNormal((const uint32_t *)&dir, (uint32_t *)&dir);
                    dir.x = (length * dir.x) >> 12;
                    dir.y = (length * dir.y) >> 12;
                    dir.z = (length * dir.z) >> 12;
                }
            }
        } else if ((id & 0x7FF) == sfPfTaser[0]) {
            flags = 0x200000;
        }
        flags |= 0x2000000;
    }
    if (path == 0) {
        m = (size + (particleMakeMask(size) & rand())) >> 7;
        dir.y = m;
        if (type == 12)
            dir.y = -m * 4;
    }
    ParticleInitDirection(&dir, 0, 0);
    particleInitFlag = flags;
    ParticleInitEffectTexture(type, size, id);
}
