#include "sf3/recovered.h"
/* Ported from SF2 src/recovered/sf2_level_get_path_info.c; names from the SF2 SYPHON.MAP. */

int LevelGetPathInfo(int id, int *type, int *path)
{
    extern int gLevelGameObjCount;
    if (id >= gLevelGameObjCount || id < 0)
        return 0;
    *path = *(int *)(gameObjectsInfo + id * 76 + 0x2c);
    *type = *(short *)(gameObjectsInfo + id * 76 + 0x28);
    return 1;
}
