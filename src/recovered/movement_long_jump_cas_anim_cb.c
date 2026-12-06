#include "sf3/recovered.h"

/* MovementLongJumpCASAnimCB: SYPHON.MAP name (SF2 claude/sf2-match-main d406acf twin, opcode shape identical; SF3
 * shift: joystick record pointer +0xF4 (SF2 +0xDC); claude match-main round 9). long-jump animation callback for gobj
 * id: takes the jump direction (players: the stored +0x258 vector; others: iMovementGobjGetIntendedXZMoveDir),
 * computes a launch velocity with 0x80041190 (MAP name PhysicsCalculateInitialVelocityForTrajectory, unmatched) from
 * the zero vector to (0, 0, 512) or, for non-players, from the movement position (+0x108) to the grab-edge end point
 * (+0x158 -> +0x44 / +0x54) that lies ahead along the direction, at speed 1228 and angle 307; players scale the
 * direction by the horizontal speed and add the vertical one. Resets both movement records and adds the velocity to
 * +0x70..+0x78. Fresh C; the edge end points, their difference and the dot product form one stack record */
void MovementLongJumpCASAnimCB(int16_t id)
{
    typedef struct { int32_t x, y, z, pad; } SfLjVec;
    typedef struct { SfLjVec p0, p1, d; int32_t dot; } SfLjSeg;
    extern uint8_t **sfLjGobjs __asm__("gGobjArray");
    extern uint8_t *sfLjPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfLjPlayer2 __asm__("sf_gPlayer2Info");
    extern const SfLjVec D_8010D4BC;
    extern const SfLjVec D_8010D4CC;
    extern void sfIntendedDir(uint8_t *gobj, uint8_t *ctl, SfLjVec *dir) __asm__("iMovementGobjGetIntendedXZMoveDir");
    extern void sfTrajectory(SfLjVec *from, SfLjVec *to, int32_t speed, int32_t angle, SfLjVec *out) __asm__("sf_func_80041190");
    extern void sfReset(uint8_t *mi, int32_t init) __asm__("MovementBasicInfoReset");
    uint8_t *gobj = sfLjGobjs[id];
    uint8_t *ctl = *(uint8_t **)(gobj + 12);
    SfLjVec vel;
    SfLjVec dir;
    SfLjVec res;
    SfLjVec from;
    SfLjVec to;
    SfLjSeg seg;
    int32_t angle;
    uint8_t player;

    if (ctl != 0 && *(uint8_t **)(ctl + 344) != 0) {
        player = gobj == sfLjPlayer1 ? 1 : gobj == sfLjPlayer2;
        if (!player) {
            sfIntendedDir(gobj, ctl, &dir);
        } else {
            dir.x = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 244) + 600);
            dir.y = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 244) + 602);
            dir.z = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 244) + 604);
        }
        from = D_8010D4BC;
        to = D_8010D4CC;
        angle = 0;
        if (!player) {
            uint8_t *mi = *(uint8_t **)(gobj + 12);

            from.x = *(int16_t *)(mi + 264);
            from.y = *(int16_t *)(mi + 266);
            from.z = *(int16_t *)(mi + 268);
            {
                uint8_t *src = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344);
                seg.p0 = *(SfLjVec *)(src + 68);
                seg.p1 = *(SfLjVec *)(src + 84);
            }
            seg.d.x = seg.p1.x - seg.p0.x;
            seg.d.y = seg.p1.y - seg.p0.y;
            seg.d.z = seg.p1.z - seg.p0.z;
            seg.dot = dir.x * seg.d.x + dir.z * seg.d.z;
            if (seg.dot >= 0) {
                to = seg.p1;
                angle = 307;
            } else {
                to = seg.p0;
                angle = 307;
            }
        }
        sfTrajectory(&from, &to, 1228, angle, &vel);
        if (!player) {
            res = vel;
        } else {
            res.x = EGSMathFIXMul(dir.x, vel.z);
            res.y = EGSMathFIXMul(dir.y, vel.z);
            res.z = EGSMathFIXMul(dir.z, vel.z);
            res.y += vel.y;
        }
        sfReset(*(uint8_t **)(gobj + 12), 0);
        sfReset(*(uint8_t **)(gobj + 12) + 128, 0);
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 112) += res.x;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 116) += res.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 120) += res.z;
    }
}
