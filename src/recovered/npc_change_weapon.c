/* NPCChangeWeapon: ported from SF2 src/recovered/sf2_sweep_round5.c (sf_func_8007C7E0, SF2 0x8007C7E0, 504 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin; the paired weapon ids 0x16/0x17 are 0x1F/0x20 in SF3. Name from SF2 SYPHON.MAP order (after npcFreeGrenade, before NPCGetGrenadeLink) and the existing SF3 linker label. */
#include "sf2/recovered.h"

void NPCChangeWeapon(int32_t id, int32_t weapon) {
    typedef struct { uint8_t pad[0x24]; uint16_t weapon : 6; uint16_t rest : 10; uint8_t pad2[0x4C - 0x26]; } ObjInfo;
    extern ObjInfo *gObjInfo __asm__("gameObjectsInfo");
    extern int32_t npcReserveGrenade(uint8_t *);
    extern void npcFreeGrenade(uint8_t *);
    extern void CASRequestAction(int32_t, int32_t);
    extern void WeaponDrop(uint8_t *, int32_t);
    extern void WeaponReplace(uint8_t *);
    uint8_t *gobj;
    uint8_t *ai;
    int32_t reserved;
    ObjInfo *info;
    int32_t cur;

    gobj = (uint8_t *)gGobjArray[id];
    ai = *(uint8_t **)(gobj + 0x1C);
    reserved = 0;
    if (*(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) > 0) {
        cur = gObjInfo[*(int16_t *)(gobj + 2)].weapon;
        if (*(uint32_t *)ai & 0x80) {
            if (weapon == 0x1F || weapon == 0x20) {
                if (!npcReserveGrenade(gobj)) {
                    return;
                }
                reserved = 1;
            }
            if (weapon != cur) {
                CASRequestAction(id, 0x2D);
                if (!reserved && (cur == 0x1F || cur == 0x20)) {
                    npcFreeGrenade(gobj);
                }
                if (weapon == 0) {
                    WeaponDrop(gobj, 0);
                    gObjInfo[*(int16_t *)(gobj + 2)].weapon = 0;
                } else {
                    gObjInfo[*(int16_t *)(gobj + 2)].weapon = weapon;
                    WeaponReplace(gobj);
                }
                CASRequestAction(id, 0x26);
                *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x24) &= 0xFFE0FFFF;
            }
        } else {
            gObjInfo[*(int16_t *)(gobj + 2)].weapon = weapon;
            *(uint32_t *)(ai + 4) |= 0x100000;
        }
        if (!(cur == 0x1F || cur == 0x20)) {
            ai[0x18] = cur;
        }
    }
}