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
