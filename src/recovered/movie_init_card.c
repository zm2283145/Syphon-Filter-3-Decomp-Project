#include <stdint.h>

extern void ChangeClearPAD(int32_t val);
extern int32_t VSync(int32_t mode);
extern int32_t EnterCriticalSection(void);
extern int32_t ReadInitPadFlag(void);
extern void ExitCriticalSection(void);
extern void MovieCallee_04330(int32_t shared);
extern void MovieCallee_04340(void);
extern void MovieCallee_0441C(void);
extern void MovieCallee_044B0(void);
extern void MovieCallee_04520(void);

/* SF3 MOVIE +0x2FD8. SF2 SYPHON.MAP names the 144-byte routine at this position
 * InitCARD; the existing MOVIE rows also link 0x80149928 as InitCARD. */
void InitCARD(int32_t shared)
{
    int32_t critical;

    ChangeClearPAD(0);
    VSync(0);
    critical = EnterCriticalSection();
    if (ReadInitPadFlag() == 0) {
        shared = 0;
    }
    MovieCallee_04330(shared);
    MovieCallee_04520();
    MovieCallee_0441C();
    MovieCallee_044B0();
    MovieCallee_04340();
    if (critical == 1) {
        ExitCriticalSection();
    }
}