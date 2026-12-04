#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_subtitle.c, SF2 retail 0x800B3644); global names from the SF2 SYPHON.MAP.
 * iScriptEventSubtitle is a GUESSED name: the 92-byte subtitle-stop helper that retail split out of SYPHON.MAP iScriptEvent
 * (the 540-byte event runner at 0x800B6894, which calls it for event 5 on the level script). */

void iScriptEventSubtitle(int32_t id)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void SubtitleContinue();
    if (id == ssSubtitleXAPlaying) {
        ssSubtitleXAPlaying = -1;
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0x7FFFFFFF);
        TextRemoveWindowNow(TextAddWindow(-100, 42, 200, 32));
    }
}
