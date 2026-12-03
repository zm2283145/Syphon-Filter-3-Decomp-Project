/* SF3 retail BIN/TITLE2.OVL +0x77F0. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t title2Window_8011747C;

void Title2CreateWindow_77F0(void)
{
    int32_t window = TextAddWindow(-50, -38, 100, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    title2Window_8011747C = window;
}

