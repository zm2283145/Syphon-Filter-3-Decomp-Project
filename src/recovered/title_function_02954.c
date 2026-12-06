/* SF3 retail BIN/TITLE.OVL +0x2954..+0x2B08: TitleFunction_02954 (436 bytes); the assembler pads its .text to 448 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_02954 (SF2 twin title_0369C, size differs): memory-card save of the game or settings file; restarts the title for an empty game-file name. Renamed labels: D_8014BF04->D_80150D54, D_801566F8->D_80156F38, D_801568F8->D_80157138, D_801587DC->D_8015E8E0, D_80158870->D_8015E974, func_801447C4->func_80148FC4, func_80144DA8->func_801495A8, func_8014ED7C->TitleFunction_026E4, iTitleQueryString107->iTitleOpenWindowB. */
/* TitleFunction_02954: Memory-card save: builds the card file title (game file or settings file icon), converts it with TitleFunction_026E4 (SF2 title_0342C), creates the card file and, on success, queries, writes the icon block and queues the card operations (failure callback iTitleOpenWindowB); otherwise flushes the operation queue. */
void TitleFunction_02954(int32_t go)
{
    struct CardIcon { int32_t f0; uint16_t title[1]; };
    extern uint8_t *mData;
    extern char titleCardFileTemplate[];
    extern char D_80150D54[];
    extern char *D_8015E974;
    extern char *D_8015E8E0;
    extern struct CardIcon D_80156F38;
    extern struct CardIcon D_80157138;
    extern void (*mCardFailedCallback)(void);
    extern int32_t strcmp(const char *a, const char *b);
    extern int32_t TitleFunction_026E4(char *s, uint16_t *out);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t func_801495A8(int32_t a, uint8_t *name, int32_t blocks);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    extern void func_80148FC4(int32_t a, uint8_t *name, struct CardIcon *icon, int32_t b, int32_t size);
    extern void iOperationPush(int32_t op);
    extern void iOperationFlush(void);
    extern void iTitleRestart(void);
    extern void iTitleOpenWindowB(void);
    char buf[40];
    struct CardIcon *icon;
    int32_t blocks;
    int32_t err;

    if (go) {
        if (strcmp((char *)(mData + 0x9A38), titleCardFileTemplate) != 0) {
            if (strlen((char *)(mData + 0x9A44)) == 0) {
                iTitleRestart();
                return;
            }
            sprintf(buf, D_80150D54, mData + 0x9A44);
            icon = &D_80156F38;
            blocks = 2;
        } else {
            strcpy(buf, D_8015E974);
            icon = &D_80157138;
            blocks = 1;
        }
        TitleFunction_026E4(buf, icon->title);
        if (iCardWaitForCompletion()) {
            err = func_801495A8(0, mData + 0x9A38, blocks);
            if (err == 0 || iCardCheckError(err)) {
                *(int32_t *)(mData + 0x9A7C) = 0;
                iQuery(D_8015E8E0, 4, 0, 0);
                func_80148FC4(0, mData + 0x9A38, icon, 0, 0x200);
                iOperationPush(3);
                iOperationPush(7);
                mCardFailedCallback = iTitleOpenWindowB;
                *(int32_t *)(mData + 0x9A7C) = 6;
                iOperationPush(0);
            }
        }
    } else {
        iOperationFlush();
    }
}
