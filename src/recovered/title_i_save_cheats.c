/* SF3 retail BIN/TITLE.OVL +0x1DDC..+0x20D0: iSaveCheats (756 bytes); the assembler pads its .text to 768 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iSaveCheats (SF2 twin name): memory-card cheat save. Renamed labels: D_80157370->D_80158DC0, D_8015880C->D_8015E910, iSaveComplete->TitleFunction_01D94, iTitleQueryString107->iTitleOpenWindowB. */
/* iSaveCheats: Memory card cheat save: when confirmed, either queues a cheat-only update of the existing settings file or (with space left) creates the settings file with default controller/option settings, copies the cheat bits into both save slots and queues the write; installs its own address as the retry callback and TitleFunction_01D94 as the success callback. */
void iSaveCheats(int32_t confirm)
{
    struct Settings {
        uint8_t joy[2][3];
        unsigned int f0 : 1;
        unsigned int f1 : 1;
        unsigned int f2 : 1;
        unsigned int f3 : 1;
        uint8_t vol0;
        uint8_t vol1;
        uint8_t vol2;
        uint8_t pad[50];
        uint8_t joyDefault[15];
    };
    extern uint8_t mSettingsExist;
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern uint8_t gCheatInfo[];
    extern void iTitleOpenWindowB(void);
    extern void TitleFunction_01D94(void);
    extern void (*mCardFailedCallback)(void);
    extern void (*mCardSuccessCallback)(void);
    extern uint8_t D_80158DC0;
    extern char *D_8015E910;

    extern void iOperationPush(int32_t op);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    struct Settings *s;
    int32_t i;
    int32_t *name;

    if (!confirm)
        return;
    if (mSettingsExist) {
        name = (int32_t *)(mData + 0x9a38);
        memcpy(name, titleCardFileTemplate, 21);
        {
            uint8_t *data = mData;

            *(int32_t *)(data + 0x9a84) = 0x80;
            *(int32_t *)(data + 0x9a88) = 0x280;
            *(void (**)(int32_t))(data + 0x9a8c) = iSaveCheats;
            EGSMiscMemcpy(data + 4, gCheatInfo, 1);
            EGSMiscMemcpy(data + 8, gCheatInfo, 1);
        }
        iOperationPush(3);
        iOperationPush(7);
        mCardFailedCallback = iTitleOpenWindowB;
    } else if (D_80158DC0 >= 15) {
        iQuery(D_8015E910, 1, 0, 0);
    } else {
        name = (int32_t *)(mData + 0x9a38);
        memcpy(name, titleCardFileTemplate, 21);
        *(int32_t *)(mData + 0x9a84) = 0x100;
        *(int32_t *)(mData + 0x9a88) = 0x200;
        *(void (**)(int32_t))(mData + 0x9a8c) = iSaveCheats;
        EGSMiscMemset((uint32_t *)(mData + 4), 0, 0x100);
        s = (struct Settings *)(mData + 4);
        for (i = 0; i < 2; i++) {
            s->joy[i][0] = 1;
            s->joy[i][1] = 1;
            s->joy[i][2] = 1;
        }
        s->f0 = 1;
        s->f1 = 0;
        s->f2 = 1;
        s->f3 = 1;
        s->vol0 = 0x7f;
        s->vol1 = 0x7f;
        s->vol2 = 0x78;
        EGSMiscMemcpy(s->joyDefault, s, 15);
        {
            uint8_t *data = mData;

            EGSMiscMemcpy(data + 0x84, gCheatInfo, 1);
            EGSMiscMemcpy(data + 0x88, gCheatInfo, 1);
        }
        iOperationPush(4);
    }
    mCardSuccessCallback = TitleFunction_01D94;
}
