/* PAL French/German/Italian/Spanish builds: the same routine as src/recovered/subtitle_internal.c
 * with a 128-byte line buffer (US/PAL-E: 100) for the longer localised subtitles. */
#include "sf3/recovered.h"

/* ssSubtitleString is the SF2 prototype SYPHON.MAP name; ssSubtitlePacket is a guess. */
extern int32_t ssSubtitleString;
extern uint8_t ssSubtitlePacket[];

void Subtitle(void);
void SubtitleContinue(void);
int32_t TextAddString(int32_t window, char *text, uint32_t frames, uint32_t flags);
uint32_t TextIsStringShowing(uint32_t id);
void TextShowStringNow(uint32_t id);
void TextSetStringIntensity(uint32_t id, uint8_t red, uint8_t green, uint8_t blue);

void iSubtitle(uint8_t *text, uint32_t frames)
{
    char line[128];
    char *out;
    int32_t delay;
    int32_t i;
    uint8_t c;
    uint8_t end;
    int32_t window;

    out = line;
    delay = 0;
    if (frames) {
        EGSDisplayQueueInterrupt((SfAddress)Subtitle, 0, 0);
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0);
    }
    for (i = 0; i < 128; i++, text++, out++) {
        c = *text;
        if (c == 0) {
            goto terminate;
        }
        if (c == '/') {
            for (;;) {
                text++;
                c = *text;
                if (c >= '0' && c <= '9') {
                    delay = (c - '0') + delay * 10;
                    continue;
                }
                end = c;
                if (end == 0) {
                    break;
                }
                if (end == '/') {
                    break;
                }
            }
            EGSDisplayQueueInterrupt((SfAddress)Subtitle, 0, 0x7fffffff);
            if (delay != 0 && delay < 666) {
                EGSDisplayQueueInterrupt(line[0] ? (SfAddress)Subtitle : (SfAddress)SubtitleContinue,
                                         delay, end ? (uint32_t)text : 0);
            }
terminate:
            *out = 0;
            break;
        }
        *out = c;
    }    window = TextAddWindow(-100, 42, 200, 32);
    if (TextIsStringShowing(ssSubtitleString)) {
        TextRemoveWindowNow(window);
    }
    if (line[0]) {
        TextSetWindowJustification(window, 0);
        TextSetWindowBackground(window, ssSubtitlePacket);
        EGSDisplayBuildPoly4FTrans(ssSubtitlePacket, 0x281814, 0, 0, 0, 0, 2);
        ssSubtitleString = TextAddString(window, line, frames ? frames : 120, 0);
        TextSetStringIntensity(ssSubtitleString, 255, 255, 0);
        TextShowStringNow(ssSubtitleString);
    } else {
        ssSubtitleString = -1;
    }
}


