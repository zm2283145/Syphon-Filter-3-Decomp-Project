/* MAIN data 0x80117D54-0x80117DA4 (80 bytes): SF3 counterparts of the SF2 prototype objects
 * at 0x8010E394-0x8010E3E4 (SYPHON.MAP). The span between the neighbouring matched objects has the
 * same size as in the prototype, so the objects keep the prototype names and extents; values are
 * SF3's, pointer slots (pointers in both games) are relocated. Element types are storage
 * widths; the original declarations are not reconstructed. */

/* SF2 prototype 0x8010E394 */
unsigned int peek[13] = {
    0x00280014, 0x0006001F, 0x00150000, 0x00007FFE, 0x00000006, 0x00000000,
    0x00060000, 0x00000000, 0xFFC3874B, 0x0D0E0C0B, 0x0D0E0605, 0x04030605,
    0x0A090C0B,
};
/* SF2 prototype 0x8010E3C8 */
unsigned int xDir[4] = {
    0x00000D0E, 0x00001000, 0x00000000, 0x00000000,
};
/* SF2 prototype 0x8010E3D8 */
unsigned int mExciteLevelModTable[3] = {
    0x00000000, 0x0606060A, 0x1901000A,
};
