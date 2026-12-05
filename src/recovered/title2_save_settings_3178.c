/* SF3 retail BIN/TITLE2.OVL +0x3178: iSaveSettings, a 928-byte .text.
 * Name from the SF2 overlay manifest; no SF1/SF2 source, written from the
 * retail disassembly. */
#include "sf2/recovered.h"

typedef struct {
    uint8_t flags[6];
    uint32_t mp_option0 : 1;
    uint32_t mp_option1 : 1;
    uint32_t split_vertical : 1;
    uint32_t stereo : 1;
    uint8_t volume[3];
    uint8_t names[10][5];
} Title2SaveSettings;

typedef struct {
    uint8_t unknown0[4];
    uint8_t mp_option;
    uint8_t volume[3];
    uint8_t names[10][5];
} Title2MpSettings;

extern uint8_t *mData;
extern uint8_t D_8015E5F8;
extern uint8_t D_8015E5B8;
extern int32_t D_8015E910;
extern int32_t D_80150ED4[];
extern uint32_t gGameOptionFlags;
extern uint32_t D_8012D6F8;
extern Title2MpSettings D_8012D734;
typedef struct { uint8_t index; uint8_t volume[3]; } Title2MpOption;
extern Title2MpOption mpOptionIndex_8012D738;
extern uint8_t gSplitVertical;
extern uint8_t gMultiPlayerFlag;
extern int gCheatInfo;
extern void *mCardSuccessCallback;
extern void *mCardFailedCallback;
extern void *memcpy(void *destination, const void *source, uint32_t size);
extern void iQuery(int32_t query, int32_t type, int32_t unused,
                   void (*callback)(int32_t choice));
extern void iOperationPush(int32_t operation);
extern void Title2ShowQuery_2D04(void);
extern void Title2PushModeQuery_2D34(void);

void iSaveSettings(int32_t start)
{
    Title2SaveSettings *save;
    int32_t *name;
    uint8_t *data;
    int *cheat;
    int32_t exists;
    int32_t *size;
    Title2MpSettings *mp;
    int32_t i;
    uint32_t j;

    if (start) {
        if (D_8015E5F8 >= 15 && D_8015E5B8 == 0) {
            iQuery(D_8015E910, 1, 0, 0);
            return;
        }
        name = (int32_t *)(mData + 0x9A38);
        memcpy(name, D_80150ED4, 21);
        *(int32_t *)(mData + 0x9A84) = 128;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iSaveSettings;
        EGSMiscMemset((uint32_t *)(mData + 4), 0, 256);
        save = (Title2SaveSettings *)(mData + 4);
        save->flags[0] = (gGameOptionFlags >> 9) & 1;
        save->flags[1] = (gGameOptionFlags >> 10) & 1;
        save->flags[2] = (gGameOptionFlags >> 11) & 1;
        save->flags[3] = (D_8012D6F8 >> 9) & 1;
        save->flags[4] = (D_8012D6F8 >> 10) & 1;
        save->flags[5] = (D_8012D6F8 >> 11) & 1;
        save->mp_option0 = mpOptionIndex_8012D738.index;
        save->mp_option1 = mpOptionIndex_8012D738.index >> 1;
        save->split_vertical = gSplitVertical;
        if (!gMultiPlayerFlag) {
            save->volume[0] = SysSoundGetMasterVolume(0);
            save->volume[1] = SysSoundGetMasterVolume(1);
            save->volume[2] = SysSoundGetMasterVolume(2);
        } else {
            save->volume[0] = D_8012D734.volume[0];
            save->volume[1] = D_8012D734.volume[1];
            save->volume[2] = D_8012D734.volume[2];
        }
        save->stereo = SysSoundGetStereoFlag();
        mp = &D_8012D734;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 5; j++)
                save->names[i][j] = mp->names[i][j];
        }
        EGSMiscMemcpy(save + 1, save, 15);
        data = mData;
        cheat = &gCheatInfo;
        EGSMiscMemcpy(data + 132, cheat, 1);
        EGSMiscMemcpy(data + 136, cheat, 1);
        size = (int32_t *)(mData + 0x9A84);
        exists = D_8015E5B8;
        *size = 256;
        if (exists) {
            iOperationPush(3);
            iOperationPush(7);
            mCardFailedCallback = Title2ShowQuery_2D04;
        } else {
            iOperationPush(4);
        }
        mCardSuccessCallback = Title2PushModeQuery_2D34;
    }
}
