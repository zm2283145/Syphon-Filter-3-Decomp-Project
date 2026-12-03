#include "sf3/script.h"

/* SF3-only script command; function and global names are guesses. */
extern int16_t ssScriptSelectedItem;

void ssSetSelectedItem(int16_t item)
{
    ssScriptSelectedItem = item;
}
