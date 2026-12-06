/* SF3 retail BIN/INIT.OVL +0xA754..+0xA918: WeaponInit (452 bytes); the assembler pads its .text to 464 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* WeaponInit (SF2 twin): weapon model masters (40 entries; SF2 34), vest master and the 30-entry weapon animation pool. Renamed labels: D_8011F724->D_80122474, D_8012F624->D_80132B70, D_80158BA4->D_8015EC18, D_80158BE0->D_8015EC54. */
/* WeaponInit: Weapon model init: for the 34 weapon model entries loads the model from the permanent hog, creates its master animation and attaches the 'X'-prefixed companion model, loads the vest model and its companion, creates the 30 weapon animation pool entries, and resets mWeaponUsed, gTaserGobjID and the weapon-ready flag. */
void WeaponInit(void)
{
    struct Master { uint8_t pad00[0x24]; uint32_t f24; };
    struct Anim { uint8_t pad00[9]; uint8_t f9; uint8_t pad0a[0xe]; int32_t f18; };
    struct WeaponModel { char *name; struct Master *master; uint8_t pad08[0x1c]; };
    extern struct WeaponModel D_80132B70[];
    extern uint8_t D_8015EC18[];
    extern uint8_t D_8015EC54[];
    extern struct Master *mVestMasterAnim;
    extern int32_t mWeaponUsed[];
    extern struct Anim *mWeaponAnimPool[];
    extern int16_t gTaserGobjID;
    extern uint8_t D_80122474;
    extern int32_t EGSHogGetBlockByName(SfAddress hog, char *name, uint32_t *out);
    extern struct Master *EGSAnimCreateMasterAnim(uint32_t model, int32_t flags);
    extern void EGSAnimSimpleCreate(uint32_t model, int32_t a, int32_t flags, struct Anim **out);
    char buf[16];
    uint32_t model;
    int32_t i;

    model = 0;
    for (i = 0; i < 40; i++) {
        if (D_80132B70[i].name != 0 && D_80132B70[i].name[0] != 0
            && EGSHogGetBlockByName(sf_level_permanent_hog_word, D_80132B70[i].name, &model) == 0) {
            D_80132B70[i].master = EGSAnimCreateMasterAnim(model, 0x4010000);
            strcpy(buf, D_80132B70[i].name);
            buf[0] = 'X';
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, buf, &model) == 0)
                D_80132B70[i].master->f24 = model;
        } else {
            D_80132B70[i].master = 0;
        }
    }
    LevelGetModel((uint32_t)D_8015EC18, &model);
    mVestMasterAnim = EGSAnimCreateMasterAnim(model, 0x4010000);
    LevelGetModel((uint32_t)D_8015EC54, &model);
    mVestMasterAnim->f24 = model;
    for (i = 0; i < 30; i++) {
        if (model != 0) {
            EGSAnimSimpleCreate(model, 0, 0x4010000, &mWeaponAnimPool[i]);
            mWeaponAnimPool[i]->f18 = 0;
            mWeaponAnimPool[i]->f9 = 0x11;
        }
        mWeaponUsed[i] = -1;
    }
    gTaserGobjID = -1;
    D_80122474 = 1;
}
