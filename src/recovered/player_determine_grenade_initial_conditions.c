/* SF3 MAIN 0x80040884 (888 bytes). PlayerDetermineGrenadeInitialConditions: SF2 prototype SYPHON.MAP name (just
 * before WeaponDetermineGrenadeInitialVelocity, its callee). Takes the throw origin from the gobj frame chain
 * (+8 -> +0x18 -> +0x20, vector at +0x14, y negated). For a player gobj (gPlayerInfo[0] / [1] records) it moves the
 * origin half way to the hand bone, picks the target from the lock-on (+0x1C of the joystick block), the sniper
 * target or the aimed gobj with a hit-chance spread (or a held-time spread clamped to 20..80), and derives the speed
 * from the hold time ((held << 12) / 60 clamped to 0..0x800, + 0x28F). For an NPC it aims at the grenade
 * destination and uses 0x547 or 0xA8F by height. Fresh C from the SF3 disassembly. Keys: gPlayerInfo is the
 * 0x594-byte player record array used throughout this tree (struct member loads keep retail's alias ordering),
 * the origin copy goes through one temporary, the NPC arm re-tests the player records, and the clamp bounds are
 * held in locals as in a bounds-temporary clamp macro (no extra instructions). Field names are guesses. */
#include <stdint.h>

typedef struct { int32_t x, y, z, pad; } SfGrnVec;

extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
extern uint8_t **gGobjArray;
extern int32_t gExeTick;
extern SfGrnVec *SniperGetTarget(uint8_t *player, void *index);
extern uint8_t *npcFindGrenade(uint8_t *actor);
extern void npcGetGrenadeDestination(uint8_t *grenade, SfGrnVec *dest);
extern void WeaponDetermineGrenadeInitialVelocity(uint8_t *gobj, uint8_t *target, int32_t speed, int32_t spread,
                                                  SfGrnVec *targetPos, SfGrnVec *from, SfGrnVec *out);

void PlayerDetermineGrenadeInitialConditions(uint8_t *gobj, SfGrnVec *from, SfGrnVec *out)
{
    uint8_t *frame;
    SfGrnVec *src;
    int32_t v;
    uint8_t *target;
    int32_t speed;
    int32_t spread;
    SfGrnVec *targetPos;
    SfGrnVec dest;
    SfGrnVec hand;
    SfGrnVec half;
    int32_t index;
    uint8_t *info;
    uint8_t *joy;
    int32_t held;
    int32_t lim;

    src = (SfGrnVec *)(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x20) + 0x14);
    v = src->x;
    from->x = v;
    v = src->y;
    from->y = v;
    v = src->z;
    from->z = v;
    target = 0;
    speed = 0x547;
    spread = 0;
    from->y = -from->y;
    targetPos = 0;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        info = *(uint8_t **)(gobj + 0x20);
        joy = info + 4;
        if (*(int32_t *)(info + 0x34) & 2)
            held = *(int32_t *)(info + 0xc);
        else
            held = gExeTick - *(int32_t *)(info + 8);
        frame = **(uint8_t ***)(*(uint8_t **)(gobj + 8) + 0x18);
        hand.x = *(int32_t *)(frame + 0x14);
        hand.y = *(int32_t *)(frame + 0x18);
        hand.z = *(int32_t *)(frame + 0x1c);
        hand.y = -hand.y;
        half.x = hand.x - from->x;
        half.y = hand.y - from->y;
        half.z = hand.z - from->z;
        half.x /= 2;
        half.y /= 2;
        half.z /= 2;
        from->x += half.x;
        from->y += half.y;
        from->z += half.z;
        if (*(int32_t *)(joy + 0x30) & 4) {
            targetPos = (SfGrnVec *)(joy + 0x1c);
        } else if (*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x21c)) {
            targetPos = SniperGetTarget(gobj, &index);
        } else {
            uint8_t *obj = *(uint8_t **)(gobj + 0x14);
            int32_t flags = *(int32_t *)(joy + 0x30);
            int32_t idx = *(int16_t *)obj;

            if (idx >= 0 || (flags & 8)) {
                int32_t hit;
                int32_t h;

                if (flags & 8) {
                    hit = *(int16_t *)(joy + 0x2c);
                    idx = *(int16_t *)(joy + 0x2e);
                } else {
                    hit = *(int16_t *)(obj + 0x3e);
                }
                h = 100;
                if (hit < 100)
                    h = hit;
                target = gGobjArray[idx];
                spread = ((100 - h) / 10) << 5;
            } else {
                int32_t m = 20;
                int32_t t;
                int32_t lo;

                if (m < held)
                    m = held;
                t = m;
                lo = 80;
                if (lo < t)
                    t = lo;
                spread = t << 5;
            }
        }
        lim = (held << 12) / 60;
        {
            int32_t z = 0;

            lim &= -(z < lim);
        }
        speed = 0x800;
        if (lim < 0x800)
            speed = lim;
        speed += 0x28f;
    } else if (gobj != gPlayerInfo[0].gobj && gobj != gPlayerInfo[1].gobj) {
        npcGetGrenadeDestination(npcFindGrenade(gobj), &dest);
        targetPos = &dest;
        speed = 0xa8f;
        if (dest.y - from->y < 480)
            speed = 0x547;
    }
    WeaponDetermineGrenadeInitialVelocity(gobj, target, speed, spread, targetPos, from, out);
}
