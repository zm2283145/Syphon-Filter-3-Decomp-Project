/* SF2 counterpart: title_0342C. Both overlays encode full-width Shift-JIS. */
int32_t ENCODE_CARD_TITLE(char *ascii, uint16_t *title)
{
    extern int32_t strlen(const char *ascii);
    int32_t supported;
    int32_t i, length;
    int32_t code;

    supported = 1;
    length = strlen(ascii);
    for (i = 0; i < length; i++) {
        switch (ascii[i]) {
        case 'a' ... 'z':
            code = ascii[i] - 0x7DE0;
            break;
        case '0' ... '9':
        case 'A' ... 'Z':
            code = ascii[i] + 0x821F;
            break;
        default:
            /* Substitute a space but finish the title even on failure. */
            supported = 0;
        case ' ':
            code = 0x8140;
            break;
        case '%':
            code = 0x8193;
            break;
        case ':':
            code = 0x8146;
            break;
        case '(':
            code = 0x8169;
            break;
        case ')':
            code = 0x816A;
            break;
        case '-':
            code = 0x817C;
            break;
        }
        /* Card titles store the high byte first on the little-endian PS1. */
        title[i] = (code << 8) | ((uint16_t)code >> 8);
    }
    title[i] = 0;
    return supported;
}
