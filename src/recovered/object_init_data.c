#include "sf3/recovered.h"

/* ObjectInitData: SF2 SYPHON.MAP name (same position). Ported from SF2 main-a without the SF2-only per-level fan/vehicle sound modes; SF3's string tables hold 20 entries. Level-start reset of the object module tables: targetable list, flashlight
 * special-light data, the ten looping object sound blocks and the string/sound/hanging-string object tables. */
void ObjectInitData(void)
{
    typedef struct { int count; int id[3]; } TargetableList;
    typedef struct { int count; int16_t a[8]; int16_t b[8]; int16_t c[8]; uint8_t on[8]; int mode[8]; } SoundTable;
    typedef struct { int count; int16_t a[20]; int16_t b[20]; int c[20]; } StringTable;
    typedef struct { int count; int a[4]; int b[20]; } HStringInfo; /* SF3 clears 20 entries from +4 and +20 (as retail) */
    extern uint8_t gNotKilledByMovingObject;
    extern TargetableList mObjectTargetableList;
    extern uint32_t mFlashlightData[];
    extern uint32_t mFallingCatwalkSndData[];
    extern uint32_t mFallingDebrisSndData[];
    extern uint32_t mFanSndData[];
    extern uint32_t mGenSndData[];
    extern uint32_t mSmallFireSndData[];
    extern uint32_t mMedFireSndData[];
    extern uint32_t mSirenSndData[];
    extern uint32_t mTgtSpecialSndData[];
    extern uint32_t mVehicleSndData[];
    extern uint32_t mWaterSndData[];
    extern SoundTable gObjectSoundTable;
    extern StringTable gObjectStringTable;
    extern HStringInfo mHStringObjectInfo;
    extern void iObjectFlashlightShow(void);
    extern void iObjectFlashlightHide(void);
    int i;

    gNotKilledByMovingObject = 1;
    mObjectTargetableList.count = 0;
    for (i = 0; i < 3; i++) {
        mObjectTargetableList.id[i] = -1;
    }
    ObjectSpecialLightDataInit(mFlashlightData, (uint32_t)iObjectFlashlightShow, (uint32_t)iObjectFlashlightHide, 0);
    ObjectSoundBlockInit(mFallingCatwalkSndData);
    ObjectSoundBlockInit(mFallingDebrisSndData);
    ObjectSoundBlockInit(mFanSndData);
    ObjectSoundBlockInit(mGenSndData);
    ObjectSoundBlockInit(mSmallFireSndData);
    ObjectSoundBlockInit(mMedFireSndData);
    ObjectSoundBlockInit(mTgtSpecialSndData);
    ObjectSoundBlockInit(mSirenSndData);
    ObjectSoundBlockInit(mVehicleSndData);
    ObjectSoundBlockInit(mWaterSndData);
    gObjectSoundTable.count = 0;
    for (i = 0; i < 8; i++) {
        gObjectSoundTable.a[i] = -1;
        gObjectSoundTable.b[i] = -1;
        gObjectSoundTable.c[i] = 0;
        gObjectSoundTable.on[i] = 0;
        gObjectSoundTable.mode[i] = 4;
    }
    gObjectStringTable.count = 0;
    for (i = 0; i < 20; i++) {
        gObjectStringTable.a[i] = 0;
        gObjectStringTable.b[i] = 0;
        gObjectStringTable.c[i] = 0;
    }
    mHStringObjectInfo.count = 0;
    for (i = 0; i < 20; i++) {
        mHStringObjectInfo.a[i] = -1;
        mHStringObjectInfo.b[i] = -1;
    }
}


