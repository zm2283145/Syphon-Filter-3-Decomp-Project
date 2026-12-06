/* SF3 retail BIN/TITLE.OVL +0x4B28..+0x4D28: iSetupLevel (212 bytes) and iInitializeTitle (300), linked as one 512-byte .text that is exactly the retail allocation. */
#include "sf2/recovered.h"

/* SF3 TITLE +0x4B28: ported from SF2 src/recovered/overlay_sweep_round11.c (iSetupLevel) by normalized-shape twin search; SF3 call and data addresses relinked.
 * SF3 builds a 19-entry table and selects interface mode 10 (SF2: 21 and 9).
 * Renamed SF2-address labels: D_801582F8->D_80158E00, MenuSource_801385D4->MenuSource_8013C3B8. */

/* iSetupLevel: Builds the 19-entry level-select menu table, creates and styles its text window and switches the interface to level-select mode. */
void iSetupLevel(void)
{
    extern uint8_t *mData;
    extern int32_t MenuSource_8013C3B8[];
    extern struct E { int32_t a; int32_t *b; uint8_t *c; } D_80158E00[];
    int32_t win;
    int32_t i;
    struct E *t = D_80158E00;

    for (i = 0; i < 19; i++) {
        t->a = 0;
        t->b = &MenuSource_8013C3B8[i];
        t->c = mData + 0x8020 + i * 4;
        t++;
    }
    win = TextAddWindow(-70, -88, 170, 179);
    TextSetWindowColor(win, 110, 130, 200);
    TextSetWindowJustification(win, -1);
    *(int32_t *)(mData + 0x8004) = win;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 10);
}

/* SF3 port of SF2 src/recovered/overlay_sweep_round11.c (iInitializeTitle). SF3 clears three more state bytes and adds six title sprites (SF2 five). Renamed labels: sf_func_8014FAE8->sf_func_80153DD0. */
/* iInitializeTitle: Resets the title cursors and selection, adds the title sprites and starts the title-screen movie, clearing hard mode and super ammo. */
void iInitializeTitle(void)
{
    extern void iKillCursor(int32_t);
    extern void SysPlayMovie(int32_t);
    extern void sf_func_80153DD0(void);
    extern int32_t mTitleSelection[];
    extern uint8_t *mData;
    extern uint8_t *gTextCamera_l[] __asm__("gTextCamera");
    extern uint8_t gMovieOpenFlag[];
    extern int32_t mTitleScreenMovie[];
    extern uint8_t gDifficultyHard_l[] __asm__("gDifficultyHard");
    extern uint8_t gSuperAmmo_l[] __asm__("gSuperAmmo");
    extern uint8_t D_8012D6B4, D_8012D6F8, D_8012D734;
    int32_t i;

    iKillCursor(0);
    iKillCursor(1);
    InterfaceForceOff(0, 0);
    {
        int32_t *p = mTitleSelection;
        p[1] = 0;
        p[0] = 0;
        mTitleSelection[3] = 0;
        mTitleSelection[2] = 0;
        *(int16_t *)p = 1;
        *(int16_t *)&mTitleSelection[2] = 1;
    }
    D_8012D6B4 = 0;
    D_8012D6F8 = 0;
    D_8012D734 = 0;
    if (*(int32_t *)(mData + 0x9C00) == 0) {
        for (i = 0; i < 6; i++)
            EGSDisplayAddSprite(gTextCamera_l[0], mData + 0x9BD8 + i * 44);
    }
    if (!gMovieOpenFlag[0]) {
        SysPlayMovie(mTitleScreenMovie[0]);
        EGSDisplayTextOverMovies(gTextCamera_l[0], 1);
        sf_func_80153DD0();
        gDifficultyHard_l[0] = 0;
        gSuperAmmo_l[0] = 0;
    }
}
