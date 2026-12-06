/* SF3 MAIN 0x8003C590: ported from SF2 src/recovered/sf2_sweep_round5.c (sf_func_8003B5FC) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 drops SF2's level-8 deep-footprint test (texture classes 3/0x13); the footprint flag stays 0.
 * Renamed SF2-address labels: D_8011F6B0->D_80122400, D_8011F828->D_80122578. */
#include "sf2/recovered.h"

void PlayerLandCASAnimCB(int16_t id) {
    typedef struct { int32_t w[4]; } FootPos;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t gSysInfo;
    extern uint8_t *gLevData2;
    extern int16_t D_80122400;
    extern uint8_t D_80122578;
    extern void *CollisionGobjGetFaceBelow(uint8_t *);
    extern int32_t CollisionAnimFaceGetTextureClass(void *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void EGSDisplayRegisterFootprint(uint8_t *, uint8_t *, FootPos *);
    uint8_t *gobj;
    FootPos pos;
    uint8_t deep;
    void *face;
    int32_t cls;
    int32_t pad;

    gobj = (uint8_t *)gGobjArray[id];
    pos = *(FootPos *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x88);
    deep = 0;
    if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
        face = CollisionGobjGetFaceBelow(gobj);
        if (face != 0) {
            cls = CollisionAnimFaceGetTextureClass(face);
            SysPlaySong(0, ((uint8_t *)&gSysInfo)[cls + 0x68] + 2, gobj, 0);
            if (D_80122400 != -1 && (cls == 0x12 || D_80122578 == 1)) {
                SysPostMessage(0x18, 4, 1, D_80122400, 0, 0, 0, 0);
            }
        } else if (D_80122400 != -1 && D_80122578 == 1) {
            SysPostMessage(0x18, 4, 1, D_80122400, 0, 0, 0, 0);
        }
        pad = (gobj != gPlayerInfo) * 4;
        if (*(*(uint8_t **)(gobj + 0x10) + 0xC) == 6) {
            EGSDeviceControllerVibrate(0, pad, 1, 3);
        }
        EGSDeviceControllerVibrate(1, pad, 200, 3);
    } else {
        SysPlaySong(0, ((uint8_t *)&gSysInfo)[gLevData2[0x13] + 0x68] + 2, gobj, 0);
    }
    if (deep || D_80122578 == 2) {
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x1C), SpriteFootFxTextureGet(0), &pos);
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 4), SpriteFootFxTextureGet(1), &pos);
    }
}
