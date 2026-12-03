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