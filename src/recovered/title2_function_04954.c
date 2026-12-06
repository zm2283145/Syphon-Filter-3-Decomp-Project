/* SF3 retail BIN/TITLE2.OVL +0x4954..+0x4AC4: Title2Function_04954 (368 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* Title2Function_04954 (SF2 twin title_04A18): TITLE2 copy of the load/save entry select. Renamed labels: D_8014BFD4->D_80151144, D_80156BE4->mCurItem, D_80156C74->D_8015CD64, D_80158868->D_8015E96C, D_8015886C->D_8015E970, iTitlePushModeIfSet->Title2PushModeIfSet_4930, D_80156B6C->title2SaveEntries_8015CC5C. */
/* Title2Function_04954: Title load/save entry select: for a file entry formats its card file name into the work area and pushes title mode 5; for the new-file entry copies the card game-file template and asks the overwrite/settings query; the last entry restarts the title. */
void Title2Function_04954(void)
{
    struct TitleItem { int32_t f0; char **name; int32_t *text; };
    extern uint8_t *mData;
    extern int32_t mCurItem[];
    extern int32_t D_8015CD64;
    extern struct TitleItem title2SaveEntries_8015CC5C[];
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern char D_80151144[];
    extern int32_t titleCardGameFileTemplate[];
    extern char *D_8015E96C;
    extern char *D_8015E970;
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iTitlePushMode(int32_t mode);
    extern void Title2PushModeIfSet_4930(void);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(void));
    int32_t idx;
    int32_t *name;

    idx = mCurItem[0] - 1;
    if (idx < D_8015CD64 - 2) {
        SysPlaySong(5, 1, 0, 0);
        if (idx < mNumSyphonFiles) {
            sprintf((char *)(mData + 0x9A38), D_80151144, *title2SaveEntries_8015CC5C[mCurItem[0]].name);
            iTitlePushMode(5);
        } else {
            name = (int32_t *)(mData + 0x9A38);
            memcpy(name, titleCardGameFileTemplate, 13);
            iQuery(mSettingsExist ? D_8015E96C : D_8015E970, 2, 0, Title2PushModeIfSet_4930);
        }
    } else {
        SysPlaySong(5, 0, 0, 0);
        iTitleRestart();
    }
}
