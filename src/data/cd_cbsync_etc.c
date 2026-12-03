/* MAIN data 0x8011FE90-0x8011FEB4 (36 bytes): SF3 counterparts of the SF2 prototype objects
 * at 0x801164CC-0x801164F0 (SYPHON.MAP). The span between the neighbouring matched objects has the
 * same size as in the prototype, so the objects keep the prototype names and extents; values are
 * SF3's, pointer slots (pointers in both games) are relocated. Element types are storage
 * widths; the original declarations are not reconstructed. */

/* SF2 prototype 0x801164CC */
unsigned int CD_cbsync[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801164D0 */
unsigned int CD_cbready[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801164D4 */
unsigned int CD_debug[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801164D8 */
unsigned int CD_status[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801164DC */
unsigned int CD_status1[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801164E0 */
unsigned int CD_nopen[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801164E4 */
unsigned int CD_pos[1] __attribute__((section(".data"))) = {
    0x00000002,
};
/* SF2 prototype 0x801164E8: CD_mode (1 byte) and CD_com (3 bytes, 0x801164E9). The compiler
 * aligns every data object to 4, so the two are emitted as one 4-byte object here. */
unsigned char CD_mode[4] __attribute__((section(".data"))) = { 0x00, 0x00, 0x00, 0x00 };
/* SF2 prototype 0x801164EC */
unsigned int DS_active[1] __attribute__((section(".data"))) = {
    0x00000000,
};
