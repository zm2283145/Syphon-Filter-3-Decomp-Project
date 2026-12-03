#include "sf3/recovered.h"

/* ssSubtitleXAPlaying, ssSubtitleText, ssSubtitleFrames and ssThisXA are SF2
 * prototype SYPHON.MAP counterpart names; ssSubtitleBuffer is a guess. */
extern int32_t ssSubtitleXAPlaying;
extern char *ssSubtitleText;
extern uint32_t ssSubtitleFrames;
extern uint32_t ssThisXA;
extern char ssSubtitleBuffer[];

void iSubtitle(char *text, uint32_t frames);
char *strcpy(char *dest, const char *src);
void Subtitle(char *text)
{
    if (ssSubtitleXAPlaying != -1) {
        if (text != NULL && text[1] != 0) {
            iSubtitle(text + 1, 0);
        } else if (ssSubtitleXAPlaying == -2) {
            ssSubtitleXAPlaying = -1;
        }
    }
}
