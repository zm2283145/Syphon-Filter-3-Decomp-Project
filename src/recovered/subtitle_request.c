#include "sf3/recovered.h"

/* ssSubtitleXAPlaying, ssSubtitleText, ssSubtitleFrames and ssThisXA are SF2
 * prototype SYPHON.MAP counterpart names; ssSubtitleBuffer is a guess. The\r
 * function name SubtitleRequest is a guess (SF3-only routine). */
extern int32_t ssSubtitleXAPlaying;
extern char *ssSubtitleText;
extern uint32_t ssSubtitleFrames;
extern uint32_t ssThisXA;
extern uint32_t ssThisXATime;
extern uint32_t ssExecuteTime;
extern char ssSubtitleBuffer[];

void iSubtitle(char *text, uint32_t frames);
char *strcpy(char *dest, const char *src);
void SubtitleRequest(char *text, uint32_t frames, uint8_t withXA)
{
    if (withXA) {
        if (ssThisXATime != ssExecuteTime - 1) {
            return;
        }
        if (ssSubtitleXAPlaying != ssThisXA) {
            goto queue;
        }
    } else {
        ssSubtitleXAPlaying = -2;
    }
    strcpy(ssSubtitleBuffer, text);
    iSubtitle(ssSubtitleBuffer, frames);
    return;
queue:
    ssSubtitleText = text;
    ssSubtitleFrames = frames;
}
