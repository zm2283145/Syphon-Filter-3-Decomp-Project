/* SF3 retail BIN/TITLE2.OVL +0x6704..+0x68D4: Title2Function_06704 (464 bytes); its .text is exactly the retail allocation. */
#include "sf3/recovered.h"

/* Title2Function_06704: multiplayer setup refresh after a cheat change. Renamed labels: Title2Function_05980->Title2SelectWindow_5980. */
void Title2Function_06704(void)
{
    extern int32_t gCheatInfo;
    extern uint8_t D_8012D6B4;
    extern uint8_t D_8012D6F8;
    extern uint8_t D_8012D734;
    extern int32_t D_8015C76C;
    extern char **D_8015C774;
    extern char **D_8015C77C;
    extern char **D_8015C780;
    extern char **D_8015C784;
    extern int32_t D_8015C78C;
    extern int32_t D_8015C794;
    extern int32_t D_8015C7A0;
    extern int32_t D_8015D1FC;
    extern void Title2Function_05A98(char *name);
    extern void Title2SelectWindow_5980(int32_t a);
    int32_t c0;
    int32_t c1;
    int32_t c2;
    int32_t saved;

    c1 = D_8012D6B4;
    c2 = D_8012D6F8;
    c0 = D_8012D734;
    saved = D_8015D1FC;
    D_8015C794 = D_8015C78C;
    if (gCheatInfo & 0x20)
        D_8015C794 |= 0x20;
    if (gCheatInfo & 0x40)
        D_8015C794 |= 0x40;
    if (gCheatInfo & 0x80)
        D_8015C794 |= 0x80;
    if (gCheatInfo & 0x100)
        D_8015C794 |= 0x100;
    if (gCheatInfo & 0x200)
        D_8015C794 |= 0x200;
    D_8015D1FC = 1;
    Title2Function_05A98(D_8015C780[D_8015C76C]);
    D_8015D1FC = 2;
    Title2Function_05A98(D_8015C774[c0]);
    D_8015D1FC = 3;
    Title2Function_05A98(D_8015C77C[c1]);
    D_8015D1FC = 0;
    Title2Function_05A98(D_8015C784[c2]);
    Title2SelectWindow_5980(saved);
    D_8015C7A0 = gCheatInfo;
}
