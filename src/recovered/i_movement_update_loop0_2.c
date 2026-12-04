#include <stdint.h>

/* iMovementUpdateLoop0_2: SF2 SYPHON.MAP name by position and size (SF2 0x80066158, 596 bytes in both). Walks the movement
 * list and, for every gobj with an edge-grab record (movement +344), sets record flag bit 0 (+64) when the gobj lies in
 * front of player 1's camera (dot product of camera-to-gobj and the camera z axis, y mirrored) - in multiplayer also
 * player 2's. The camera frames are reached through gPlayerInfo +248 (player 2: +1428 +248) via a word-array alias, so
 * each access keeps its own lui. The dot product lives in an addressable stack word (retail stores it; the original
 * presumably took its address - 'dp' reproduces that). */
typedef struct { int32_t vx, vy, vz, pad; } SfMlVec;

void iMovementUpdateLoop0_2(void)
{
    extern char *mMovementList;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t ***gPlayerWords[2] __asm__("gPlayerInfo");
    char *gobj = mMovementList;
    SfMlVec d;
    SfMlVec dir;
    SfMlVec cam;
    SfMlVec pos;
    int32_t dot;
    int32_t *dp = &dot;

    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *edge = *(char **)(movement + 0x158);
        char *next = *(char **)(movement + 0x18c);

        if (edge) {
            uint8_t *f;

            *(uint32_t *)(edge + 64) &= ~1;
            f = **gPlayerWords[62];
            cam.vx = *(int32_t *)(f + 20);
            cam.vy = *(int32_t *)(f + 24);
            cam.vz = *(int32_t *)(f + 28);
            cam.vy = -cam.vy;
            pos = *(SfMlVec *)movement;
            d.vx = pos.vx - cam.vx;
            d.vy = pos.vy - cam.vy;
            d.vz = pos.vz - cam.vz;
            dir.vx = *(int16_t *)(f + 4);
            dir.vy = *(int16_t *)(f + 10);
            dir.vz = *(int16_t *)(f + 16);
            dir.vy = -dir.vy;
            if ((dot = d.vx * dir.vx + d.vy * dir.vy + d.vz * dir.vz) > 0)
                *(uint32_t *)(edge + 64) |= 1;
            if (gMultiPlayerFlag) {
                f = **gPlayerWords[419];
                cam.vx = *(int32_t *)(f + 20);
                cam.vy = *(int32_t *)(f + 24);
                cam.vz = *(int32_t *)(f + 28);
                cam.vy = -cam.vy;
                pos = *(SfMlVec *)movement;
                d.vx = pos.vx - cam.vx;
                d.vy = pos.vy - cam.vy;
                d.vz = pos.vz - cam.vz;
                dir.vx = *(int16_t *)(f + 4);
                dir.vy = *(int16_t *)(f + 10);
                dir.vz = *(int16_t *)(f + 16);
                dir.vy = -dir.vy;
                if ((dot = d.vx * dir.vx + d.vy * dir.vy + d.vz * dir.vz) > 0)
                    *(uint32_t *)(edge + 64) |= 1;
            }
        }
        gobj = next;
    }
}
