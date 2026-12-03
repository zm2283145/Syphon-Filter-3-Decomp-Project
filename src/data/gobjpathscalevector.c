/* MAIN data 0x80116D20-0x80116D30 (16 bytes): SF3 counterparts of the SF2 prototype objects
 * at 0x8010D368-0x8010D378 (SYPHON.MAP). The span between the neighbouring matched objects has the
 * same size as in the prototype, so the objects keep the prototype names and extents; values are
 * SF3's, pointer slots (pointers in both games) are relocated. Element types are storage
 * widths; the original declarations are not reconstructed. */

/* SF2 prototype 0x8010D368 */
unsigned int gObjPathScaleVector[4] = {
    0x00001000, 0x00001000, 0x00001000, 0x00000000,
};
