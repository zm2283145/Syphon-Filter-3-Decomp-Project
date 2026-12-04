#include "sf3/recovered.h"

/* iAnimateGobjAddToAimList: SYPHON.MAP name (SF2 prototype 0x8009B4C4, same 400-byte size, mAnimateAimListInfo). Returns the aim-list slot of a gobj (syncing the aim state: a pending state 1 is cleared when the request is 0, otherwise the slot state is reported back), or claims the first free of the 7 slots, resets it and stores the requested state; -1 when the gobj is null or the list is full. */

/* Name from the SF2 prototype SYPHON.MAP (same 400-byte size and mAnimateAimListInfo references as SF2 0x8009B4C4). */
typedef struct SfAimListInfo {
    uint8_t opaque_00;
    uint8_t active_01;
    uint8_t opaque_02[2];
    uint8_t *gobj_04;
    uint8_t state_08;
    uint8_t opaque_09[3];
    int32_t value_0c;
    uint8_t flag_10;
    uint8_t opaque_11[0x17];
    int32_t value_28;
    uint8_t opaque_2c[0x18];
    uint8_t flag_44;
    uint8_t opaque_45[3];
    int32_t value_48;
    uint8_t flag_4c;
    uint8_t opaque_4d[3];
    int32_t value_50;
    uint8_t opaque_54[0x10];
} SfAimListInfo;

extern SfAimListInfo mAnimateAimListInfo[];

int32_t iAnimateGobjAddToAimList(uint8_t *gobj, uint8_t *state)
{
    int32_t i;
    int32_t j;
    uint8_t value;

    if (gobj == 0)
        return -1;
    for (i = 0; i < 7; i++) {
        if (gobj == mAnimateAimListInfo[i].gobj_04 && mAnimateAimListInfo[i].active_01) {
            if (mAnimateAimListInfo[i].state_08 == 1) {
                if (*state == 0) {
                    mAnimateAimListInfo[i].state_08 = *state;
                    mAnimateAimListInfo[i].value_48 = 0;
                    mAnimateAimListInfo[i].value_50 = 0;
                }
            } else {
                *state = mAnimateAimListInfo[i].state_08;
            }
            return i;
        }
    }
    for (j = 0; j < 7; j++) {
        if (!mAnimateAimListInfo[j].active_01)
            break;
    }
    if (j >= 7)
        return -1;
    {
        mAnimateAimListInfo[j].active_01 = 1;
        mAnimateAimListInfo[j].gobj_04 = gobj;
        value = *state;
        mAnimateAimListInfo[j].value_0c = 0;
        mAnimateAimListInfo[j].flag_10 = 1;
        mAnimateAimListInfo[j].value_28 = 0;
        mAnimateAimListInfo[j].flag_44 = 0;
        mAnimateAimListInfo[j].value_48 = 0;
        mAnimateAimListInfo[j].flag_4c = 0;
        mAnimateAimListInfo[j].value_50 = 0;
        mAnimateAimListInfo[j].state_08 = value;
        return j;
    }
}
