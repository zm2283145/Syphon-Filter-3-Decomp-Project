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
void SubtitleXAStart(int16_t xa)
{
    ssSubtitleXAPlaying = xa;
    if (ssSubtitleText != NULL && xa == ssThisXA) {
        strcpy(ssSubtitleBuffer, ssSubtitleText);
        ssSubtitleText = NULL;
        iSubtitle(ssSubtitleBuffer, ssSubtitleFrames);
    }
}
