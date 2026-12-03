#include "sf3/recovered.h"
#include "sf3/gte.h"

/* Loads the GTE background (ambient) colour registers RBK/GBK/BBK. */
void EGSDisplaySetGTEAmbient(int32_t red, int32_t green, int32_t blue)
{
    gte_ldbkdir(red, green, blue);
}