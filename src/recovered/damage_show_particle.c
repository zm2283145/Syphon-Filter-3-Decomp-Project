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
    extern void sf_func_80071C64(int32_t id, int32_t target, int32_t *pos, SfIdsVec *normal);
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
            sf_func_80071C64(id, -1, pos, &back);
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
            sf_func_80071C64(id, gobj->id, &hit.x, normal);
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
            sf_func_80071C64(id, gobj->id, pos, normal);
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
        sf_func_80071C64(id, gobj->id, &bonePos.x, normal);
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
            sf_func_80071C64(id, gobj->id, pos, normal);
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
