/* SF3 retail BIN/TITLE.OVL +0x3D30..+0x3EA0: TitleFunction_03D30 (368 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* TitleFunction_03D30 (SF2 twin title_04A18): load/save entry select - formats the card file name for a file entry, copies the game-file template and queries for the new-file entry, restarts the title for the last entry. Renamed labels: D_8014BFD4->D_80150E38, D_80156BE4->mCurItem, D_80156C74->D_801574B4, D_80158868->D_8015E96C, D_8015886C->D_8015E970, iTitlePushModeIfSet->iTitleSetModeIfTrue, D_80156B6C->titleSaveEntries_801573AC. */
/* TitleFunction_03D30: Title load/save entry select: for a file entry formats its card file name into the work area and pushes title mode 5; for the new-file entry copies the card game-file template and asks the overwrite/settings query; the last entry restarts the title. */
void TitleFunction_03D30(void)
{
    struct TitleItem { int32_t f0; char **name; int32_t *text; };
    extern uint8_t *mData;
    extern int32_t mCurItem[];
    extern int32_t D_801574B4;
    extern struct TitleItem titleSaveEntries_801573AC[];
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern char D_80150E38[];
    extern int32_t titleCardGameFileTemplate[];
    extern char *D_8015E96C;
    extern char *D_8015E970;
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iTitlePushMode(int32_t mode);
    extern void iTitleSetModeIfTrue(void);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(void));
    int32_t idx;
    int32_t *name;

    idx = mCurItem[0] - 1;
    if (idx < D_801574B4 - 2) {
        SysPlaySong(5, 1, 0, 0);
        if (idx < mNumSyphonFiles) {
            sprintf((char *)(mData + 0x9A38), D_80150E38, *titleSaveEntries_801573AC[mCurItem[0]].name);
            iTitlePushMode(5);
        } else {
            name = (int32_t *)(mData + 0x9A38);
            memcpy(name, titleCardGameFileTemplate, 13);
            iQuery(mSettingsExist ? D_8015E96C : D_8015E970, 2, 0, iTitleSetModeIfTrue);
        }
    } else {
        SysPlaySong(5, 0, 0, 0);
        iTitleRestart();
    }
}
