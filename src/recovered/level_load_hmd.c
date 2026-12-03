#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_level_load_hmd.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void LevelLoadHMD(int *names, int *blocks, int level)
{
    extern int gHanHogFile;
    extern int gHanLvlHogFile;
    extern void EGSHogGetBlockByName(int, int, int *);
    int hog;
    int i;
    if (level == 0)
        hog = gHanHogFile;
    else
        hog = gHanLvlHogFile;
    for (i = 0; names[i]; i++)
        EGSHogGetBlockByName(hog, names[i], &blocks[level + i]);
}
