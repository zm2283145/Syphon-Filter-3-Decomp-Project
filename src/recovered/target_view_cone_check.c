#include <stdint.h>

/* TargetViewConeCheck: SF2 prototype SYPHON.MAP name (same 696-byte routine between
 * iTargetGobjGetRandomNearbyPoint and iJoystickRelTimerCB in both games). Tests whether a target
 * point lies within range and inside the horizontal view cone (fov) of object id looking along dir:
 * returns 1 inside the cone, 2 when a player is close (type-1 weapon, or within 640) and within
 * 90 degrees, 0 otherwise. For a player holding a type-2 weapon (scope) outside the free-look state,
 * the vertical angle must also be inside the cone. Field names are guesses. */
typedef struct { int32_t vx, vy, vz, pad; } VEC4;

typedef struct {
    uint32_t pad : 27;
    uint32_t type : 3;
    uint32_t rest : 2;
    uint8_t data[32];
} WeaponPickupAmmo;

typedef struct {
    int32_t dirYaw;
    int32_t targetYaw;
    int32_t yawDiff;
    int32_t dirPitch;
    int32_t targetPitch;
    int32_t pitchDiff;
} ConeAngles;

extern uint8_t **gGobjArray;
extern WeaponPickupAmmo gWeaponPickupAmmo[];
extern uint8_t *gPlayerInfo[];
extern uint8_t *gPlayer2Info[];
extern void EGSGeometry_GetFuzzyDistancePoint2Point(int32_t *a, int32_t *b, int32_t *dist);
extern int ratan2(int y, int x);
extern void EGSGeometryINT_VectorGetAngleFromXZPlane(VEC4 *v, int32_t *angle);

int TargetViewConeCheck(int id, int32_t *eye, VEC4 *dir, int range, int fov, int32_t *target)
{
    int32_t dist[2];
    VEC4 d;
    ConeAngles a;
    int result = 0;
    uint8_t visible = 1;
    uint8_t *gobj;
    uint8_t *mi;
    int adiff;

    EGSGeometry_GetFuzzyDistancePoint2Point(eye, target, dist);
    if (dist[0] < range) {
        gobj = gGobjArray[id];
        *(int32_t *)((uint8_t *)&a + 0) = ratan2(dir->vx, dir->vz);
        d.vx = ((VEC4 *)target)->vx - ((VEC4 *)eye)->vx;
        d.vy = ((VEC4 *)target)->vy - ((VEC4 *)eye)->vy;
        d.vz = ((VEC4 *)target)->vz - ((VEC4 *)eye)->vz;
        a.targetYaw = ratan2(d.vx, d.vz);
        a.yawDiff = (a.targetYaw - a.dirYaw) & 0xFFF;
        if (a.yawDiff > 2048)
            a.yawDiff -= 4096;
        if ((gobj != gPlayerInfo[0] && gobj != gPlayer2Info[0])
            || (mi = *(uint8_t **)(gobj + 32), gWeaponPickupAmmo[*(int32_t *)(mi + 228)].type == 2 && mi[1408] == 0)) {
            {
                EGSGeometryINT_VectorGetAngleFromXZPlane(dir, &a.dirPitch);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&d, &a.targetPitch);
                {
                    int32_t dp = a.dirPitch;
                    int32_t tp = a.targetPitch;
                    a.pitchDiff = (tp - dp) & 0xFFF;
                }
                if (a.pitchDiff > 2048)
                    a.pitchDiff -= 4096;
                if ((a.pitchDiff < 0 ? -a.pitchDiff : a.pitchDiff) > (fov >> 1))
                    visible = 0;
            }
        }
        adiff = __builtin_abs(a.yawDiff);
        if (adiff <= (fov >> 1)) {
            result = 1;
        } else if (gobj == gPlayerInfo[0] || gobj == gPlayer2Info[0]) {
            if (gWeaponPickupAmmo[*(int32_t *)(*(uint8_t **)(gobj + 32) + 228)].type == 1 || dist[0] <= 640) {
                if (adiff <= 1024)
                    result = 2;
            }
        }
    }
    if (!visible)
        result = 0;
    return result;
}
