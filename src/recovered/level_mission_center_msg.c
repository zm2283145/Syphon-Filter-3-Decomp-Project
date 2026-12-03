#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_level_mission_center_msg.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

int LevelMissionCenterMsg(int text, int arg, unsigned char noshow)
{
    extern int TextAddString(int, int, int, int);
    extern void TextShowStringNow(int);
    extern void TextSetStringIntensity(int, int, int, int);
    extern void TextStringMakeNoise(int, int);
    int window;
    int string;
    window = TextAddWindow(-140, -6, 280, 25);
    TextSetWindowJustification(window, 0);
    string = TextAddString(window, text, arg, 0);
    if (!noshow)
        TextShowStringNow(string);
    TextSetStringIntensity(string, 255, 255, 255);
    TextStringMakeNoise(string, 1);
    return string;
}
