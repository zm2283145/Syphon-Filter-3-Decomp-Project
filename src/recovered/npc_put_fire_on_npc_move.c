#include "sf2/recovered.h"

/* SF3 retail 0x8007BD0C, 1020 bytes. Ported from SF2 round 37 at
 * 0x80079780. Moves the two burning-NPC particle emitters with their bones,
 * fades them for dead characters, updates the burn timer and applies damage
 * when it expires. SF3 uses weapon kind +0xE4 and id 0x17, and tests signed
 * health against zero. The model, health and NPC views cover accessed fields.
 * Names follow the SF2 MAP and existing SF3 caller and particle bindings. */
void NPCPutFireOnNPCMove(int32_t id)
{
    typedef struct SfPfFrame {
        uint8_t pad00[20];
        int32_t x;
        int32_t y;
        int32_t z;
    } SfPfFrame;
    typedef struct SfPfAnim {
        uint8_t pad00[24];
        SfPfFrame **frames;
    } SfPfAnim;
    typedef struct SfPfHealth {
        uint8_t pad00[8];
        int16_t health;
        int16_t shooter;
    } SfPfHealth;
    typedef struct SfPfTimer {
        uint8_t pad00[42];
        int16_t timer;
    } SfPfTimer;
    typedef struct SfPfNpc {
        uint32_t flags;
        uint8_t pad04[4];
        SfPfTimer *timer;
        uint8_t pad0c[2];
        int16_t heat;
    } SfPfNpc;
    typedef struct SfPfWeapon {
        uint8_t pad00[228];
        int32_t kind;
    } SfPfWeapon;
    typedef struct SfPfGobj {
        uint8_t pad00[2];
        int16_t id;
        int32_t burn;
        SfPfAnim *anim;
        uint8_t pad0c[12];
        SfPfHealth *health;
        SfPfNpc *npc;
        SfPfWeapon *weapon;
    } SfPfGobj;
    typedef struct SfPfPos {
        int32_t x;
        int32_t y;
        int32_t z;
    } SfPfPos;
    extern SfPfGobj **sfPf_gGobjArray __asm__("gGobjArray");
    extern uint8_t sfPf_bone[] __asm__("bone");
    extern uint8_t sfPf_gPlayerOnFireFlag __asm__("D_801223DC");
    extern uint8_t sfPf_gMultiPlayerFlag __asm__("gMultiPlayerFlag");
    extern int16_t sfPf_gTaserGobjID __asm__("gTaserGobjID");
    extern SfPfGobj *sfPf_gPlayer __asm__("gPlayerInfo");
    extern SfPfGobj *sfPf_gPlayer2 __asm__("sf_gPlayer2Info");
    extern void sfPf_NPCPutFireOnNPCShow(int32_t id) __asm__("NPCPutFireOnNPCShow");
    extern int32_t sfPf_ParticleIsNPCOnFire(int16_t id) __asm__("ParticleIsNPCOnFire");
    extern void sfPf_SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern int32_t sfPf_ParticleNPCFireMove(int16_t id, SfPfPos *pos, int32_t size) __asm__("ParticleNPCFireMove");
    extern void sfPf_ParticleNPCFireFade(int16_t id) __asm__("ParticleNPCFireFade");
    extern void sfPf_ParticleFireSetTime(int16_t id, int32_t a, int32_t b, int32_t c) __asm__("ParticleFireSetTime");
    extern void sfPf_DamageGOBJ(int32_t a, int32_t b, int16_t id, int32_t amount, int32_t type) __asm__("DamageGOBJ");
    SfPfGobj *gobj = sfPf_gGobjArray[id];
    SfPfFrame *frame;
    SfPfPos pos;
    int32_t done;
    int32_t i;
    int32_t shooter;
    int16_t pid;

    if (gobj->npc != 0) {
        if (!(gobj->npc->flags & 0x80)) {
            return;
        }
        if (!(gobj->npc->flags & 2)) {
            sfPf_NPCPutFireOnNPCShow(id);
        }
        if (!sfPf_gPlayerOnFireFlag && sfPf_ParticleIsNPCOnFire(id) && gobj->npc->heat < 128) {
            sfPf_SysPostMessage(12, 4, 666, sfPf_gPlayer->id, 0, 0, 0, 0);
        }
        if (gobj->health->health >= 0 && (gobj->npc->flags & 0x80)) {
            gobj->npc->timer->timer = 100;
        }
        for (i = 0; i < 2; i++) {
            frame = gobj->anim->frames[sfPf_bone[i << (id & 1)]];
            pos.x = frame->x;
            pos.y = frame->y;
            pos.z = frame->z;
            pos.y = -pos.y;
            done = sfPf_ParticleNPCFireMove(id | (i << 12), &pos, 0);
            if (gobj->health->health < 0 ||
                ((id == sfPf_gPlayer->id || (sfPf_gMultiPlayerFlag && id == sfPf_gPlayer2->id)) && sfPf_gPlayerOnFireFlag == 2)) {
                sfPf_ParticleNPCFireFade(id | (i << 12));
            }
        }
        if (done) {
            gobj->npc->flags &= ~1;
        }
        if (gobj->burn != 0 && --gobj->burn == 0) {
            if (id == sfPf_gTaserGobjID) {
                sfPf_ParticleFireSetTime(id | 0x4000, 0, 0xFF, 0);
                sfPf_ParticleFireSetTime(id | 0x5000, 0, 0xFF, 0);
            } else {
                shooter = gobj->health->shooter;
                if (!((shooter == sfPf_gPlayer->id || (sfPf_gMultiPlayerFlag && shooter == sfPf_gPlayer2->id)) &&
                      sfPf_gGobjArray[shooter]->weapon->kind == 0x17)) {
                    shooter = -1;
                }
                sfPf_DamageGOBJ(shooter, shooter, id, 0x7FFF, 0x4D);
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            SfPfFrame *f2 = gobj->anim->frames[sfPf_bone[i << (id & 1)]];
            pos.x = f2->x;
            pos.y = f2->y;
            pos.z = f2->z;
            pos.y = -pos.y;
            pid = id | (i << 12);
            sfPf_ParticleNPCFireMove(pid, &pos, 0);
            if (sfPf_gPlayerOnFireFlag == 2) {
                sfPf_ParticleNPCFireFade(pid);
            }
        }
    }
}
