#include <stdint.h>

extern int32_t D_8014C020;
extern int32_t D_8014C024;
extern int32_t D_8014C028;
extern int32_t D_8014C02C;
extern int32_t D_8014C030;
extern int32_t D_8014C034;
extern int32_t D_8014C038;
extern int32_t D_8014C03C;
extern int32_t EnterCriticalSection(void);
extern int32_t CloseEvent(int32_t event);
extern void ExitCriticalSection(void);

/* SF3 MOVIE +0x343C. SF2 SYPHON.MAP names the 180-byte routine at this position
 * _card_stop (existing MOVIE rows link 0x80149D8C as movieCardStopCore). Closes the
 * eight card events opened by _card_start. */
void _card_stop(void)
{
    int32_t critical = EnterCriticalSection();

    CloseEvent(D_8014C020);
    CloseEvent(D_8014C024);
    CloseEvent(D_8014C028);
    CloseEvent(D_8014C02C);
    CloseEvent(D_8014C030);
    CloseEvent(D_8014C034);
    CloseEvent(D_8014C038);
    CloseEvent(D_8014C03C);
    if (critical == 1) {
        ExitCriticalSection();
    }
}