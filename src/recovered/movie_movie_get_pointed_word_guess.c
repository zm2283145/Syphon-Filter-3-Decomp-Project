/* SF3 retail BIN/MOVIE.OVL +0x1824. Name is a guess (no SF1/SF2 counterpart found). */
#include "sf2/recovered.h"

extern int32_t *moviePointer_8014B074;

int32_t movieGetPointedWordGuess(void)
{
    return *moviePointer_8014B074;
}
