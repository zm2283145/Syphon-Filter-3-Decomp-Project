#include <stdint.h>

/* LevelGetMenuHogHeader: SF2 SYPHON.MAP name by position (LevelObjectiveAdd, LevelGetMenuHogHeader; 12 bytes in both
 * games). Returns the loaded menu HOG header; gLevelMenuHogHeader is a guessed name. */
extern void *gLevelMenuHogHeader; /* name is a guess */

void *LevelGetMenuHogHeader(void)
{
    return gLevelMenuHogHeader;
}