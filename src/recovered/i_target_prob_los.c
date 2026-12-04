#include "sf3/recovered.h"

/* iTargetProbLos: SF2 SYPHON.MAP name (iTargetProbCrouch, iTargetProbLos, iTargetProbMotion, iTargetProbAiming in both
 * games; SF3 844 vs SF2 816 bytes). The report's unit boundaries do not mark this callback (it is only stored in the
 * probability callback list), so 0x8004C3BC..0x8004C708 is one function. Line-of-sight term of the NPC targeting
 * probability: while the target is seen, the visible time (+220/+224, capped at 1024 ticks/4) is scaled by the
 * object's LOS factor (level base + per-class nibble, 3 for non-player targets; +6 against a moving player on hard),
 * capped by the NPC's maximum (+28 -> +26); players only get 200 with gSuperAmmo. When not seen it drops to the
 * fallback (+28 -> +40) and remembers when sight was lost. The seen/elapsed, held/ticks and level/probability values share one variable each, as in retail register allocation. */
#define TARGET_GOBJ(i) ({ int16_t _i = (i); gGobjArray[_i]; })
void iTargetProbLos(uint8_t *gobj)
{
    extern uint8_t *gPlayerInfo_gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Info_gobj __asm__("gPlayer2Info");
    extern int32_t gExeTick;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gDifficultyHard;
    extern uint8_t gSuperAmmo;
    extern uint8_t *gLevData;
    uint8_t *t = *(uint8_t **)(gobj + 20);
    int32_t visible = 0;

    if (gobj == gPlayerInfo_gobj || gobj == gPlayer2Info_gobj) {
        uint8_t *o = TARGET_GOBJ(*(int16_t *)t);
        if ((*(uint32_t *)t & 0x20000) && *(int16_t *)(o + 2) == *(int16_t *)(t + 64))
            visible = 1;
    } else if ((*(uint32_t *)t & 0x20000) && *(int16_t *)t == *(int16_t *)(t + 64)) {
        uint32_t *st = *(uint32_t **)(gobj + 28);
        if ((st[0] & 0x40) && (!(st[1] & 1) || (st[0] & 0x800)))
            visible = 1;
    }
    if (visible) {
        if (gobj != gPlayerInfo_gobj && gobj != gPlayer2Info_gobj) {
            uint32_t b;
            int32_t k;

            visible = *(int32_t *)(t + 224);
            if (visible < 0) {
                b = visible & 0x7FFFFFFF;
                visible = gExeTick - ((int32_t *)t)[55];
                if (visible < 40)
                    ((int32_t *)t)[55] = gExeTick - ((b << 2) * (40 - visible)) / 40;
                else
                    ((int32_t *)t)[55] = gExeTick;
            }
            b = (uint32_t)(gExeTick - ((int32_t *)t)[55]) >> 2;
            if (b > 1024)
                b = 1024;
            *(int32_t *)(t + 224) = b;
            if (*(int16_t *)t == *(int16_t *)(gPlayerInfo_gobj + 2) || (gMultiPlayerFlag && *(int16_t *)t == *(int16_t *)(gPlayer2Info_gobj + 2))) {
                k = *(int16_t *)(gLevData + 76)
                    + ((int32_t)(*(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) << 20) >> 28);
                if (k < 0)
                    k = 0;
            } else {
                k = 3;
            }
            if (gDifficultyHard
                && (*(int16_t *)t == *(int16_t *)(gPlayerInfo_gobj + 2) || (gMultiPlayerFlag && *(int16_t *)t == *(int16_t *)(gPlayer2Info_gobj + 2)))
                && !(*(uint32_t *)(*(uint8_t **)(gobj + 28) + 4) & 1))
                k += 6;
            *(int16_t *)(t + 46) = k * b;
            if (*(int16_t *)(t + 46) > *(int16_t *)(*(uint8_t **)(t + 28) + 26))
                *(int16_t *)(t + 46) = *(int16_t *)(*(uint8_t **)(t + 28) + 26);
        } else if (gSuperAmmo) {
            *(int16_t *)(t + 46) = 200;
        }
    } else {
        int32_t seen = ((int32_t *)t)[56];
        *(int16_t *)(t + 46) = *(uint16_t *)(*(uint8_t **)(t + 28) + 40);
        if (seen >= 0) {
            ((uint32_t *)t)[56] = seen | 0x80000000;
            ((int32_t *)t)[55] = gExeTick;
        }
    }
}
