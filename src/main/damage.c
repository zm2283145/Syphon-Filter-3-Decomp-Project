/* SF3 unit: damage_packet_alloc | iDamagePacketAlloc */
#include "sf3/recovered.h"

/* damagePacketList, damagePacketListStart and damagePacketListAllocIndex are
 * SF2 prototype SYPHON.MAP counterpart names; the record view is authored. */
typedef struct SfDamagePacketView {
    uint8_t pad_00[0x1c];
    uint8_t used_1c;
    uint8_t next_1d;
    uint8_t pad_1e[2];
} SfDamagePacketView;

extern SfDamagePacketView damagePacketList[];
extern uint8_t damagePacketListStart;
extern uint8_t damagePacketListAllocIndex;

SfDamagePacketView *iDamagePacketAlloc(void)
{
    int32_t index = damagePacketListAllocIndex;
    SfDamagePacketView *packet = NULL;
    int32_t i;

    if (damagePacketListStart == 16) {
        packet = &damagePacketList[0];
        damagePacketList[0].next_1d = 16;
        damagePacketListStart = 0;
        damagePacketListAllocIndex = 1;
    } else {
        for (i = 0; i < 16; i++) {
            index++;
            if (index >= 16) {
                index = 0;
            }
            if (damagePacketList[index].used_1c == 0) {
                packet = &damagePacketList[index];
                damagePacketListAllocIndex = index;
                packet->next_1d = damagePacketListStart;
                damagePacketListStart = index;
                break;
            }
        }
    }
    return packet;
}

/* SF3 unit: i_damage_packet_free | iDamagePacketFree */
#include "sf3/recovered.h"

/* iDamagePacketFree: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-a, SF2 0x80087B08); symbols relocated to SF3 addresses. */

void iDamagePacketFree(unsigned char *packet, int index)
{
    extern struct { unsigned char pad[0x1d]; unsigned char next; unsigned char pad2[2]; } damagePacketList[];
    extern unsigned char damagePacketListStart;
    if (index != 16)
        damagePacketList[index].next = packet[0x1d];
    else
        damagePacketListStart = packet[0x1d];
}

/* SF3 unit: damage_packet_update | DamagePacketUpdate */
#include "sf3/recovered.h"

/* DamagePacketUpdate: SYPHON.MAP name (SF2 counterpart after iDamagePacketFree, same size 560, same call sequence iDamageShowParticle / DamageGobjCAS2 / iDamagePacketFree). Walks the 32-byte damage packet list (16 = end), fires each packet when its timer reaches zero (particle when no target, else DamageGobjCAS2 for live/player targets), repeats up to 15 times via a 4-bit counter at bit 17 of the word at +0x1C. */

typedef struct SfDamagePacket {
    int32_t x_00;
    int32_t z_04;
    int16_t y_08;
    int16_t dir_0a[3];
    int16_t target_10;
    int16_t part_12;
    int16_t owner_14;
    int16_t type_16;
    int32_t damage_18;
    uint8_t timer_1c;
    uint8_t next_1d;
    uint16_t flag_1e : 1;
    uint32_t repeat : 4;
} SfDamagePacket;

typedef struct SfDamageVec {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t pad;
} SfDamageVec;

extern SfDamagePacket damagePacketList[];
extern uint8_t damagePacketListStart;
extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
extern void iDamageShowParticle(int32_t owner, int32_t a, int32_t damage, SfDamageVec *pos, SfDamageVec *dir);
extern void DamageGobjCAS2(int32_t target, int32_t owner, int32_t type, int32_t part, int32_t damage, int32_t flag,
                           SfDamageVec *pos, SfDamageVec *dir);
extern void iDamagePacketFree(SfDamagePacket *packet, int32_t index);

void DamagePacketUpdate(void)
{
    SfDamageVec pos;
    SfDamageVec dir;
    int32_t prev = 16;
    int32_t index = damagePacketListStart;

    while (index != 16) {
        SfDamagePacket *packet = &damagePacketList[index];

        if (--packet->timer_1c == 0) {
            int32_t target;

            pos.x = packet->x_00;
            pos.y = packet->y_08;
            pos.z = packet->z_04;
            dir.x = packet->dir_0a[0];
            dir.y = packet->dir_0a[1];
            dir.z = packet->dir_0a[2];
            target = packet->target_10;
            if (target < 0) {
                iDamageShowParticle(packet->owner_14, 0, packet->damage_18, &pos, &dir);
            } else {
                uint8_t *gobj = (uint8_t *)gGobjArray[target];

                if (**(int32_t **)(gobj + 8) != 0 || target == *(int16_t *)(gPlayerInfo + 2)
                    || (gMultiPlayerFlag && target == *(int16_t *)(gPlayer2Gobj[0] + 2))) {
                    if (gobj[38] != 2 || (**(uint32_t **)(gobj + 28) & 0x80)) {
                        DamageGobjCAS2(packet->target_10, packet->owner_14, packet->type_16, packet->part_12,
                                       packet->damage_18, packet->flag_1e, &pos, &dir);
                    }
                }
            }
            if (packet->repeat > 0) {
                packet->timer_1c = 3;
                packet->repeat--;
            } else {
                iDamagePacketFree(packet, prev);
            }
        } else {
            prev = index;
        }
        index = packet->next_1d;
    }
}
/* SF3 unit: damage_dir | iDamageGetDir */
#include "sf3/recovered.h"

/* Partial views of the observed damage source and position fields. */
void iDamageGetDir(const int32_t *source, const uint8_t *object, int32_t *output)
{
    const uint8_t *part = (const uint8_t *)(uintptr_t)*(const uint32_t *)(object + 8);
    const uint8_t *position = (const uint8_t *)(uintptr_t)*(const uint32_t *)(part + 12);
    int32_t point[3];
    point[0] = *(const int32_t *)(position + 20);
    point[1] = *(const int32_t *)(position + 24);
    point[2] = *(const int32_t *)(position + 28);
    point[1] = -point[1];
    output[0] = source[0] - point[0];
    output[1] = source[1] - point[1];
    output[2] = source[2] - point[2];
}

/* SF3 unit: which_bone_is_hit | WhichBoneIsHit */
#include "sf3/recovered.h"

/* WhichBoneIsHit (SYPHON.MAP name by position, SF2 prototype 0x80083D38 with the same size and references) */

/* WhichBoneIsHit (SYPHON.MAP name by position: SF2 prototype 0x80083D38, same size and references - rand, rcos,
 * GTEMath_VectorNormal, rightHitMinCos/leftHitMinCos/frontHitMinCos/backHitMinCos statics, the peek+0x24.. bone
 * tables). Classifies a hit on a gobj by the horizontal hit direction against the gobj's facing (matrix Z column):
 * from the right or left side, from the front/back, else a random torso bone. Stores the bone table through
 * bones, the body part (4 default, 2 for front/back hits) through part, and returns the bone index. The cosine
 * limits are computed on first use. mWhichBoneIsHitInit (sdata 0x80121ECC) and the table names are authored. */

typedef struct { int32_t vx, vy, vz, pad; } SfBoneVector;

extern int32_t rightHitMinCos;
extern int32_t leftHitMinCos;
extern int32_t frontHitMinCos;
extern int32_t backHitMinCos;
extern uint8_t mWhichBoneIsHitInit;
extern int8_t mBoneHitTorso[];
extern int8_t mBoneHitRight[];
extern int8_t mBoneHitLeft[];
extern int8_t mBoneHitFrontBack[];
extern int32_t rand(void);

int32_t WhichBoneIsHit(uint8_t *gobj, SfBoneVector *hitDir, int8_t **bones, int32_t *part)
{
#define VECTOR_DOT(a, b, d) ({ int32_t *d_ = (d); *d_ = (a).vx * (b).vx + (a).vy * (b).vy + (a).vz * (b).vz; *d_ /= 4096; })
    SfBoneVector dir;
    SfBoneVector side;
    SfBoneVector facing;
    int32_t dot;
    int32_t pick;
    uint32_t flags;
    int16_t *m;

    pick = rand();
    m = *(int16_t **)(gobj + 0xC);
    flags = 0;
    facing.vx = m[2];
    facing.vy = m[5];
    facing.vz = m[8];
    facing.vy = -facing.vy;
    pick &= 3;
    if (mWhichBoneIsHitInit) {
        rightHitMinCos = rcos(455);
        leftHitMinCos = rcos(455);
        frontHitMinCos = rcos(739);
        backHitMinCos = rcos(739);
        mWhichBoneIsHitInit = 0;
    }
    dir = *hitDir;
    dir.vy = 0;
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    facing.vy = 0;
    GTEMath_VectorNormal((uint32_t *)&facing, (uint32_t *)&facing);
    side.vx = facing.vz;
    side.vy = 0;
    side.vz = -facing.vx;
    *part = 4;
    VECTOR_DOT(dir, side, &dot);
    if (dot >= leftHitMinCos) {
        flags = 2;
    } else if (dot <= -rightHitMinCos) {
        flags = 1;
    }
    VECTOR_DOT(dir, facing, &dot);
    if (dot >= backHitMinCos) {
        flags |= 8;
    } else if (dot <= -frontHitMinCos) {
        flags |= 4;
    }
    if (flags & 2) {
        *bones = mBoneHitRight;
        return (pick & 1) ? 5 : 6;
    }
    if (flags & 1) {
        *bones = mBoneHitLeft;
        return (pick & 1) ? 11 : 12;
    }
    if (flags & 0xC) {
        *bones = mBoneHitFrontBack;
        *part = 2;
        return (pick & 1) ? 14 : 13;
    }
    *bones = mBoneHitTorso;
    return mBoneHitTorso[pick];
#undef VECTOR_DOT
}
/* SF3 unit: damage_glass_spark | iDamageShowParticleGlassSpark */
#include "sf3/recovered.h"

void NPCSoundGobj(uint32_t sound, uint32_t gobj, uint32_t position, uint32_t range);
void ParticleHitWall(uint32_t position, uint32_t normal, uint32_t type, uint32_t color);

void iDamageShowParticleGlassSpark(uint32_t gobj, uint32_t position, uint32_t normal, uint32_t type)
{
    NPCSoundGobj(1, gobj, normal, 480);
    ParticleHitWall(position, normal, type, 0x00c0ffff);
}

/* SF3 unit: damage_show_particle | iDamageShowParticle */
#include "sf3/main_names.h"
#include <stdint.h>

/* iDamageShowParticle (SF3 retail MAIN 0x8008A7C0, 4,372 bytes; jump table .rdata 0x8010D6A4, 24 entries). Name: SF2 SYPHON.MAP
 * (disc8_1 prototype 0x80086AC0). Impact effects and sounds of a hit by surface kind (switch 1..24): character hits (sniper-rifle
 * head/hand bone cycle through the 4-byte bone table D_80121ED0 and counter D_8012263C; player sniper-mode bone bits;
 * WhichBoneIsHit / all bones for weapons 16 and 17), flak jacket, sparks, wall, wood, snow, dirt, splash, glass ceiling / wall /
 * point breaks and glass sparks, chopper.
 * Ported to SF3 from the MIT SF2 claude-main src/recovered/sf2_claude_main_b_r3.c (SF2 matcher B fresh C, itself written with the
 * SF1 counterpart as a guide). SF3 deltas: joystick record offsets weapon +228 / sniper +540 / bones +548 (SF2 +204/+516/+524),
 * weapon 30 (SF2 20) for the head-shot rifle, weapons 16/17 (SF2 8/9) for all-bone damage, NPC sound volume 0x640 (SF2 0xC80),
 * object sounds 13/15 (SF2 17/19) and the armored-glass sound 17 (SF2 13), no level-19 splash variant, no glass-kind sound select
 * in case 21. Plain externs and typed parameters (the SF2 asm labels and parameter cast macros were dropped). */
typedef struct SfIdsVec { int32_t x, y, z, pad; } SfIdsVec;
typedef struct SfIdsSeg { SfIdsVec p0, p1; } SfIdsSeg;
typedef struct SfIdsBox { SfIdsVec origin; SfIdsVec axis[3]; } SfIdsBox;
typedef struct SfIdsBones { uint8_t b[4]; } SfIdsBones;
typedef struct SfIdsFrame { uint8_t pad00[20]; int32_t x, y, z; } SfIdsFrame;
typedef struct SfIdsAnim { uint8_t pad00[12]; SfIdsFrame *frame; uint8_t pad10[8]; SfIdsFrame **frames; } SfIdsAnim;
typedef struct SfIdsHealth { uint8_t pad00[6]; int16_t armor; int16_t hp; int16_t pad0a; int16_t pending; } SfIdsHealth;
typedef struct SfIdsBrain { int32_t pad00; int32_t flags; } SfIdsBrain;
typedef struct SfIdsJoy { uint8_t pad00[228]; int32_t weapon; uint8_t pad0d0[308]; int32_t sniper; uint8_t pad208[4]; int32_t bones; } SfIdsJoy;
typedef struct SfIdsGobj {
    uint8_t pad00;
    uint8_t flags1;
    int16_t id;
    uint8_t pad04[4];
    SfIdsAnim *anim;
    uint8_t pad0c[12];
    SfIdsHealth *health;
    SfIdsBrain *brain;
    SfIdsJoy *joy;
    uint8_t pad24[2];
    uint8_t type;
} SfIdsGobj;
typedef struct SfIdsInfo { uint8_t pad00[36]; uint16_t flags; uint8_t pad26[4]; uint8_t kind; uint8_t pad2b[33]; } SfIdsInfo;

void iDamageShowParticle(int32_t id, SfIdsGobj *gobj, int32_t kind, int32_t *pos, SfIdsVec *normal)
{
    extern SfIdsGobj **gGobjArray;
    extern SfIdsInfo *gameObjectsInfo;
    extern SfIdsGobj *gPlayerInfo;
    extern SfIdsGobj *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t D_801223DC;
    extern SfIdsBones D_80121ED0;
    extern SfIdsVec D_8010D664;
    extern uint8_t D_8012263C;
    extern int rand(void);
    extern void ParticleStartImpactSpray(int32_t id, int32_t target, int32_t *pos, SfIdsVec *normal);
    extern void EGSDisplayRegisterHMDDamage(SfIdsAnim *anim, int32_t bone, SfIdsVec *dir, void *pos, int32_t mode);
    extern int32_t WhichBoneIsHit(SfIdsAnim *anim, SfIdsVec *dir, int8_t **bones, int32_t *count);
    extern void NPCSoundGobj(int32_t sound, int32_t id, int32_t *pos, int32_t volume);
    extern void SysPlaySong(int32_t type, int32_t song, void *gobj, int32_t *pos);
    extern void ParticleHitFlakJacket(int32_t id, int32_t target, int32_t *pos, SfIdsVec *normal);
    extern void ObjectGetTransformedBoundingBox(SfIdsGobj *gobj, SfIdsSeg *bb);
    extern int32_t particleMakeMask(int32_t v);
    extern void ParticleSparkShowerTime(int32_t id, int32_t *pos, SfIdsVec *color, int32_t mask, int32_t time);
    extern void ParticleHitWall(int32_t id, int32_t *pos, SfIdsVec *normal, int32_t color);
    extern void ParticleWood(int32_t *pos, SfIdsVec *normal, int32_t color);
    extern void ParticleHitSnow(int32_t *pos, int32_t color);
    extern void ParticleHitDirt(int32_t *pos, int32_t color);
    extern void ParticleSparkSphere(int32_t *pos, int32_t color);
    extern void ParticleSplash(int32_t *pos, int32_t color);
    extern void EGSCollideGetTransformedBox(SfIdsAnim *anim, int32_t index, SfIdsBox *box);
    extern void EGSGeometry_GetBoundingBox(SfIdsVec *points, int32_t count, SfIdsSeg *bb);
    extern void ParticleGlassPaneCeiling(int32_t id, int32_t target, SfIdsVec *lo, SfIdsVec *hi);
    extern void ParticleGlassPaneWall(int32_t id, SfIdsGobj *gobj, SfIdsVec *lo, SfIdsVec *hi, SfIdsVec *normal);
    extern void ParticleGlassPoint(int32_t target, SfIdsVec *point);
    extern void iDamageShowParticleGlassSpark(int32_t id, int32_t target, int32_t *pos, SfIdsVec *normal);
#define SF_IDS_POS(v, fr) { SfIdsFrame *f_ = (fr); (v).x = f_->x; (v).y = f_->y; (v).z = f_->z; }
#define SF_IDS_WEAPON(s) ({ int32_t w_ = (s) == gPlayerInfo || (s) == sf_gPlayer2Info ? (s)->joy->weapon : gameObjectsInfo[(s)->id].flags & 0x3f; w_; })
    SfIdsVec back;
    SfIdsVec hit;
    SfIdsBones tbl;
    SfIdsVec bonePt;
    SfIdsVec aim;
    SfIdsVec line;
    SfIdsVec bonePos;
    SfIdsSeg seg;
    SfIdsVec dir;
    int8_t bone;
    int8_t *bones;
    int32_t count;
    SfIdsGobj *shooter;
    SfIdsGobj *from;
    int16_t weapon;
    int32_t gid;
    int32_t i;
    int32_t bits;
    int32_t t;
    int32_t k6;
    uint8_t brk;
    gid = -1;
    if (gobj != 0) {
        gid = gobj->id;
    }
    switch (kind) {
    case 1:
        if (gobj == 0 || (gobj->type != 1 && gobj->type != 2)) {
            back.x = -normal->x;
            back.y = -normal->y;
            back.z = -normal->z;
            ParticleStartImpactSpray(id, -1, pos, &back);
            if (gameObjectsInfo[gobj->id].kind == 111 && gobj->health->pending >= gobj->health->hp) {
                ParticleWood(pos, normal, 128);
            }
            break;
        }
        if (id < 0) {
            break;
        }
        shooter = gGobjArray[id];
        if (SF_IDS_WEAPON(shooter) == 30) {
            if (gobj->health->hp == 0x7FFF) {
                break;
            }
            SF_IDS_POS(hit, gobj->anim->frames[0]);
            hit.y = -hit.y + 8;
            tbl = D_80121ED0;
            aim = D_8010D664;
            SF_IDS_POS(bonePt, gobj->anim->frames[tbl.b[D_8012263C & 3]]);
            bonePt.y = -bonePt.y;
            EGSDisplayRegisterHMDDamage(gobj->anim, tbl.b[D_8012263C & 3], &aim, &bonePt, 0);
            D_8012263C++;
            ParticleStartImpactSpray(id, gobj->id, &hit.x, normal);
            break;
        }
        if ((id == gPlayerInfo->id || (gMultiPlayerFlag && id == sf_gPlayer2Info->id)) && shooter->joy->sniper != 0) {
            /* FORCED (publisher r10): gGobjArray[id] re-read here and below while shooter holds it; shooter-> is not exact. */
            bits = gGobjArray[id]->joy->bones;
            SF_IDS_POS(aim, gGobjArray[id]->anim->frame);
            aim.y = -aim.y;
            SF_IDS_POS(bonePt, gobj->anim->frame);
            bonePt.y = -bonePt.y;
            line.x = bonePt.x - aim.x;
            line.y = bonePt.y - aim.y;
            line.z = bonePt.z - aim.z;
            for (i = 0; i < 15; i++) {
                if (bits & 1) {
                    EGSDisplayRegisterHMDDamage(gobj->anim, i, &line, pos, 1);
                }
                bits >>= 1;
            }
            ParticleStartImpactSpray(id, gobj->id, pos, normal);
            break;
        }
        /* FORCED (publisher r10): duplicate alias - shooter already holds gGobjArray[id]; from = shooter is not exact. */
        from = gGobjArray[id];
        weapon = SF_IDS_WEAPON(from);
        SF_IDS_POS(seg.p1, from->anim->frame);
        seg.p1.y = -seg.p1.y;
        SF_IDS_POS(seg.p0, gobj->anim->frame);
        seg.p0.y = -seg.p0.y;
        dir.x = seg.p0.x - seg.p1.x;
        dir.y = seg.p0.y - seg.p1.y;
        dir.z = seg.p0.z - seg.p1.z;
        if ((from->type == 2 && (from->brain->flags & 1)) || weapon == 30) {
            SF_IDS_POS(bonePos, gobj->anim->frames[0]);
            bones = &bone;
            count = 1;
            bone = 0;
            bonePos.y = -bonePos.y + 8;
        } else {
            bone = WhichBoneIsHit(gobj->anim, &dir, &bones, &count);
            SF_IDS_POS(bonePos, gobj->anim->frames[bone]);
            bonePos.y = -bonePos.y;
        }
        if (weapon == 16 || weapon == 17) {
            for (i = 0; i < count; i++) {
                EGSDisplayRegisterHMDDamage(gobj->anim, bones[i], &dir, &bonePos, 0);
            }
        } else {
            EGSDisplayRegisterHMDDamage(gobj->anim, bone, &dir, &bonePos, 0);
        }
        ParticleStartImpactSpray(id, gobj->id, &bonePos.x, normal);
        break;
    case 23:
        NPCSoundGobj(1, id, pos, 0x640);
        if (gobj == 0) {
            break;
        }
        if ((gobj != gPlayerInfo && gobj != sf_gPlayer2Info) || !D_801223DC) {
            SysPlaySong(2, rand() % 4 + 19, 0, pos);
        }
        if (!gMultiPlayerFlag) {
            ParticleHitFlakJacket(id, gobj->id, pos, normal);
        } else {
            ParticleStartImpactSpray(id, gobj->id, pos, normal);
        }
        break;
    case 4:
        if (id == -1) {
            break;
        }
        if (gobj == 0 || gobj->health->hp > 0) {
            NPCSoundGobj(1, id, pos, 0x1E0);
            if (gobj != 0 && gobj->type == 4) {
                SfIdsSeg bb;

                ObjectGetTransformedBoundingBox(gobj, &bb);
                line.x = particleMakeMask(bb.p0.x - bb.p1.x);
                line.y = particleMakeMask(bb.p0.y - bb.p1.y);
                line.z = particleMakeMask(bb.p0.z - bb.p1.z);
                t = 8;
                ParticleSparkShowerTime(gid, pos, &line, 0xFFFFFF, t);
            } else {
                line.x = line.y = line.z = 63;
                t = (rand() & 7) + 4;
            }
            ParticleSparkShowerTime(gid, pos, &line, 0xFFFF, t);
            SysPlaySong(2, rand() % 4, 0, pos);
            break;
        }
        /* fallthrough */
    case 2:
    case 7:
    case 8:
    case 15:
    default:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitWall(gid, pos, normal, 0xC0FFFF);
        SysPlaySong(2, rand() % 4, 0, pos);
        break;
    case 11:
    case 14:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleWood(pos, normal, 0x3C3232);
        if (id == gPlayerInfo->id || (gMultiPlayerFlag && id == sf_gPlayer2Info->id) || (rand() & 1)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 13:
    case 20:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleWood(pos, normal, 0x20303C);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 3:
    case 22:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitSnow(pos, 0xA08282);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 19:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitDirt(pos, 0x80);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 12:
        if (id == -1) {
            break;
        }
        NPCSoundGobj(1, id, pos, 0x1E0);
        ParticleHitDirt(pos, 0x20303C);
        if (!(rand() & 3)) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        break;
    case 16:
        if (id != -1) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        ParticleSparkSphere(pos, 0x3214);
        break;
    case 18:
        if (id != -1) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        ParticleSplash(pos, 0xFF8080);
        break;
    case 24:
        if (id != -1) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        ParticleSplash(pos, 0x20303C);
        break;
    case 17:
        if (gobj == 0) {
            break;
        }
        /* fallthrough */
    case 5:
        if (gobj == 0) {
            break;
        }
        if (gobj->health->armor == 0x7FFF) {
            ParticleHitWall(gid, pos, normal, 0xC0FFFF);
            SysPlaySong(1, 17, 0, pos);
            break;
        }
        if (gobj->health->hp > 0 && !(gobj->flags1 & 0x80) && gobj->health->pending >= gobj->health->armor) {
            SfIdsSeg bb;
            SfIdsVec corners[4];
            SfIdsBox box;

            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0x640);
            } else {
                NPCSoundGobj(1, gPlayerInfo->id, pos, 0x640);
            }
            EGSCollideGetTransformedBox(gobj->anim, 0, &box);
            corners[0] = box.origin;
            corners[1].x = box.origin.x + box.axis[0].x;
            corners[1].y = box.origin.y + box.axis[0].y;
            corners[1].z = box.origin.z + box.axis[0].z;
            corners[2].x = box.origin.x + box.axis[2].x;
            corners[2].y = box.origin.y + box.axis[2].y;
            corners[2].z = box.origin.z + box.axis[2].z;
            corners[3].x = box.axis[0].x + corners[2].x;
            corners[3].y = box.axis[0].y + corners[2].y;
            corners[3].z = box.axis[0].z + corners[2].z;
            EGSGeometry_GetBoundingBox(corners, 4, &bb);
            ParticleGlassPaneCeiling(id, gobj->id, &bb.p0, &bb.p1);
            SysPlaySong(0, kind == 5 ? 13 : 15, gobj, 0);
            gobj->flags1 |= 0x80;
            break;
        }
        {
            int32_t k5 = gameObjectsInfo[gobj->id].kind;

            if (k5 == 60 || k5 == 53 || k5 == 37) {
                SysPlaySong(0, 13, gobj, 0);
                iDamageShowParticleGlassSpark(id, gid, pos, normal);
            }
        }
        break;
    case 6:
        if (gobj == 0) {
            break;
        }
        k6 = gameObjectsInfo[gobj->id].kind;
        if (id == -1) {
            id = gPlayerInfo->id;
        }
        brk = gobj->health->hp > 0 && !(gobj->flags1 & 0x80) && gobj->health->pending >= gobj->health->armor;
        if ((brk && k6 != 97 && k6 != 125) || k6 == 41) {
            SfIdsSeg bounds;

            NPCSoundGobj(1, id, pos, 0x640);
            ObjectGetTransformedBoundingBox(gobj, &bounds);
            ParticleGlassPaneWall(id, gobj, &bounds.p0, &bounds.p1, normal);
            SysPlaySong(0, 15, gobj, 0);
            gobj->flags1 |= 0x80;
            break;
        }
        if (k6 == 60 || k6 == 53 || k6 == 44) {
            SysPlaySong(0, 13, gobj, 0);
            iDamageShowParticleGlassSpark(id, gid, pos, normal);
            break;
        }
        if (k6 != 97) {
            SysPlaySong(2, rand() % 4, 0, pos);
        }
        if (brk) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        break;
    case 10:
        if (gobj == 0) {
            break;
        }
        if (gobj->health->hp > 0 && !(gobj->flags1 & 0x80) && gobj->health->pending >= gobj->health->armor) {
            SF_IDS_POS(hit, gobj->anim->frame);
            hit.y = -hit.y;
            if (id != -1) {
                NPCSoundGobj(1, id, pos, 0x280);
            }
            ParticleGlassPoint(gobj->id, &hit);
            SysPlaySong(0, 13, gobj, 0);
            gobj->flags1 |= 0x80;
        }
        break;
    case 21:
        if (id == -1) {
            break;
        }
        iDamageShowParticleGlassSpark(id, gid, pos, normal);
        if (gobj != 0) {
            SysPlaySong(0, 13, gobj, 0);
        }
        if (id != -1) {
            NPCSoundGobj(1, id, pos, 0x1E0);
        }
        break;
    case 9:
        if (id == -1) {
            break;
        }
        if (gobj != 0 && gobj->type == 17) {
            ParticleHitWall(gid, pos, normal, 0x50B4FF);
            NPCSoundGobj(1, id, pos, 0x1900);
            SysPlaySong(2, rand() % 4 + 12, 0, pos);
        }
        break;
    }
#undef SF_IDS_WEAPON
#undef SF_IDS_POS
}

/* SF3 unit: damage_callbacks | DamageSetDamagedCallback DamageSetDestroyedCallback */
#include "sf3/recovered.h"

extern uint32_t sf_damage_damaged_callback_word;
extern uint32_t sf_damage_destroyed_callback_word;

uint32_t DamageSetDamagedCallback(uint32_t callback_word)
{
    uint32_t previous = sf_damage_damaged_callback_word;
    sf_damage_damaged_callback_word = callback_word;
    return previous;
}

uint32_t DamageSetDestroyedCallback(uint32_t callback_word)
{
    uint32_t previous = sf_damage_destroyed_callback_word;
    sf_damage_destroyed_callback_word = callback_word;
    return previous;
}

/* SF3 unit: damage_init | DamageInit */
#include "sf3/recovered.h"

extern uint8_t sf3_damage_zero_byte;
extern uint8_t sf3_damage_sixteen_byte;

void DamageInit(void)
{
    sf_damage_damaged_callback_word = 0;
    sf_damage_destroyed_callback_word = 0;
    sf3_damage_zero_byte = 0;
    sf3_damage_sixteen_byte = 16;
}

/* SF3 unit: damage_flak_jacket_msg | DamageShowFlakJacketMsg */
#include "sf3/recovered.h"

/* gMultiPlayerFlag and gUseMsgs are SF2 prototype SYPHON.MAP counterpart
 * names (SF2 reads gUseMsgs+0x1e0). The marker word name is a guess. */
extern uint8_t gMultiPlayerFlag;
extern SfAddress gFlakJacketMarker;
extern SfAddress gUseMsgs[];

void InterfaceAddMarker(SfAddress marker, SfAddress gobj, SfAddress message, uint32_t time);

void DamageShowFlakJacketMsg(uint32_t index)
{
    if (!gMultiPlayerFlag) {
        InterfaceAddMarker(gFlakJacketMarker, gGobjArray[index], gUseMsgs[0x78], 40);
    }
}

/* SF3 unit: damage_destroyed_gobj_checks | iDamageDestroyedGobjChecks */
#include "sf3/recovered.h"

/* iDamageDestroyedGobjChecks: name from the SF2 prototype SYPHON.MAP (neighbour after DamageShowFlakJacketMsg, same 288-byte size and references as SF2 0x80085258); posts the sneak-fail message, runs the destroyed callback, objective checks and death-parameter checks (whether a player caused it). */

/* Names from the SF2 prototype SYPHON.MAP (same references as SF2 iDamageDestroyedGobjChecks). */
extern int16_t gSneakFailObjID_far[];
extern uint8_t *gameObjectsInfo_far[];
extern void (*mDamageDestroyedCallback)(int32_t id, int32_t attacker);
extern uint8_t *gPlayerInfo[];
extern uint8_t gMultiPlayerFlag_far[];
extern void LevelCheckObjectives(uint8_t *gobj, uint32_t kind, int32_t destroyed);
extern void LevelCheckParametersForDeath(uint8_t *gobj, uint32_t kind, int32_t byPlayer);

void iDamageDestroyedGobjChecks(uint8_t *gobj, int16_t attacker)
{
    int32_t id = *(int16_t *)(gobj + 2);
    uint8_t kind = gameObjectsInfo_far[0][id * 76 + 0x2A];
    int32_t byPlayer;

    if (gSneakFailObjID_far[0] != -1)
        SysPostMessage(12, 5, attacker, gSneakFailObjID_far[0], id, 0, 0, 0);
    if (mDamageDestroyedCallback)
        mDamageDestroyedCallback(*(int16_t *)(gobj + 2), attacker);
    LevelCheckObjectives(gobj, kind, 1);
    if (attacker != *(int16_t *)(gPlayerInfo[0] + 2))
        byPlayer = gMultiPlayerFlag_far[0] && attacker == *(int16_t *)(gPlayerInfo[0x594 / 4] + 2);
    else
        byPlayer = 1;
    LevelCheckParametersForDeath(gobj, kind, byPlayer);
}
/* SF3 unit: i_damage_handle_crossbow_effect | iDamageHandleCrossbowEffect */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/damage_crossbow_effect.c, SF2 retail 0x80089444); names from the SF2 SYPHON.MAP. */

void iDamageHandleCrossbowEffect(uint8_t *gobj, int32_t type, int32_t *effect)
{
    if ((gobj == 0 || (gobj[0x26] != 4 && gobj[0x26] != 0xE)) && type == 0x1C) {
        int32_t e = *effect;
        if (e != 0xC && e != 0x10 && e != 3 && e != 0x13)
            *effect = 0xF;
    }
}

/* SF3 unit: damage_gobj_cas2 | DamageGobjCAS2 */
#include <stdint.h>

/* DamageGobjCAS2 (SF3 retail MAIN 0x8008BAE0, 4,576 bytes; SF2 0x800894A4). Name: SF2 SYPHON.MAP (disc8_1 prototype 0x80087DF0,
 * Damage family order iDamageShowParticle / DamageGobjCAS2 / DamageGobjCAS / DamageRadius). Applies one hit to a game object: works
 * out the attacker's weapon (weapon 18 hands the hit to iDamageTerrainType18 and stops), shows the bullet hole, switches the hit to
 * flak-jacket damage (kind 23) when armour absorbs it, posts the hit message or hands crossbow hits on, handles the -2 incapacitate
 * request (NPCIncapacitate / NPCKill push), shows the impact particle, finishes -2 objects, subtracts armour (multiplayer divisor from
 * the player's options record) and health; on a kill stops XA, posts the death messages, requests the death CAS action (random
 * 101..106 variant), DamageDeathCAS and the kill push (move mode 3 for model 93, else 5); otherwise plays the player hit song
 * (options-record song set from level 19 on), requests the hit/electrocute animation and calls the damaged callback; finally posts
 * message 12.
 * Ported to SF3 from the MIT SF2 claude-main src/recovered/sf2_claude_main_b_r3b.c (SF2 matcher B fresh C, written with the SF1
 * counterpart as a guide). SF3 deltas written as C: weapon 18 early hand-off, joystick weapon +228 / onFire +1408, weapon ids
 * (bullet hole 24/27/28/18, armour 15/12/28/29, flak 24/31/18), hit songs 27.. / 42.., the options index helper (record 0 below
 * level 29), level 2 (SF2 20) in the final message test. Plain file-scope types and externs (the SF2 asm-label aliases and the
 * duplicate helper-local views were dropped). */
typedef struct SfDg2Vec { int32_t x, y, z, pad; } SfDg2Vec;
typedef struct SfDg2Health { uint8_t pad00[6]; int16_t armor; int16_t hp; uint8_t pad0a[2]; int16_t pending; int16_t type; } SfDg2Health;
typedef struct SfDg2Move { uint8_t pad00[96]; SfDg2Vec velocity; SfDg2Vec impulse; uint8_t pad80[130]; uint8_t mode; } SfDg2Move;
typedef struct SfDg2Brain { int32_t flags0; int32_t flags4; } SfDg2Brain;
typedef struct SfDg2Joy { uint8_t pad00[228]; int32_t weapon; uint8_t pad0e8[1176]; uint8_t onFire; } SfDg2Joy;
typedef struct SfDg2Gobj {
    uint8_t pad00[2];
    int16_t id;
    uint8_t pad04[8];
    SfDg2Move *move;
    uint32_t *cas;
    uint8_t pad14[4];
    SfDg2Health *health;
    SfDg2Brain *brain;
    SfDg2Joy *joy;
    uint8_t pad24[2];
    uint8_t state;
} SfDg2Gobj;
typedef struct SfDg2Info { uint8_t pad00[36]; uint16_t flags; uint8_t pad26[4]; uint8_t kind; uint8_t pad2b[31]; int16_t model; } SfDg2Info;
typedef struct SfDg2Opts { unsigned int pad0 : 12; unsigned int hitSong : 1; unsigned int pad13 : 3; uint8_t armorDiv; uint8_t pad03; int32_t pad[16]; } SfDg2Opts;
typedef void (*SfDg2Callback)(int32_t id, int32_t by);

extern SfDg2Gobj **gGobjArray;
extern SfDg2Info *gameObjectsInfo;
extern SfDg2Gobj *gPlayerInfo;
extern SfDg2Gobj *sf_gPlayer2Info;
extern uint8_t gMultiPlayerFlag;
extern int32_t D_8012D9B8;
extern SfDg2Opts gGameOptionFlags[];
extern uint8_t gSuperAmmo;
extern uint8_t D_801223DC;
extern int16_t gSysInfo;
extern SfDg2Callback sf_damage_damaged_callback_word;
extern SfDg2Vec D_801227AC;
extern SfDg2Vec D_8010D674;
extern int rand(void);
extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
extern int32_t NPCDebugGetNoDamageFlag(void);
extern void iDamageGetDir(int32_t *pos, SfDg2Gobj *from, int32_t *dir);
extern void GTEMath_VectorNormal(SfDg2Vec *in, SfDg2Vec *out);
extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
extern void NPCDamagedByPC(int32_t id);
extern void iDamageTerrainType18(int32_t from, int32_t *pos, int32_t arg);
extern void DamageShowObjectBulletHole(int32_t id, int32_t *pos, int32_t *normal);
extern void iDamageHandleCrossbowEffect(SfDg2Gobj *gobj, int32_t weapon, int32_t *kind);
extern void SysStopGobjXA(int32_t id);
extern void CASRequestAction(int32_t id, int32_t action);
extern void NPCIncapacitate(int32_t id);
extern int32_t NPCKill(int32_t id, int32_t from, SfDg2Vec *dir);
extern void DamageShowFlakJacketMsg(int32_t id);
extern void iDamageShowParticle(int32_t id, SfDg2Gobj *gobj, int32_t kind, int32_t *pos, int32_t *normal);
extern void NPCRadarRemove(int32_t id);
extern void iDamageDestroyedGobjChecks(SfDg2Gobj *gobj, int32_t by);
extern void DamageDeathCAS(int32_t id, int32_t type);
extern void SysPlaySong(int32_t type, int32_t song, SfDg2Gobj *gobj, int32_t *pos);
extern void AnimateGobjRequestHit(SfDg2Gobj *gobj, SfDg2Vec *dir, int32_t mode);
extern void AnimateGobjElectrocute(SfDg2Gobj *gobj);

static inline int32_t SfDg2BitTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    {
        int32_t word = index >> 5;
        uint32_t mask = 1 << (index & 0x1f);
        return bits[word] & mask;
    }
}

static inline uint8_t SfDg2Armored(SfDg2Gobj *o)
{
    int32_t r = 0;
    if (o == gPlayerInfo || o == sf_gPlayer2Info
        || (gameObjectsInfo[o->id].kind != 65 && (gameObjectsInfo[o->id].flags & 0x4000))) {
        r = 1;
    }
    return r;
}

/* Options record of a player: the first one outside the multiplayer levels. */
static inline int32_t SfDg2OptionsIndex(SfDg2Gobj *g)
{
    int32_t r = 0;
    if (gSysInfo >= 29) {
        if (g == gPlayerInfo) {
            r = 0;
        } else if (g == sf_gPlayer2Info) {
            r = 1;
        } else {
            r = -1;
        }
    }
    return r;
}

#define SF_DG2_IS_PLAYER_ID(i) ((i) == gPlayerInfo->id || (gMultiPlayerFlag && (i) == sf_gPlayer2Info->id))
#define SF_DG2_PLAYER_INDEX(g) ((g) == gPlayerInfo ? 0 : (g) == sf_gPlayer2Info ? 1 : -1)
void DamageGobjCAS2(int16_t id, int16_t from, int16_t by, int32_t amount, int32_t kind, int32_t aimed, int32_t *pos, int32_t *normal)
{
    SfDg2Vec dir;
    SfDg2Vec push;
    SfDg2Vec hitDir;
    SfDg2Gobj *gobj;
    SfDg2Health *health;
    int32_t type;
    uint8_t hurt;
    uint8_t isPlayer;
    int32_t weapon;
    int32_t armor;
    int32_t killed;
    int32_t action;
    int16_t hp;
    uint8_t live;
    SfDg2Callback cb;

    gobj = gGobjArray[id];
    /* FORCED (publisher r10): health and gobj->health are mixed below for the same record (reads through gobj->health, writes
     * through health); either form throughout is not exact. */
    health = gobj->health;
    type = health->type;
    hurt = 1;
    /* FORCED (publisher r10): '? 1 :' spelling of a boolean or; the plain || form is not exact. */
    isPlayer = gobj == gPlayerInfo ? 1 : gobj == sf_gPlayer2Info;
    if (SF_DG2_IS_PLAYER_ID(from) && gobj->state == 2) {
        NPCDamagedByPC(id);
    }
    if (from != -1 && (uint8_t)(gGobjArray[from]->state - 1) < 2) {
        SfDg2Gobj *s = gGobjArray[from];

        if (s == gPlayerInfo || s == sf_gPlayer2Info) {
            weapon = s->joy->weapon;
        } else {
            weapon = gameObjectsInfo[s->id].flags & 0x3f;
        }
    } else {
        weapon = 0;
    }
    if (weapon == 18) {
        iDamageTerrainType18(from, pos, 0);
        return;
    }
    if (aimed != 0 && weapon != 24 && weapon != 27 && weapon != 28 && weapon != 18) {
        DamageShowObjectBulletHole(id, pos, normal);
    }
    if ((gMultiPlayerFlag && isPlayer && gobj->health->armor != 0 && amount != 0x7FFF)
        || (((gobj->health->hp == 0x7FFF && gobj->state == 2 && type != 19)
             || (weapon != 15 && weapon != 12 && weapon != 28 && weapon != 29 && gobj->health->armor != 0
                 && (SfDg2Armored(gobj) || isPlayer)
                 && (amount < 0 || !(SF_DG2_IS_PLAYER_ID(from) && D_8012D9B8 != 0))))
            && (from != -1 || type == 77) && weapon != 24 && weapon != 31 && weapon != 18 && amount != 0x7FFF)) {
        kind = 23;
    } else if (gobj->state == 2 && SfDg2Armored(gobj) && type == 18) {
        gobj->health->armor = 0;
    }
    if ((uint8_t)(gobj->state - 1) >= 2) {
        iDamageHandleCrossbowEffect(gobj, weapon, &kind);
    } else {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x1F0000, 0, 0, 0);
    }
    if (amount == -2 && gobj->health->hp != amount) {
        if ((uint8_t)(gobj->state - 1) < 2 && gobj->health->hp > 0 && kind != 23) {
            SysStopGobjXA(gobj->id);
            gobj->health->hp = -2;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x110000, 0, 0, 0);
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
            CASRequestAction(id, type);
            NPCIncapacitate(id);
            if (!isPlayer && NPCKill(id, from, &dir)) {
                push = dir;
                gobj->move->velocity.x = 0;
                gobj->move->velocity.y = 0;
                gobj->move->velocity.z = 0;
                gobj->move->impulse.x += push.x;
                gobj->move->impulse.y += push.y;
                gobj->move->impulse.z += push.z;
            }
        } else if (kind == 23) {
            if (SF_DG2_IS_PLAYER_ID(from)) {
                DamageShowFlakJacketMsg(id);
            }
        }
        return;
    }
    if (type != 77 && type != 19 && type != 82) {
        iDamageShowParticle(from, gobj, kind, pos, normal);
    }
    if (gobj->health->hp == -2 && amount != -2) {
        health->hp = -1;
        SysStopGobjXA(gobj->id);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0xD0000, 0, 0, 0);
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
        NPCRadarRemove(gobj->id);
        iDamageDestroyedGobjChecks(gobj, by);
    }
    hp = gobj->health->hp;
    if (hp == -1 || hp == 0) {
        return;
    }
    if (hp == -2) {
        return;
    }
    live = hp != 0x7FFF;
    if (live) {
        if (amount < 0) {
            amount = -amount;
        }
        if (kind == 23) {
            armor = gobj->health->armor;
            if (SF_DG2_IS_PLAYER_ID(from)) {
                DamageShowFlakJacketMsg(id);
            }
            if (!SF_DG2_IS_PLAYER_ID(from) || !gSuperAmmo) {
                hurt = 0;
                if (gMultiPlayerFlag) {
                    armor -= amount * 100 / gGameOptionFlags[SF_DG2_PLAYER_INDEX(gobj)].armorDiv;
                } else {
                    armor -= amount;
                }
            }
            if (armor <= 0) {
                armor = 0;
                if (gobj->state == 2) {
                    gameObjectsInfo[gobj->id].flags &= ~0x4000;
                }
            }
            gobj->health->armor = armor;
        }
        if (hurt) {
            if (amount < gobj->health->hp && gobj->health->hp != 0x7FFF) {
                health->hp -= amount;
            } else if (NPCDebugGetNoDamageFlag() && isPlayer) {
                gobj->health->hp = 150;
            } else {
                health->hp = 0;
            }
        }        if (gobj->health->hp == 0) {
            if (gobj->brain == 0 || gobj->brain->flags4 >= 0) {
                SysStopGobjXA(gobj->id);
            }
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0xD0000, 0, 0, 0);
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gobj->id | 0x280000, 0, 0, 0);
            if (gobj->cas != 0) {
                killed = 0;
                if (!isPlayer) {
                    action = NPCKill(id, from, &dir);
                    if (action) {
                        type = action;
                        killed = 1;
                    }
                } else {
                    CASRequestAction(id, 14);
                    gobj->joy->onFire = 0;
                }
                if (!isPlayer && !killed && SfDg2BitTest(gobj->cas, 1)
                    && ((uint32_t)(type - 16) < 2 || type == 19) && rand() % 100 > 40) {
                    CASRequestAction(id, rand() % 6 + 101);
                } else {
                    CASRequestAction(id, type);
                }
                DamageDeathCAS(id, type);
                if ((killed || type == 18) && (uint8_t)(gobj->state - 1) < 2) {
                    if (killed) {
                        push = dir;
                        gobj->move->velocity.x = 0;
                        gobj->move->velocity.y = 0;
                        gobj->move->velocity.z = 0;
                    } else {
                        if (!isPlayer) {
                            if (gameObjectsInfo[id].model == 93) {
                                gobj->move->mode = 3;
                            } else {
                                gobj->move->mode = 5;
                            }
                        }
                        if (from != -1) {
                            iDamageGetDir(pos, gGobjArray[from], &dir.x);
                            dir.x = -dir.x;
                            dir.y = -dir.y;
                            dir.z = -dir.z;
                            dir.y = 0;
                            GTEMath_VectorNormal(&dir, &dir);
                            push.x = EGSMathFIXMul(dir.x, -0x18000);
                            push.y = EGSMathFIXMul(dir.y, -0x18000);
                            push.z = EGSMathFIXMul(dir.z, -0x18000);
                            push.y += 0x1C000;
                        } else {
                            iDamageGetDir(&D_801227AC.x, gobj, &dir.x);
                            dir.y = 0;
                            GTEMath_VectorNormal(&dir, &dir);
                            push.x = EGSMathFIXMul(dir.x, -0x18000);
                            push.y = EGSMathFIXMul(dir.y, -0x18000);
                            push.z = EGSMathFIXMul(dir.z, -0x18000);
                            push.y += 0x20000;
                        }
                    }
                    gobj->move->impulse.x += push.x;
                    gobj->move->impulse.y += push.y;
                    gobj->move->impulse.z += push.z;
                }
            } else {
                DamageDeathCAS(id, type);
            }
            iDamageDestroyedGobjChecks(gobj, by);
        } else {
            if ((uint8_t)(gobj->state - 1) < 2) {
                hitDir = D_8010D674;
                if (from != -1) {
                    iDamageGetDir(pos, gGobjArray[from], &hitDir.x);
                }
                if (isPlayer) {
                    if (!D_801223DC) {
                        if (gSysInfo >= 19 && gGameOptionFlags[SfDg2OptionsIndex(gobj)].hitSong) {
                            SysPlaySong(2, rand() % 5 + 42, gobj, 0);
                        } else {
                            SysPlaySong(1, rand() % 5 + 27, gobj, 0);
                        }
                        if (hitDir.x != 0 || hitDir.y != 0 || hitDir.z != 0) {
                            AnimateGobjRequestHit(gobj, &hitDir, 0);
                        } else {
                            AnimateGobjElectrocute(gobj);
                        }
                    }
                } else if (hitDir.x != 0 || hitDir.y != 0 || hitDir.z != 0) {
                    AnimateGobjRequestHit(gobj, &hitDir, 1);
                }
            }
            cb = sf_damage_damaged_callback_word;
            if (cb != 0) {
                cb(id, by);
            }
        }
    } else {
        gobj->health->pending = 0;
    }
    if (live || gobj->state == 13 || gSysInfo == 2) {
        SysPostMessage(12, 4, by, id, 0, 0, 0, 0);
    }
}
/* SF3 unit: damage_gobj_cas | DamageGobjCAS */
/* SF3 MAIN 0x8008CCC0 (2,360 B). DamageGobjCAS: name from the SF2 prototype (SF2 0x80086378, 2,044 B; SF3 code is reconstructed
 * independently - weak twin). Resolves the hit position/direction of a damaged object (frame, sniper target, aim records or
 * iDamageGetDir), skips taser hits on other body parts, then queues a delayed damage packet or calls DamageGobjCAS2 at once.
 * Draft by match-main (round 13, dg9.c, 3 words off); closed in match-ovl round 15: the taser part helper takes an int16_t part
 * (the value it is compared with, health->part, is int16_t); empty if-arms rewritten as negated tests; weapon camera field.
 * FORCED (1): the hitArg second extern name for D_80138644 (see the declaration). Field names are guesses. */
#include "sf3/recovered.h"

static inline int32_t sfTaserPart(int16_t part)
{
    int32_t r;
    if (part == 1022)
        r = -2;
    else
        r = part;
    return r;
}

void DamageGobjCAS(int16_t id, int32_t action)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; })
    typedef struct SfDgcVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDgcVec;
    typedef struct SfDgcFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfDgcFrame;
    typedef struct SfDgcAnim {
        int32_t visible;
        uint8_t pad04[8];
        SfDgcFrame *frame;
        uint8_t pad10[8];
        SfDgcFrame **frames;
    } SfDgcAnim;
    typedef struct SfDgcHealth {
        uint8_t pad00[2];
        int16_t damage;
        int16_t from;
        uint8_t pad06[2];
        int16_t limit;
        int16_t by;
        int16_t part;
        int16_t type;
    } SfDgcHealth;
    typedef struct SfDgcTarget {
        int16_t id;
        uint8_t pad02[64];
        int16_t id2;
        uint8_t pad44[8];
        SfDgcVec pos;
        SfDgcVec aim_pos;
        SfDgcVec dir;
        SfDgcVec aim_dir;
    } SfDgcTarget;
    typedef struct SfDgcWeapon {
        uint8_t pad00[228];
        int32_t type;
        uint8_t pad0e8[16];
        uint8_t ***camera;
        uint8_t pad0fc[288];
        int32_t sniper;
    } SfDgcWeapon;
    typedef struct SfDgcObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[4];
        SfDgcAnim *anim;
        uint8_t pad0c[4];
        void *bits;
        SfDgcTarget *target;
        SfDgcHealth *health;
        uint8_t pad1c[4];
        SfDgcWeapon *weapon;
        uint8_t pad24[2];
        uint8_t state;
    } SfDgcObj;
    typedef struct SfDgcPacket {
        int32_t x;
        int32_t z;
        int16_t y;
        int16_t nx;
        int16_t ny;
        int16_t nz;
        int16_t target;
        int16_t part;
        int16_t from;
        int16_t by;
        int32_t damage;
        uint32_t delay : 8;
        uint32_t next : 8;
        uint32_t aimed : 1;
        uint32_t repeat : 4;
    } SfDgcPacket;
    typedef struct { uint32_t low : 6, part : 10, high : 16; } SfDgcTaser;
    extern SfDgcObj **gGobjArray_[] __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfo_[] __asm__("gameObjectsInfo");
    extern SfDgcObj *gPlayerInfo_[] __asm__("gPlayerInfo");
    extern SfDgcObj *sf_gPlayer2Info_[] __asm__("sf_gPlayer2Info");
    extern uint8_t gMultiPlayerFlag_[] __asm__("gMultiPlayerFlag");
    extern int16_t particleTaserState_[] __asm__("particleTaserState");
    extern SfDgcTaser D_80132FE4[];
    extern SfDgcVec D_80138644;
    /* FORCED: second extern name for D_80138644, used only as the attacker-branch iDamageGetDir argument; with
     * &D_80138644 there gcc CSEs the address into the .x store ('sw v0,0(a0)'), retail stores .x directly. */
    extern SfDgcVec hitArg __asm__("D_80138644");
    extern SfDgcVec *SniperGetTarget(SfDgcObj *gobj, int32_t b);
    extern SfDgcVec *SniperGetTargetHighVelocity(SfDgcObj *gobj, int32_t id);
    extern void iDamageGetDir_(SfDgcVec *point, SfDgcObj *gobj, SfDgcVec *out) __asm__("iDamageGetDir");
    extern int rand(void);
    extern int32_t ParticleDamageDelay(int32_t index, SfDgcVec *pos);
    extern SfDgcPacket *iDamagePacketAlloc_(void) __asm__("iDamagePacketAlloc");
    extern void ParticleTracer(SfDgcObj *gobj, SfDgcVec *target, int32_t unused);
    extern void DamageGobjCAS2_(int32_t target, int32_t from, int32_t by, int32_t part, int32_t damage, int32_t aimed,
                                SfDgcVec *pos, SfDgcVec *dir) __asm__("DamageGobjCAS2");
    SfDgcVec dir;
    int32_t from;
    uint8_t aimed = 0;
    SfDgcPacket *packet = 0;
    SfDgcObj *gobj = (*gGobjArray_)[id];
    SfDgcHealth *health = gobj->health;
    int32_t by = health->by;
    SfDgcObj *attacker;
    SfDgcTarget *target;
    SfDgcFrame *frame;
    int32_t delay;
    int32_t damage;
    int32_t repeat;
    int32_t w;

    from = health->from;
    if (by != -1) {
        attacker = (*gGobjArray_)[by];
    } else {
        attacker = 0;
    }
    if (gobj->anim->visible == 0 && (attacker == *gPlayerInfo_ || attacker == *sf_gPlayer2Info_)) {
        if (!((gobj == *gPlayerInfo_ || gobj == *sf_gPlayer2Info_) && BIT_ARRAY_TEST(gobj->bits, 0x24))
            && (*gameObjectsInfo_)[id * 76 + 42] != 0x5d && (*gameObjectsInfo_)[id * 76 + 42] != 11)
            return;
    }
    if (gobj->health->limit == 0x7fff && !((uint32_t)(gobj->state - 1) < 2)) {
        gobj->health->part = 0;
    }
    if (gobj->health->type == 0x892 && gobj->state != 15) {
        SfDgcFrame *f = gobj->anim->frame;
        D_80138644.x = f->x;
        D_80138644.y = f->y;
        D_80138644.z = f->z;
        D_80138644.y = -D_80138644.y;
        dir = gobj->target->dir;
    } else if (from != -1 && (uint32_t)(attacker->state - 1) < 2) {
        target = attacker->target;
        if (gobj->state != 2)
            aimed = 1;
        if ((attacker == *gPlayerInfo_ || attacker == *sf_gPlayer2Info_) && attacker->weapon->sniper != 0) {
            if (attacker->weapon->type != 21) {
                D_80138644 = *SniperGetTarget(attacker, 0);
            } else {
                D_80138644 = *SniperGetTargetHighVelocity(attacker, id);
            }
            dir = target->dir;
        } else if (id == target->id) {
            D_80138644 = target->pos;
            dir = target->dir;
        } else if (id == target->id2) {
            D_80138644 = target->aim_pos;
            dir = target->aim_dir;
        } else {
            SfDgcFrame *f;
            f = gobj->anim->frame;
            D_80138644.x = f->x;
            D_80138644.y = f->y;
            D_80138644.z = f->z;
            D_80138644.y = -D_80138644.y;
            iDamageGetDir_(&hitArg, attacker, &dir);
            aimed = 0;
        }
    } else {
        if ((uint32_t)(gobj->state - 1) < 2) {
            frame = gobj->anim->frames[rand() % 15];
            D_80138644.x = frame->x;
            D_80138644.y = frame->y;
            D_80138644.z = frame->z;
            D_80138644.y = -D_80138644.y;
        } else {
            frame = gobj->anim->frame;
            D_80138644.x = frame->x;
            D_80138644.y = frame->y;
            D_80138644.z = frame->z;
            D_80138644.y = -D_80138644.y;
        }
        if (by != -1) {
            iDamageGetDir_(&D_80138644, (*gGobjArray_)[by], &dir);
        } else {
            SfDgcFrame *c = (SfDgcFrame *)**(*gPlayerInfo_)->weapon->camera;
            dir.x = c->x;
            dir.y = c->y;
            dir.z = c->z;
            dir.y = -dir.y;
            dir.x -= D_80138644.x;
            dir.y -= D_80138644.y;
            dir.z -= D_80138644.z;
        }
    }
    if (!((by == (*gPlayerInfo_)->id || (*gMultiPlayerFlag_ && by == (*sf_gPlayer2Info_)->id)) && attacker->weapon->type == 23
        && *particleTaserState_ == 0 && health->part != sfTaserPart(D_80132FE4->part))) {
        damage = gobj->health->damage;
        if (from < 0) {
            DamageGobjCAS2_(id, from, by, health->part, damage, aimed, &D_80138644, &dir);
        } else {
            repeat = 0;
            if (from != -1) {
                if (attacker == *gPlayerInfo_ || attacker == *sf_gPlayer2Info_) {
                    w = attacker->weapon->type;
                } else {
                    w = *(uint16_t *)((*gameObjectsInfo_) + attacker->id * 76 + 36) & 0x3f;
                }
                if (w != 30) {
                    delay = ParticleDamageDelay(by, &D_80138644);
                    goto have_delay;
                }
            }
            delay = 3;
            if (gobj->health->limit != 0x7fff) {
                repeat = (rand() & 3) + 7;
            }
        have_delay:
            if (delay > 0) {
                packet = iDamagePacketAlloc_();
            }
            if (packet != 0) {
                packet->damage = damage;
                packet->target = id;
                packet->repeat = repeat;
                packet->delay = delay + 1;
                packet->from = from;
                packet->by = by;
                packet->part = health->part;
                packet->aimed = aimed;
                packet->x = D_80138644.x;
                packet->y = D_80138644.y;
                packet->z = D_80138644.z;
                packet->nx = dir.x;
                packet->ny = dir.y;
                packet->nz = dir.z;
            } else {
                DamageGobjCAS2_(id, from, by, health->part, damage, aimed, &D_80138644, &dir);
            }
            if (by != -1) {
                ParticleTracer(attacker, &D_80138644, 0);
            }
        }
    }
    if ((by == (*gPlayerInfo_)->id || (*gMultiPlayerFlag_ && by == (*sf_gPlayer2Info_)->id)) && attacker->weapon->type == 23) {
        return;
    }
    health->by = -1;
    health->from = -1;
}

/* SF3 unit: damage_death_cas | DamageDeathCAS */
#include "sf3/recovered.h"

/* gPlayerInfo is the SF2 prototype SYPHON.MAP counterpart name; the second
 * player record name gPlayer2Info is a guess. */
extern SfAddress gPlayerInfo;
extern SfAddress gPlayer2Info;

void SniperSetMode(SfAddress gobj, uint32_t mode);
void EGSAnimShowDetailDef(SfAddress anim);

void DamageDeathCAS(int16_t index)
{
    SfAddress gobj = gGobjArray[index];
    int16_t *hitpoints = (int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x18u) + 8u);

    if (*hitpoints != -2) {
        *hitpoints = -1;
    }
    if (gobj == gPlayerInfo || gobj == gPlayer2Info) {
        *(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x18u) + 6u) = 0;
        if (*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gobj + 0x20u) + 0x21cu) != 0) {
            SniperSetMode(gobj, 0);
        }
    }
    if ((uint8_t)(*(uint8_t *)(uintptr_t)(gobj + 0x26u) - 1) >= 2) {
        SfAddress anim = *(SfAddress *)(uintptr_t)(gobj + 8u);

        if (*(uint8_t *)(uintptr_t)(anim + 10u) & 8) {
            EGSAnimShowDetailDef(anim);
        }
    }
}

/* SF3 unit: damage_terrain_internal | iDamageTerrain */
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
/* SF3 unit: damage_terrain | DamageTerrain */
#include "sf3/recovered.h"

/* DamageTerrain: SYPHON.MAP name by position (between iDamageTerrain and DamageShowTerrainBulletHole) with the same SF2 references. */

/* DamageTerrain: SYPHON.MAP name by position (between iDamageTerrain and DamageShowTerrainBulletHole) with the same
 * SF2 references (gGobjArray, gPlayerInfo / player 2 gobj, gameObjectsInfo, iDamageHandleCrossbowEffect, iDamageTerrain):
 * picks the attacker's weapon type and forwards the hit to iDamageTerrain. */
typedef struct SfDamageObjectInfo {
    uint8_t pad_00[36];
    uint16_t flags_24;
    uint8_t pad_26[4];
    uint8_t kind_2a;
    uint8_t pad_2b[33];
} SfDamageObjectInfo;

extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x594");
extern SfDamageObjectInfo *gameObjectsInfo_far;
extern void iDamageHandleCrossbowEffect(uint8_t *, int32_t, int32_t *);
extern void iDamageTerrain(int32_t, uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);

void DamageTerrain(int32_t index, int32_t a1, int32_t a2, int32_t a3, int32_t effect)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[index];
    int32_t type;

    if (gobj == gPlayerInfo || gobj == gPlayer2Gobj[0]) {
        type = *(int32_t *)(*(uint8_t **)(gobj + 32) + 228);
    } else {
        type = gameObjectsInfo_far[*(int16_t *)(gobj + 2)].flags_24 & 0x3F;
    }
    if (gameObjectsInfo_far[index].kind_2a == 24) {
        type = gobj[0];
    }
    iDamageHandleCrossbowEffect(0, type, &effect);
    iDamageTerrain(index, gobj, type, a1, a2, a3, effect);
}
/* SF3 unit: damage_terrain_bullet_hole | DamageShowTerrainBulletHole */
#include "sf3/recovered.h"

SfAddress BulletTextureGet(uint32_t type);
void EGSDisplayRegisterDamage(uint32_t a, uint32_t b, uint32_t c, SfAddress texture, uint32_t flags);

void DamageShowTerrainBulletHole(uint32_t a, uint32_t b, uint32_t c, uint32_t type)
{
    SfAddress texture = BulletTextureGet(type);

    if (texture != 0) {
        EGSDisplayRegisterDamage(a, b, c, texture, 0);
    }
}

/* SF3 unit: damage_terrain_with_bullet_hole | DamageTerrainWithBulletHole */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/damage_terrain.c, SF2 retail 0x8008B2A8); names from the SF2 SYPHON.MAP. */

void DamageTerrainWithBulletHole(int32_t index, int32_t a1, int32_t a2, int32_t a3, int32_t effect)
{
    extern SfAddress gPlayerInfo[];
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iDamageTerrain(int32_t, uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void iDamageHandleCrossbowEffect(uint8_t *, int32_t, int32_t *);
    extern void DamageShowTerrainBulletHole(int32_t, int32_t, int32_t, int32_t);
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    int32_t type;
    if (gobj == (uint8_t *)gPlayerInfo[0] || gobj == (uint8_t *)gPlayerInfo[0x165])
        type = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
    else
        type = *(uint16_t *)(gameObjectsInfo_far[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
    if (effect != 25) {
        if (type != 28)
            DamageShowTerrainBulletHole(a1, a2, a3, effect);
        else
            iDamageHandleCrossbowEffect(0, 28, &effect);
    }
    iDamageTerrain(index, gobj, type, a1, a2, a3, effect);
}

/* SF3 unit: damage_show_object_bullet_hole | DamageShowObjectBulletHole */
#include "sf3/recovered.h"

/* DamageShowObjectBulletHole: SYPHON.MAP name by position (after DamageTerrainWithBulletHole) with the same SF2 references (gGobjArray, BulletTextureGet, xDir, EGSDisplayRegisterDamage). */

/* xDir is the SF2 prototype SYPHON.MAP counterpart name of the direction vector passed to EGSDisplayRegisterDamage. */
extern uint8_t xDir[];

SfAddress BulletTextureGet(uint32_t type);
void EGSDisplayRegisterDamage(uint32_t a, uint32_t b, void *dir, SfAddress texture, void *gobj);

void DamageShowObjectBulletHole(int16_t id, uint32_t a, uint32_t b)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    SfAddress texture;

    if (gobj[38] == 2) {
        return;
    }
    if (!(gobj[36] & 0x80)) {
        return;
    }
    texture = BulletTextureGet(*(int16_t *)(*(uint8_t **)(gobj + 24) + 2));
    if (texture == 0) {
        return;
    }
    if (gobj[38] == 2) {
        return;
    }
    EGSDisplayRegisterDamage(a, b, xDir, texture, gobj);
}
/* SF3 unit: damage_gobj | DamageGOBJ */
/* Adapted from SF2 src/recovered/sf2_sweep_round31.c.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

struct SfGlPart;

/* Record an object hit and dispatch its weapon or character reaction. */
void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type)
{
    typedef struct { int16_t h0; int16_t h2; int16_t from; int16_t h6; int16_t health; int16_t by; int16_t amount; int16_t type; } SfDgHealth;
    typedef struct { int32_t w0; int32_t w4; } SfDgTune;
    typedef struct { uint8_t pad[12]; uint8_t mode; } SfDgCas;
    typedef struct { int16_t targetId; int16_t pad[37]; int32_t targetPos[4]; int32_t aimPos[4]; } SfDgAim;
    typedef struct SfDgGobj {
        int16_t h0; int16_t id; int32_t w4; int32_t w8; int32_t w12;
        SfDgCas *cas; SfDgAim *aim; SfDgHealth *health; SfDgTune *tune; uint8_t *info;
        uint8_t flags; uint8_t b37; uint8_t kind;
    } SfDgGobj;
    typedef struct { uint32_t flags; int32_t pad[16]; } SfDgOpts;
    typedef struct { int32_t pos[3]; int32_t active; } SfDgLos;
    extern SfDgGobj **sfDgGobjs __asm__("gGobjArray");
    extern uint8_t *sfDgInfos __asm__("gameObjectsInfo");
    extern SfDgGobj *sfDgP1 __asm__("gPlayerInfo");
    extern SfDgGobj *sfDgP2 __asm__("sf_gPlayer2Info");
    extern SfDgGobj *sfDgP1id __asm__("D_8012D79C");
    extern SfDgOpts sfDgOpts[] __asm__("gGameOptionFlags");
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gSuperAmmo;
    extern SfDgLos mLosOverride;
    extern struct SfGlPart *sfDgGrenade(int32_t from, int32_t *pos) __asm__("ParticleGrenadeLauncher");
    extern void sfDgTearGas(int32_t from, int32_t *pos) __asm__("ParticleTearGasLauncher");
    extern void sfDgCasRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void sfDgCas(int32_t id, int32_t action) __asm__("DamageGobjCAS");
    extern void sfDgReact(uint8_t *target, uint8_t *attacker) __asm__("NPCKillParachuter");
    SfDgGobj *target;
    SfDgGobj *attacker;
#ifdef SF_PS1_MATCHING
    register uint32_t weapon __asm__("$10");
#else
    uint32_t weapon;
#endif
    int32_t *pos;
    int16_t scaled;
    target = sfDgGobjs[to];
    /* Retail compares the object address with the player IDs in this test. */
    if (gMultiPlayerFlag && ((int32_t)target == sfDgP1id->id || (int32_t)target == sfDgP2->id)) {
        if (!((sfDgOpts[target == sfDgP1 ? 0 : target == sfDgP2 ? 1 : -1].flags >> 8) & 1))
            return;
    }
    if (from != -1) {
        attacker = sfDgGobjs[from];
        weapon = 0;
        if (attacker->kind == 1 || attacker->kind == 2) {
            if (attacker == sfDgP1 || attacker == sfDgP2)
                weapon = *(int32_t *)(attacker->info + 228);
            else {
#ifdef SF_PS1_MATCHING
                register int32_t attackerId __asm__("$3") = attacker->id;
                register uint32_t raw __asm__("$2");
#else
                int32_t attackerId = attacker->id;
                uint32_t raw;
#endif
                raw = *(uint16_t *)(sfDgInfos + attackerId * 76 + 36);
                weapon = raw & 0x3f;
            }
        }
    } else {
        attacker = 0;
        weapon = 0;
    }
    if (attacker != 0) {
        if (attacker != sfDgP1 && attacker != sfDgP2) {
            if (attacker->kind == 2 && (attacker->tune->w4 & 1) && (target->kind == 1 || target->kind == 2))
                amount = 32767;
        } else {
            if (!(target->kind == 1 || target->kind == 2)) {
                if (weapon == 23 || weapon == 28) {
                    if (target->kind != 4 && target->kind != 14) {
                        amount = 0;
                        if (sfDgInfos[target->id * 76 + 42] == 97)
                            return;
                    } else {
                        amount = target->health->health;
                    }
                } else if (amount == -2) {
                    amount = 0;
                }
            }
            if (gSuperAmmo && amount != -2) {
                if (target == sfDgP1 || target == sfDgP2)
                    return;
                scaled = amount * 10;
                if (amount < scaled)
                    amount = scaled;
                else
                    amount = 32767;
            }
        }
    }
    if (target->kind == 2 && target->tune != 0 && !(target->tune->w0 & 0x80)) {
        if (target->health->health < amount) {
            target->health->health = 0;
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)target->id | 0xD0000, 0, 0, 0);
        }
        return;
    }
    if (type != 2194 && (weapon == 24 || weapon == 27)) {
        if (to == attacker->aim->targetId) {
            if ((to == sfDgP1->id || (gMultiPlayerFlag && to == sfDgP2->id)) && mLosOverride.active > 0)
                pos = mLosOverride.pos;
            else
                pos = attacker->aim->targetPos;
        } else {
            pos = attacker->aim->aimPos;
        }
        if (weapon == 24)
            sfDgGrenade(from, pos);
        else
            sfDgTearGas(from, pos);
        return;
    }
    target->health->from = from;
    target->health->by = by;
    target->health->amount = (from != -1 && (target->flags & 0x10)) ? 0 : amount;
    target->health->type = type;
    if (target->cas != 0 && target->health->health > 0) {
        if (to != sfDgP1->id && !(gMultiPlayerFlag && to == sfDgP2->id)) {
            if (target->cas->mode == 17)
                sfDgReact((uint8_t *)target, (uint8_t *)attacker);
        }
        sfDgCasRequest(to, 15);
    }
    sfDgCas(to, 15);
}

/* SF3 unit: damage_destroy_immediately | DamageDestroyImmediately */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/damage_wrappers.c, SF2 retail 0x8008BA18); names from the SF2 SYPHON.MAP. */

void DamageDestroyImmediately(uint32_t attacker, int32_t index)
{
    extern void iDamageDestroyedGobjChecks(uint8_t *gobj, int32_t attacker);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    *(int16_t *)(*(uint8_t **)(object + 0x18) + 8) = -1;
    iDamageDestroyedGobjChecks(object, (int16_t)attacker);
    if (object[0x26] == 2 && *(SfAddress *)(object + 0x1C) == 0) {
        object[0x27] |= 2;
        return;
    }
    SysPostMessage(12, 5, attacker, index, 0, 0, 0, 0);
}

/* SF3 unit: damage_gobj_destroy | DamageGOBJDestroy */
#include "sf3/recovered.h"

typedef struct SfDamageHealthView {
    uint8_t pad_00[4];
    int16_t killer_04;
    uint16_t value_06;
    uint16_t value_08;
    int16_t attacker_0a;
    uint16_t total_0c;
    int16_t cause_0e;
} SfDamageHealthView;

typedef struct SfDamageGobjView {
    uint8_t pad_00[2];
    int16_t index_02;
    uint8_t pad_04[0x14];
    SfDamageHealthView *health_18;
} SfDamageGobjView;

void DamageGobjCAS();
void DamageGOBJDestroy(gobj, attacker, cause) SfDamageGobjView *gobj; SfDamageGobjView *attacker; int16_t cause;
{
    SfDamageHealthView *h;
    gobj->health_18->cause_0e = cause;
    gobj->health_18->killer_04 = -1;
    h = gobj->health_18;
    if (attacker) {
        h->attacker_0a = attacker->index_02;
    } else {
        h->attacker_0a = -1;
    }
    gobj->health_18->total_0c = gobj->health_18->value_06 + gobj->health_18->value_08;
    DamageGobjCAS(gobj->index_02, 15);
}

/* SF3 unit: damage_kill_all_people | DamageKillAllPeople */
#include "sf3/recovered.h"

/* DamageKillAllPeople: name from the SF2 prototype SYPHON.MAP (neighbour after DamageGOBJDestroy, same 276-byte size as SF2 0x8008BB4C); destroys every person/NPC game object, using DamageDestroyImmediately for flagged NPCs. */

extern SfAddress *gGobjArray;
extern int32_t gLevelGameObjCount;
extern uint8_t NPCEndActivationFlag;
extern void DamageDestroyImmediately(int32_t attacker, int32_t index);
extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int16_t type);

void DamageKillAllPeople(int32_t attacker, int16_t type)
{
    uint8_t *source = 0;
    int32_t i;
    uint8_t *object;    uint8_t kind;
    if (attacker >= 0) source = (uint8_t *)(uintptr_t)gGobjArray[attacker];
    for (i = 0; i < gLevelGameObjCount; i++) {
        object = (uint8_t *)(uintptr_t)gGobjArray[i];
        if (object) {
            kind = object[0x26];
            if (kind == 1 || kind == 2) {
                if (kind == 2 && (*(uint32_t *)(*(uint8_t **)(object + 0x1C) + 12) & 0xF00) == 0xF00)
                    DamageDestroyImmediately(attacker, i);
                else
                    DamageGOBJDestroy(object, source, type);
            }
        }
    }
    NPCEndActivationFlag = 1;
}
/* SF3 unit: damage_radius | DamageRadius */
#include <stdint.h>

/* DamageRadius (SF3 0x8008E3E4, 2072 bytes): radius damage. Walks the player bucket list (player 1 last), skips the
 * owner / dead / untargetable gobjs, measures the fuzzy distance to each, line-of-sight checks players against
 * geometry and blocking gobjs, then applies full damage inside 'inner' (or the -2 knock-back request), linear
 * falloff to 'outer', and sets fire for type-18 explosions. Returns the hit count.
 * Ported from the SF2 twin DamageRadius (SF2 0x8008BC60, same size; SF2 claude-main
 * src/recovered/sf2_claude_main_b_forced_r2.c). SF3 changes: bucket lists at weapon +0xF8 (SF2 +0xE0), damage
 * origin arenaDamageOrigin, LOS override count D_8013845C, fire flag D_801223DC; the unused 'ppt' alias of SF2
 * removed (not needed in SF3). Flags --dont-force-G0 --expand-div, absolute externs.
 *
 * FORCED: 2 constructs (SF2 had the same two; owner rules 2026-12-13, last resort; row "forced_match"):
 *   block-local off = id * 4 bound to $2 (register hint) and passed to an empty volatile asm (keep-live), so the
 *   gGobjArray index shift and 'stop = 0' are emitted before the gGobjArray load as in retail (retail leaves that
 *   load delay unfilled). Natural best: 2068/2072 bytes, only difference 'stop = 0' scheduled into that delay slot
 *   (tried: stop = 0 before/after the id and obj statements, at the loop top, int32_t stop, gGobjArray[0][id]
 *   view, a single barrier, a keep-live of stop or of a plain off temporary: none matches).
 */
extern uint8_t gMultiPlayerFlag;

typedef struct SfDrGobjFlags { uint8_t pad00[36]; uint32_t flags; } SfDrGobjFlags; static inline int SfDrBlocks(void *o) { return (((SfDrGobjFlags *)o)->flags & 0xff0010) == 0x80000; } int32_t DamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer, int32_t type, uint8_t flags)
{
    /* FORCED (2 constructs, see header): block-local off = id * 4 held in $2 (register hint) and passed to an empty volatile asm (keep-live / scheduling barrier) so the gGobjArray index shift and stop = 0 are emitted before the gGobjArray load as in retail (retail leaves the load delay unfilled). The natural form (no constructs) is 2068/2072 bytes, ratio 0.999: gcc schedules stop = 0 into that load delay slot; everything else matches. */
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *p_ = (uint32_t *)(ptr); \
        uint32_t *bits_ = p_; \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)p_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)p_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; })
    typedef struct SfDrVec {
        int32_t x;
        int32_t y;
        int32_t z;
        int32_t pad;
    } SfDrVec;
    typedef struct SfDrFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfDrFrame;
    typedef struct SfDrAnim {
        uint8_t pad00[12];
        SfDrFrame *frame;
        uint8_t pad10[4];
        uint16_t flags;
    } SfDrAnim;
    typedef struct SfDrNode {
        SfDrAnim *anim;
        uint8_t pad04[4];
        struct SfDrNode *next;
    } SfDrNode;
    typedef struct SfDrHealth {
        uint8_t pad00[8];
        int16_t hp;
    } SfDrHealth;
    typedef struct SfDrBrain {
        uint32_t flags0;
        uint32_t flags4;
    } SfDrBrain;
    typedef struct SfDrList {
        uint8_t pad00[0x8c];
        struct SfDrNode *head;
    } SfDrList;
    typedef struct SfDrWeapon {
        uint8_t pad00[0xf8];
        SfDrList **lists;
    } SfDrWeapon;
    typedef struct SfDrInfo {
        uint8_t pad00[74];
        int16_t kind;
    } SfDrInfo;
    typedef struct SfDrObj {
        uint8_t requested;
        uint8_t pad01;
        int16_t id;
        uint8_t pad04[4];
        SfDrAnim *anim;
        uint8_t pad0c[4];
        void *bits;
        void *target;
        SfDrHealth *health;
        SfDrBrain *brain;
        struct SfDrWeapon *weapon;
        uint8_t pad24[2];
        uint8_t state;

    } SfDrObj;
    typedef struct SfDrHit {
        uint32_t unused;
        uint32_t depth;
        uint32_t type;
        uint8_t pad0c[60];
        SfDrAnim *object;
    } SfDrHit;
    typedef struct SfDrQuery {
        SfDrVec *from;
        SfDrVec *to;
        int32_t a;
        int32_t b;
        int32_t pad10[3];
        uint8_t *result;
        int32_t c[5];
        int32_t pad34;
    } SfDrQuery;
    extern SfDrObj **gGobjArray_ __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfo_ __asm__("gameObjectsInfo");
    extern SfDrObj *gPlayerInfo_ __asm__("gPlayerInfo");
    extern SfDrObj *sf_gPlayer2Info;
    extern SfDrVec arenaDamageOrigin;
    extern int32_t D_8013845C;
    extern SfDrVec mLosOverride;
    extern uint8_t D_801223DC;
    extern int16_t losEndPointZ;
    extern uint32_t losSortedCount;
    extern SfDrHit *losHitsSorted[];
    extern void _LOSPoint2Point(SfDrQuery *q);
    extern int32_t EGSGeometry_GetFuzzyDistancePoint2Point_(SfDrVec *a, SfDrVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void DamageGOBJ(int16_t a, int16_t owner, int16_t id, int16_t amount, int16_t type);
    extern void CASRequestAction_(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void NPCPutFireOnNPCMove_(int32_t id) __asm__("NPCPutFireOnNPCMove");
    SfDrVec origin;
    SfDrVec pt;
    int32_t dist;
    int32_t hits = 0;
    uint8_t isPlayer = 0;
    SfDrNode *node;
    SfDrAnim *anim;
    SfDrObj *obj;
    int32_t id;
    int32_t kind;
    uint8_t alive;
    uint8_t stop;
    int32_t keep;
    uint8_t blocked;
    int32_t amount;

    if (position == 0) {
        SfDrFrame *f;
        if (owner == -1) {
            return 0;
        }
        f = gGobjArray_[owner]->anim->frame;
        origin.x = f->x;
        origin.y = f->y;
        origin.z = f->z;
        origin.y = -origin.y;
    } else {
        origin = *(SfDrVec *)position;
    }
    arenaDamageOrigin.x = origin.x;
    arenaDamageOrigin.y = origin.y;
    arenaDamageOrigin.z = origin.z;
    node = (*gPlayerInfo_->weapon->lists)->head;
    while (node != 0 || !isPlayer) {
        if (node == 0) {
            anim = gPlayerInfo_->anim;
        } else {
            anim = node->anim;
        }
        keep = 0;
        if (anim->flags & 0x2000) {
            id = anim->flags & 0x3ff;
            { register int32_t off __asm__("$2") = id * 4; stop = 0; __asm__ volatile ("" : : "r"(off)); } /* FORCED */
            obj = gGobjArray_[id];
            alive = (uint32_t)(obj->state - 1) < 2;
            isPlayer = id == gPlayerInfo_->id ? 1 : (gMultiPlayerFlag && id == sf_gPlayer2Info->id);
            if (obj->state == 2 && inner > 32) {
                uint32_t b = obj->brain->flags4;
                if (b & 0x400000) {
                    keep = 1;
                }
                if (b & 0x800000) {
                    stop = 1;
                }
            }
            if ((!flags && owner == id) || stop) {
                goto next;
            }
            if (obj->health->hp <= 0 || obj->target == 0 || (obj->health->hp == 0x7fff && !keep)) {
                goto next;
            }
            if (type == 19 && !alive) {
                goto next;
            }
            if (isPlayer && D_8013845C > 0) {
                pt = mLosOverride;
            } else {
                SfDrFrame *f = anim->frame;
                pt.x = f->x;
                pt.y = f->y;
                pt.z = f->z;
                pt.y = -pt.y;
            }
            EGSGeometry_GetFuzzyDistancePoint2Point_(&pt, &origin, &dist);
            if (dist <= 0) {
                dist = 1;
            }
            if (outer < dist) {
                goto next;
            }
            blocked = 0;
            if (isPlayer) {
                SfDrQuery query;
                uint8_t result[8];
                uint32_t i;
                query.from = &pt;
                query.to = &origin;
                query.a = 0;
                query.b = 0;
                query.result = result;
                query.c[0] = 0;
                query.c[1] = 0;
                query.c[2] = 0;
                query.c[3] = 0;
                query.c[4] = 0;
                _LOSPoint2Point(&query);
                for (i = 0; i < losSortedCount; i++) {
                    SfDrHit *hit = losHitsSorted[i];
                    int32_t hid;
                    if (hit->depth > (uint32_t)losEndPointZ) {
                        break;
                    }
                    if (hit->type == 0) {
                        blocked = 1;
                        break;
                    }
                    hid = hit != 0 && (uint32_t)(hit->type - 1) < 2 ? hit->object->flags & 0x3ff : -1;
                    if (hid != -1 && SfDrBlocks(gGobjArray_[hid])) {
                        blocked = 1;
                        break;
                    }
                }
            }
            if (blocked) {
                goto next;
            }
            if (type == 19 && hits != 0) {
                type = 89;
            }
            if (dist <= inner || damage == -2) {
                kind = ((SfDrInfo *)gameObjectsInfo_)[id].kind;
                if (damage == -2) {
                    if (((kind == 13 || kind == 32) && obj->requested == 0)
                        || (isPlayer && !(BIT_ARRAY_TEST(obj->bits, 2) || BIT_ARRAY_TEST(obj->bits, 3)))) {
                        if (!isPlayer) {
                            obj->requested = 1;
                        }
                        CASRequestAction_(id, 0x8b);
                    } else if (!isPlayer && kind != 14 && kind != 32 && obj->requested == 0) {
                        DamageGOBJ(-1, owner, id, damage, type);
                        hits++;
                    }
                } else {
                    amount = obj->state == 2 ? damage : 0x7fff;
                    if (keep) {
                        obj->health->hp = amount;
                    }
                    DamageGOBJ(-1, owner, id, amount, type);
                    hits++;
                }
            } else {
                amount = damage * (outer - dist) / (outer - inner);
                {
                    int32_t hp = 1;
                    if (hp < amount) {
                        hp = amount;
                    }
                    DamageGOBJ(-1, owner, id, hp, type);
                }
            }
            if (inner >= 256 && dist < 320 && type == 18 && alive) {
                if (obj->state != 2 || (obj->brain->flags0 & 2)) {
                    if (isPlayer) {
                        D_801223DC = 0;
                    }
                } else {
                    NPCPutFireOnNPCMove_(id);
                }
            }
        }
    next:
        if (node != 0) {
            node = node->next;
        }
    }
    return hits;
}

/* SF3 unit: damage_explosion | DamageExplosion */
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
/* SF3 unit: damage_gas_cloud_cb | iDamageGasCloudCB */
#include "sf3/recovered.h"

/* iDamageGasCloudCB: name from the SF2 prototype SYPHON.MAP (same 336-byte size and references as SF2 0x800882E4); gas cloud tick: radius damage shrinking with time, re-queued with a random 2-4 tick timer, then clears the npcGrenadeLandedCheck bit for the owner. Player-2 record reached through a gPlayerInfo+0x594 alias. */

/* Names from the SF2 prototype SYPHON.MAP (same references as SF2 iDamageGasCloudCB). */
typedef struct SfGasCloud {
    uint8_t opaque_00[0x10];
    int32_t owner_10;
    uint32_t time_14;
    int32_t damage_18;
    uint8_t opaque_1c[4];
    uint8_t landed_20;
} SfGasCloud;

extern uint8_t *gPlayerInfo[];
extern uint8_t *gPlayerInfo2[] __asm__("gPlayerInfo+0x594");
extern uint8_t gMultiPlayerFlag_far[];
extern uint8_t npcGrenadeLandedCheck;
extern void DamageRadius(int16_t owner, SfGasCloud *cloud, int32_t damage, int32_t inner, int32_t outer,
                         int32_t type, int32_t flags);
extern int rand(void);
extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);

void iDamageGasCloudCB(SfGasCloud *cloud)
{
    SfGasCloud *data = cloud;
    uint32_t ticks;
    int32_t radius;
    uint8_t flags;

    if (cloud->time_14) {
        radius = 384 - ((200 - cloud->time_14) * 3 >> 1);
        DamageRadius(cloud->owner_10, cloud, cloud->damage_18, radius, radius, 19, 1);
        ticks = rand() % 3 + 2;
        if (cloud->time_14 >= ticks) {
            cloud->time_14 -= ticks;
        } else {
            ticks = cloud->time_14;
            cloud->time_14 = 0;
        }
        SysExeTickQueueTimer(iDamageGasCloudCB, ticks, data);
    } else if (data->landed_20) {
        flags = npcGrenadeLandedCheck;
        if (data->owner_10 == *(int16_t *)(gPlayerInfo[0] + 2) ||
            (gMultiPlayerFlag_far[0] && data->owner_10 == *(int16_t *)(gPlayerInfo2[0] + 2)))
            npcGrenadeLandedCheck = flags & 0xFE;
        else
            npcGrenadeLandedCheck = flags & 0xFD;
    }
}
/* SF3 unit: damage_gas_cloud | DamageGasCloud */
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

