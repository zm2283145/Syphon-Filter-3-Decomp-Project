#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x9924 (924 bytes): iFinishGobjInit, the SF2 name (January SYPHON.MAP) of the
 * counterpart called from FinishSettingUpGameObjects: dispatches the second-stage init for a gobj by object type (+0x26) and kind.
 * SF3 adds a kind 0x84 sub-part case and a kind 0x60 block that, in level 0xB, links the object's partner
 * gobj chain, flags both partners and registers their collision boxes.
 * The US level-11 chain is 26 -> 28 -> 27. The retail calls depend on the second link being present.
 * See verify_init_objects.py for the placement and constructor checks.
 * Fresh C from the SF3 disassembly, following the SF2 control flow. */
typedef struct SfGobjInfo {
    uint8_t opaque00[0x30];
    int32_t link_30;
    uint8_t opaque34[0x16];
    int16_t mode_4a;
} SfGobjInfo;

extern SfGobjInfo *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern int16_t D_8012E2C4;
extern uint16_t D_80122042;
extern uint16_t D_80122044;
extern void InitFunction_08924(uint8_t *obj);
extern void UseObjectTeleportCameraSetup(uint8_t *obj);
extern void iFinishWeaponCrateInit(uint8_t *obj, int32_t kind);
extern void iFinishDoorInit(uint8_t *obj);
extern void iFinishVehicleSubPartInit(uint8_t *obj);
extern void iFinishAssociatedFireInit(uint8_t *obj);
extern void iFinishBeamInit(uint8_t *obj);
extern void iFinishVehicleInit(uint8_t *obj);
extern void InitFunction_08140(uint8_t *obj);
extern void iFinishElevatorSwitchInit(uint8_t *obj);
extern void iObjMultiStateInit(uint8_t *obj);
extern void iFinishBeaconLightInit(uint8_t *obj);
extern void iFinishHelicopterInit(uint8_t *obj);
extern void iFinishElevatorDoorsInit(uint8_t *obj);
extern void func_8002DA48(uint32_t *frame, uint32_t parent);
extern int32_t func_80099D14(uint32_t gobj, uint8_t box, uint32_t data, uint8_t window);
struct SfCollisionBoxOwner12;
extern int32_t func_80099DC4(struct SfCollisionBoxOwner12 *obj, uint32_t a, uint32_t b, uint8_t c, uint8_t d);

void iFinishGobjInit(uint8_t *obj, int32_t kind)
{
    uint8_t *src;
    uint8_t *dst;
    int32_t link;

    if (kind == 0x49) {
        InitFunction_08924(obj);
        UseObjectTeleportCameraSetup(obj);
    } else if (obj[0x26] == 0xA) {
        iFinishWeaponCrateInit(obj, kind);
    } else if (obj[0x26] == 8 && kind != 0xF) {
        iFinishDoorInit(obj);
    } else if (obj[0x26] == 0xE || kind == 0x20 || kind == 0x21) {
        iFinishVehicleSubPartInit(obj);
    } else if (obj[0x26] == 5) {
        iFinishAssociatedFireInit(obj);
    } else if (kind == 9) {
        iFinishBeamInit(obj);
    } else if (kind == 0x60 && gameObjectsInfo[*(int16_t *)(obj + 2)].mode_4a == 1 && D_8012E2C4 == 0xB) {
        link = gameObjectsInfo[*(int16_t *)(obj + 2)].link_30;
        src = gGobjArray[link];
        src[0x27] |= 1;
        func_8002DA48((uint32_t *)(*(uint8_t **)(src + 8) + 0xC), *(uint32_t *)(*(uint8_t **)(obj + 8) + 0xC));
        link = gameObjectsInfo[link].link_30;
        if (link != -1) {
            D_80122044 = link;
            dst = gGobjArray[link];
            func_8002DA48((uint32_t *)(*(uint8_t **)(dst + 8) + 0xC), *(uint32_t *)(*(uint8_t **)(src + 8) + 0xC));
            dst[0x27] |= 1;
        }
        gameObjectsInfo[*(int16_t *)(obj + 2)].link_30 = 0;
        D_80122042 = *(int16_t *)(src + 2);
        func_80099D14((uint32_t)(uintptr_t)dst, 1, 0, 0);
        func_80099DC4((struct SfCollisionBoxOwner12 *)dst, 1, 0, 1, 0);
        func_80099D14((uint32_t)(uintptr_t)src, 1, 0, 0);
        func_80099DC4((struct SfCollisionBoxOwner12 *)src, 1, 0, 1, 0);
    } else if (obj[0x26] == 7) {
        iFinishVehicleInit(obj);
    } else if (kind == 0x84) {
        iFinishVehicleSubPartInit(obj);
    } else if (kind == 0x40) {
        InitFunction_08140(obj);
    } else if (kind == 0x55) {
        iFinishElevatorSwitchInit(obj);
        UseObjectTeleportCameraSetup(obj);
    } else if (obj[0x26] == 0xD || obj[0x26] == 0x12) {
        if (kind != 0x56 && kind != 0x5A) {
            UseObjectTeleportCameraSetup(obj);
        } else {
            *(int32_t *)(obj + 4) = -1;
        }
    } else if (kind == 0x29) {
        iObjMultiStateInit(obj);
    }
    if (kind == 0x63 || kind == 0x39) {
        iFinishBeaconLightInit(obj);
    } else if (kind == 0x2D || kind == 0x6A) {
        iFinishHelicopterInit(obj);
    } else if (obj[0x26] == 0xC) {
        iFinishElevatorDoorsInit(obj);
    }
}
