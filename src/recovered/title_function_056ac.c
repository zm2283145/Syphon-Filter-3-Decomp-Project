/* SF3 retail BIN/TITLE.OVL +0x56AC..+0x59D8: TitleFunction_056AC (812 bytes); the assembler pads its .text to 816 (4 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* TitleFunction_056AC (offset placeholder; single-player copy of Title2Function_08104 / SF2 title_071D8): adds a list of title strings to a text window. Renamed labels: D_8015873C->D_8015E840, D_80158758->D_8015E85C, D_80158780->D_8015E884, D_801587AC->D_8015E8B0, Title_iCreateMultiString->iCreateMultiString, D_80158670->D_8015E708, D_8014C070->D_80150E7C. */
void TitleFunction_056AC(int32_t window, int32_t count, struct TitleEntry { int32_t type; char **text; int32_t *strings; } *entry)
{
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern char *D_8015E708[4];
    extern char D_80150E7C[];
    extern char *D_8015E840;
    extern char *D_8015E85C;
    extern char *D_8015E884;
    extern char *D_8015E8B0[2];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern int32_t TextAddStringMulti(int32_t window, int32_t count, char **texts, int32_t flags, struct SF2Font16 *font, int32_t *tickets);
    extern void TextStringMakeNoise(int32_t ticket, int32_t noise);
    extern int32_t TextStringLength(int32_t ticket, int32_t all);
    char buffer[24];
    char *strs[3];
    int32_t *cursor = (int32_t *)-1;
    struct SF2Font16 *font = (struct SF2Font16 *)-1;
    int32_t i;
    int32_t n;

    if (mTitleMode != 8) {
        cursor = (int32_t *)(mData + 0x8020);
        font = (struct SF2Font16 *)(mData + 0x8098);
    }
    for (i = 0; i < count; i++, entry++) {
        strs[0] = *entry->text;
        n = 0;
        switch (entry->type) {
        case 0:
        case 7:
        default:
            if (entry->text != 0)
                n = 1;
            break;
        case 1:
            if (entry->text != 0) {
                n = 3;
                iCreateMultiString(2, buffer, &strs[1], D_8015E708[1], D_8015E708[0]);
            } else {
                n = 2;
                iCreateMultiString(2, buffer, &strs[0], D_8015E708[1], D_8015E708[0]);
            }
            break;
        case 2:
            if (entry->text != 0) {
                n = 3;
                iCreateMultiString(2, buffer, &strs[1], D_8015E708[3], D_8015E708[2]);
            } else {
                n = 2;
                iCreateMultiString(2, buffer, &strs[0], D_8015E708[3], D_8015E708[2]);
            }
            break;
        case 8:
            sprintf(buffer, D_80150E7C, D_8015E840);
            n = 2;
            strs[1] = buffer;
            break;
        case 5:
            strs[0] = 0;
            n = 8;
            break;
        case 3:
            sprintf(buffer, D_80150E7C, D_8015E85C);
            n = 2;
            strs[1] = buffer;
            break;
        case 6:
            n = 2;
            strs[1] = D_8015E884;
            break;
        case 4:
            n = 3;
            strs[1] = D_8015E8B0[0];
            strs[2] = D_8015E8B0[1];
            break;
        }
        if (n != 0) {
            if (mTitleMode != 8) {
                entry->strings = cursor;
                cursor += n;
            }
            if (n == 1)
                *entry->strings = TextAddString(window, strs[0], -1, font);
            else if (n >= 4)
                TextAddStringMulti(window, n, entry->text, -1, font, entry->strings);
            else
                TextAddStringMulti(window, n, strs, -1, font, entry->strings);
            if (*entry->strings == -1)
                return;
            TextStringMakeNoise(*entry->strings, 1);
            font += TextStringLength(*entry->strings, 1);
        } else if (mTitleMode != 8) {
            entry->strings = 0;
        }
    }
}
