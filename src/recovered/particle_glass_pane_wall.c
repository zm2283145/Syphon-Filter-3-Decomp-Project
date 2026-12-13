/* ParticleGlassPaneWall 0x8007587C (2196 B): SF2 SYPHON.MAP name; fresh C from the SF3
   disassembly shaped after SF1's matched ParticleGlassPaneWall. Byte-exact vs SF3 retail. */
#include <stdint.h>

typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } PaneVec;
typedef struct { int32_t x; int32_t y; int32_t z; } PaneVec3;
typedef struct { int16_t x; int16_t y; int16_t w; int16_t h; int16_t clut_x; int16_t clut_y; int16_t pad[2]; } PaneTexture;
typedef struct PaneParticle {
    uint8_t pad00[0x14];
    int32_t fall;
    uint8_t pad18[4];
    struct PaneParticle *next;
    uint8_t pad20[8];
    int8_t shade;
} PaneParticle;
typedef struct {
    PaneParticle *first;
    uint8_t pad04[0x20];
    int16_t angle;
    int16_t floor;
    uint8_t pad28[5];
    uint8_t mode;
    uint8_t flag;
} PaneGroup;
typedef struct { uint8_t pad[4]; struct { uint8_t pad[10]; int16_t y; } *point; } PanePath;

extern int16_t sf3_level_index;
extern PaneVec sf_splash_direction_8010a810;
extern uint8_t **gGobjArray;
extern int16_t *gPlayerInfo;
extern int16_t *gPlayer2Info;
extern uint8_t gMultiPlayerFlag;
extern int16_t particleFloorY;
extern int32_t particleInitFlag;
extern int16_t particleInitRadius;
extern int16_t numActiveParticles;
extern int16_t D_80122502;
extern int16_t D_80122504;
extern int16_t D_80122506;
extern int16_t D_80122508;
extern int rand(void);
extern int abs(int);
extern int32_t EGSDisplayGetGMDTextureInfo(int32_t texture, PaneTexture *out);
extern void particleGlassVRamSetup(int32_t x, int32_t y, int32_t w, int32_t h, int32_t clut_x, int32_t clut_y, int32_t mode);
extern PaneGroup *ParticleGlassPaneWallShatter(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir);
extern void LevelGetPathInfo(int32_t id, int32_t *type, PanePath **path);
extern int32_t ParticleFindFloor(int32_t y);
extern int32_t particleMakeMask(int32_t extent);
extern void ParticleInitEmitterMask(PaneVec *origin, PaneVec *mask);
extern void ParticleInitEmitterXZPlane(int32_t *p1, int32_t *p2, PaneVec *size);
extern void ParticleInitAngle(int32_t a, int32_t b, int32_t c);
extern void ParticleInitLifeColor(int32_t life, int32_t color);
extern void ParticleInitDirection(PaneVec *dir, int32_t a, int32_t b);
extern PaneGroup *ParticleStart(int32_t count, int32_t type, int32_t mode);
extern void ParticleBuildGlass(PaneParticle *p, PaneVec *pos, PaneVec *edge, PaneVec *center, int32_t plane, int32_t textured);

PaneGroup *ParticleGlassPaneWall(int32_t shooter, uint8_t *obj, int32_t *min, int32_t *max, int32_t *dir)
{
    PaneVec center;
    PaneVec size;
    PaneVec push = sf_splash_direction_8010a810;
    PaneVec delta;
    PaneTexture tex;
    int32_t type;
    PanePath *path;
    int32_t id;
    /* SF1 register-variable hint (no instructions emitted): retail shares $s3 between
       shooter and g; without it gcc 2.7.2 global-alloc gives g $s5 (41 diffs). */
    register PaneGroup *g __asm__("$19");
    PaneGroup *p;
    PaneParticle *s;
    uint8_t *model;
    int32_t flag;
    int32_t plane;
    int32_t rows;
    int32_t cols;
    int32_t textured;
    int32_t floor;
    int32_t dx, dy, dz;
    int32_t stepX;
    int32_t stepY;
    int32_t stepZ;
    int32_t r;
    int32_t i;

    flag = 0;
    textured = 0;
    if (obj != 0 && (*(uint32_t *)((model = *(uint8_t **)(*(uint8_t **)(obj + 8) + 0x10)) + 0x28) & 0x4000000)
        && EGSDisplayGetGMDTextureInfo(*(int32_t *)(model + 0x20), &tex) == 0) {
        textured = 0x10000;
        particleGlassVRamSetup(tex.x, tex.y, tex.w, tex.h, tex.clut_x, tex.clut_y, 1);
    } else if (sf3_level_index == 0x1C) {
        return ParticleGlassPaneWallShatter(shooter, obj, min, max, dir);
    }
    id = *(int16_t *)(obj + 2);
    dx = abs(max[0] - min[0]);
    path = 0;
    dy = max[1] - min[1];
    LevelGetPathInfo(id, &type, &path);
    if (path != 0 && sf3_level_index < 0x13) {
        floor = path->point->y + 0x20;
    } else {
        floor = dy > 0 ? min[1] : max[1];
        if ((shooter == gPlayerInfo[1] || (gMultiPlayerFlag != 0 && shooter == gPlayer2Info[1]))
            && particleFloorY < floor - 0x20)
            flag = 16;
        if (sf3_level_index == 7)
            floor -= 0xE0;
        else if (sf3_level_index != 0x1C)
            floor = ParticleFindFloor(floor);
    }
    dz = abs(max[2] - min[2]);
    size.x = particleMakeMask(dx);
    size.y = particleMakeMask(dy);
    size.z = particleMakeMask(dz);
    center.x = (min[0] + max[0]) >> 1;
    center.y = (min[1] + max[1]) >> 1;
    center.z = (min[2] + max[2]) >> 1;
    particleInitRadius = size.y >> 2;
    if (shooter >= 0) {
        PaneVec3 spos;
        int32_t *at = (int32_t *)*(uint8_t **)(*(uint8_t **)(gGobjArray[shooter] + 8) + 0xC);
        spos.x = at[5];
        spos.y = at[6];
        spos.z = at[7];
        spos.y = -spos.y;
        delta.x = spos.x - center.x;
        delta.y = spos.y - center.y;
        delta.z = spos.z - center.z;
    } else {
        delta = *(PaneVec *)dir;
    }
    if (dz < dx) {
        plane = 3;
        if (textured) {
            D_80122502 = min[0];
            D_80122504 = min[1];
            D_80122506 = dx;
            D_80122508 = dy;
        }
    } else {
        plane = 6;
        if (textured) {
            D_80122502 = min[2];
            D_80122504 = min[1];
            D_80122506 = dz;
            D_80122508 = dy;
        }
    }
    rows = (rand() & 1) + 2;
    cols = rows - (rand() & 1);
    if (cols < 2)
        cols = 1;
    ParticleInitEmitterXZPlane(min, max, &size);
    ParticleInitAngle(0x555, 0, 0);
    if (textured == 0)
        ParticleInitLifeColor(1, 0xBF9F9F);
    else
        ParticleInitLifeColor(1, 0x3F3F3F);
    particleInitFlag = textured | 0x581;
    ParticleInitDirection(&push, 0x1FF, 0);
    g = ParticleStart((rows + cols) * 2, 7, 3);
    if (g != 0) {
        g->flag = flag;
        g->floor = floor;
    }
    if (numActiveParticles + 12 < 0x5A) {
        ParticleInitEmitterMask(&center, &size);
        ParticleInitAngle(0x200, 3, 0x1F);
        particleInitFlag = 0x501;
        ParticleInitDirection(&push, 0, 0);
        particleInitRadius = size.y >> 3;
        p = ParticleStart(6, 7, 2);
        if (p != 0) {
            p->flag = flag;
            p->angle = -0x2996;
            p->floor = floor;
        }
        p = ParticleStart(6, 7, 2);
        if (p != 0) {
            p->flag = flag;
            p->angle = -0x2816;
            p->floor = floor;
        }
    }
    if (g != 0 && (s = g->first) != 0) {
        PaneVec pos;
        PaneVec edge;

        g->mode = plane;
        rand();
        stepY = (max[1] - min[1]) / rows;
        edge.x = 0;
        edge.z = 0;
        pos.y = min[1];
        for (i = 0; i < rows; i++) {
            r = (rand() & 7) + 7;
            edge.y = (r * stepY) >> 4;
            pos.x = min[0];
            pos.z = min[2];
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = -(rand() & 0x1F);
            s = s->next;
            if (s == 0)
                return g;
            pos.x = max[0];
            pos.z = max[2];
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            pos.y += stepY;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = rand() & 0x1F;
            s = s->next;
            if (s == 0)
                return g;
        }
        stepX = (max[0] - min[0]) / cols;
        stepZ = (max[2] - min[2]) / cols;
        edge.y = 0;
        pos.x = min[0];
        pos.z = min[2];
        for (i = 0; i < cols; i++) {
            pos.y = min[1];
            r = (rand() & 7) + 7;
            edge.x = (r * stepX) >> 4;
            edge.z = (r * stepZ) >> 4;
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = 0;
            pos.y = max[1];
            s = s->next;
            if (s == 0)
                return g;
            ParticleBuildGlass(s, &pos, &edge, &center, plane, textured);
            pos.x += stepX;
            pos.z += stepZ;
            s->fall = ((rand() & 0xF) + 1) << 11;
            s->shade = 0;
            s = s->next;
            if (s == 0)
                return g;
        }
    }
    return g;
}
