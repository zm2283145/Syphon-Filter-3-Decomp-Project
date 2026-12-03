#include "sf3/recovered.h"

/* Loads the GTE background (ambient) colour registers RBK/GBK/BBK. */
void EGSDisplaySetGTEAmbient(int32_t red, int32_t green, int32_t blue)
{
    __asm__ volatile ("ctc2 %0, $13" : : "r" (red));
    __asm__ volatile ("ctc2 %0, $14" : : "r" (green));
    __asm__ volatile ("ctc2 %0, $15" : : "r" (blue));
}