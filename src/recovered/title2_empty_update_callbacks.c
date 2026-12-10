/* Two contiguous, independent TITLE2 functions at +0x7850/+0x7858.
 * Mode 0 update points to the first (+0xC3AC); mode 10 update points
 * to the second (+0xC4EC). The per-frame dispatcher calls them without
 * arguments and ignores returns. Names follow the corresponding SF2
 * title-mode table roles; SF3's implementations are empty.
 * The complete allocation is 16 bytes, with no extra padding credit. */
void iUpdateTitle(void)
{
}

void iUpdateNewGame(void)
{
}
