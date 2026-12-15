#include "sf2/recovered.h"
#include "sf3/mp_game_info.h"

/* Title2Function_09680 (offset placeholder): saves/restores the player selections and names and returns to the title interface. */
void Title2Function_09680(int32_t arg)
{
    /* Two native single-player names contain eight characters. Their NUL
     * occupies the selection byte at +8. Keep the full record accessible
     * to strcpy, including this overlap, as on the original hardware. */
    extern uint16_t D_8015C7A4, D_8015C7A6, D_8015C7A8, D_8015C7AA;
    extern uint32_t D_8015CCC8;
    extern uint32_t D_8015C728[12];
    extern uint32_t D_8015C6BC[27];
    extern uint16_t D_80121B72;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gEOLMultiPlayerDone;
    extern int32_t mTitleMode;
    extern char *strcpy(char *dst, const char *src);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t mode);

    D_8015C7A4 = ((uint8_t *)&gMpGameInfo.player[0])[8];
    D_8015C7A6 = ((uint8_t *)&gMpGameInfo.player[1])[8];
    D_8015C7A8 = gMpGameInfo.a;
    D_8015C7AA = D_80121B72;
    D_8015CCC8 = arg;
    if (mTitleMode == 16) {
        iTitleStart();
        iTitlePushMode(0);
        if (gMultiPlayerFlag) {
            iTitlePushMode(8);
            if (gEOLMultiPlayerDone)
                iTitlePushMode(13);
        } else
            iTitlePushMode(15);
    }
    ((uint8_t *)&gMpGameInfo.player[1])[8] = D_8015C7A6;
    gMpGameInfo.a = D_8015C7A8;
    ((uint8_t *)&gMpGameInfo.player[0])[8] = D_8015C7A4;
    if (!gMultiPlayerFlag)
        strcpy((char *)&gMpGameInfo.player[0], (const char *)D_8015C728[(int16_t)D_8015C7A4]);
    else {
        strcpy((char *)&gMpGameInfo.player[0], (const char *)D_8015C6BC[(int16_t)D_8015C7A4]);
        strcpy((char *)&gMpGameInfo.player[1], (const char *)D_8015C6BC[(int16_t)D_8015C7A6]);
    }
    if (arg != -1)
        iTitlePushMode(2);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
}
