/* TargetAcquireCAS: ported from SF2 src/recovered/sf2_sweep_round5.c (sf_func_8004CF8C, SF2 0x8004CF8C, 640 bytes; SF2 main f7dc62a)
 * onto its normalized-shape SF3 twin; SF3 shifts the character-info fields +0x18 (0xCC/0xD8/0xE0/0x204) and +0x38 (0x548-0x54C) and renumbers the weapon ids (0x13-0x17, 0x1C). Name from SF2 SYPHON.MAP order (iTargetModeRelCB, TargetAcquireCAS, TargetAcquireNoneCAS), matching the SF3 neighbours at 0x8004E440 and 0x8004E724. */
#include "sf2/recovered.h"

void TargetAcquireCAS(int16_t id, int32_t msg) {
    typedef struct { uint8_t pad[0x24]; uint16_t weapon : 6; uint16_t rest : 10; uint8_t pad2[0x4C - 0x26]; } ObjInfo;
    typedef struct { uint8_t flag; uint8_t pad[0x23]; } AmmoEntry;
    extern ObjInfo *gObjInfoA[] __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArrayA[] __asm__("gGobjArray");
    extern AmmoEntry gWeaponPickupAmmo[];
    extern uint8_t *gPlayerInfoA[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2InfoA[] __asm__("sf_gPlayer2Info");
    extern int32_t D_80138590;
    extern void TargetAcquire(uint8_t *, int32_t);
    extern int32_t TextIsStringShowing(int32_t);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern void TextRemoveString(int32_t);
    extern int32_t InterfaceMessage(int32_t, int32_t, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    uint8_t *gobj;
    uint8_t *info;
    int16_t *tgt;
    int32_t str;
    uint8_t bad;
    int32_t w;
    uint8_t *flags;
    uint8_t *cur;

    gobj = gGobjArrayA[0][id];
    info = *(uint8_t **)(gobj + 0x20);
    flags = info + 0x580;
    if (msg == 3) {
        if (flags[1] != 0) {
            flags[0] = 1;
            TargetAcquire(gobj, 1);
            flags[1] = 0;
            return;
        }
        TargetAcquire(gobj, 0);
        cur = *(uint8_t **)(gobj + 0x20);
        if (cur[0x580] == 0) {
            return;
        }
        tgt = *(int16_t **)(gobj + 0x14);
        str = *(int32_t *)(cur + 0x584);
        bad = 0;
        if (*tgt < 0 || (gMultiPlayerFlag != 0 && !(*(int32_t *)tgt & 0x800000))) {
            bad = 1;
        }
        if (TextIsStringShowing(str) != 0) {
            if (bad) {
                TextChangeStringDuration(str, 0x28);
            } else {
                TextRemoveString(str);
            }
            return;
        }
        if (bad && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xF8) + 0x134) != 0x11) {
            if (gobj == gPlayerInfoA[0] || gobj == gPlayer2InfoA[0]) {
                w = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xE4);
            } else {
                w = gObjInfoA[0][*(int16_t *)(gobj + 2)].weapon;
            }
            if (gWeaponPickupAmmo[w].flag != 0) {
                *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x584) = InterfaceMessage(*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xF0), D_80138590, 0);
            }
        }
    } else if (msg == 4) {
        flags[2] = 0;
        if (flags[0] != 0) {
            flags[1] = 1;
            return;
        }
        if ((gobj == gPlayerInfoA[0] || gobj == gPlayer2InfoA[0]) && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x21C) != 0) {
            CASRequestAction(id, 0xE);
        }
        **(int16_t **)(gobj + 0x14) = -1;
        flags[0] = 1;
    }
}
