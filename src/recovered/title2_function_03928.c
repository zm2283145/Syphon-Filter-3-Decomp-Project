/* SF3 retail BIN/TITLE2.OVL +0x3928..+0x3AAC: Title2Function_03928 (388 bytes); the assembler pads its .text to 400 (12 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* Title2Function_03928 (SF2 twin title_0369C): memory-card save - builds and converts the card file title, creates the card file and on success queries, writes the icon block and queues the card operations; otherwise flushes the operation queue. Renamed labels: D_8014BF04->D_8015106C, D_801566F8->D_8015C7E8, D_801568F8->D_8015C9E8, D_801587DC->D_8015E8E0, D_80158870->D_8015E974, func_801447C4->func_80148FC4, func_80144DA8->func_801495A8, func_8014ED7C->Title2Function_036B8, iTitleQueryString107->Title2ShowQuery_2D04. */
/* Title2Function_03928: Memory-card save: builds the card file title (game file or settings file icon), converts it with Title2Function_036B8 (SF2 title_0342C), creates the card file and, on success, queries, writes the icon block and queues the card operations (failure callback Title2ShowQuery_2D04); otherwise flushes the operation queue. */
void Title2Function_03928(int32_t go)
{
    struct CardIcon { int32_t f0; uint16_t title[1]; };
    extern uint8_t *mData;
    extern char titleCardFileTemplate[];
    extern char D_8015106C[];
    extern char *D_8015E974;
    extern char *D_8015E8E0;
    extern struct CardIcon D_8015C7E8;
    extern struct CardIcon D_8015C9E8;
    extern void (*mCardFailedCallback)(void);
    extern int32_t strcmp(const char *a, const char *b);
    extern int32_t Title2Function_036B8(char *s, uint16_t *out);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t func_801495A8(int32_t a, uint8_t *name, int32_t blocks);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    extern void func_80148FC4(int32_t a, uint8_t *name, struct CardIcon *icon, int32_t b, int32_t size);
    extern void iOperationPush(int32_t op);
    extern void iOperationFlush(void);
    extern void Title2ShowQuery_2D04(void);
    char buf[40];
    struct CardIcon *icon;
    int32_t blocks;
    int32_t err;

    if (go) {
        if (strcmp((char *)(mData + 0x9A38), titleCardFileTemplate) != 0) {
            sprintf(buf, D_8015106C, mData + 0x9A44);
            icon = &D_8015C7E8;
            blocks = 2;
        } else {
            strcpy(buf, D_8015E974);
            icon = &D_8015C9E8;
            blocks = 1;
        }
        Title2Function_036B8(buf, icon->title);
        if (iCardWaitForCompletion()) {
            err = func_801495A8(0, mData + 0x9A38, blocks);
            if (err == 0 || iCardCheckError(err)) {
                *(int32_t *)(mData + 0x9A7C) = 0;
                iQuery(D_8015E8E0, 4, 0, 0);
                func_80148FC4(0, mData + 0x9A38, icon, 0, 0x200);
                iOperationPush(3);
                iOperationPush(7);
                mCardFailedCallback = Title2ShowQuery_2D04;
                *(int32_t *)(mData + 0x9A7C) = 6;
                iOperationPush(0);
            }
        }
    } else {
        iOperationFlush();
    }
}
