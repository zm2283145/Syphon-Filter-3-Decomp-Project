/* SF3 retail BIN/TITLE.OVL +0x26E4..+0x27F0: TitleFunction_026E4 (268 bytes); the assembler pads its .text to 272 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_026E4 (SF2 twin title_0342C): converts an ASCII card title to Shift-JIS (full-width letters, digits and punctuation); returns failure for unknown characters. */
/* TitleFunction_026E4: Converts an ASCII card title to Shift-JIS (byte-swapped halfwords): letters and digits to full-width, space and % : ( ) - to their full-width forms, anything else to a space with a failure result; terminates the output. */
int32_t TitleFunction_026E4(char *s, uint16_t *out)
{
    extern int32_t strlen(const char *s);
    int32_t ok;
    int32_t i, n;
    int32_t w;

    ok = 1;
    n = strlen(s);
    for (i = 0; i < n; i++) {
        switch (s[i]) {
        case 'a' ... 'z':
            w = s[i] - 0x7DE0;
            break;
        case '0' ... '9':
        case 'A' ... 'Z':
            w = s[i] + 0x821F;
            break;
        default:
            ok = 0;
        case ' ':
            w = 0x8140;
            break;
        case '%':
            w = 0x8193;
            break;
        case ':':
            w = 0x8146;
            break;
        case '(':
            w = 0x8169;
            break;
        case ')':
            w = 0x816A;
            break;
        case '-':
            w = 0x817C;
            break;
        }
        out[i] = (w << 8) | ((uint16_t)w >> 8);
    }
    out[i] = 0;
    return ok;
}
