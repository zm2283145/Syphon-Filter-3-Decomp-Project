#include "sf3/recovered.h"

/* iInterfaceCountdownGenerateString: SYPHON.MAP name. SF3 passes the countdown record separately (SF2 used iface+3144). Formats the countdown (+196, in 1/20 s ticks) as
 * minutes / seconds / hundredths into buf with gStringTable[13]; the hundredths digit is jittered by rand() % 5. */
void iInterfaceCountdownGenerateString(uint8_t *iface, uint8_t *countdown, char *buf)
{
    extern char *gStringTable[];
    extern int rand(void);
    extern int sprintf(char *, const char *, ...);
    int min, sec, hund;

    if (*(int32_t *)(countdown + 196) > 0) {
        min = *(int32_t *)(countdown + 196) / 1200;
        hund = *(int32_t *)(countdown + 196) - min * 1200;
        sec = hund / 20;
        hund = (hund - sec * 20) * 5 + rand() % 5;
    } else {
        min = 0;
        sec = 0;
        hund = 0;
    }
    sprintf(buf, gStringTable[13], min, sec, hund);
}




