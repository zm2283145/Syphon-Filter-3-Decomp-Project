/* MAIN data 0x80121060-0x80121084 (36 bytes): SF3 counterparts of the SF2 prototype objects
 * at 0x8011769C-0x801176C0 (SYPHON.MAP). The span between the neighbouring matched objects has the
 * same size as in the prototype, so the objects keep the prototype names and extents; values are
 * SF3's, pointer slots (pointers in both games) are relocated. Element types are storage
 * widths; the original declarations are not reconstructed. */

/* SF2 prototype 0x8011769C */
unsigned int _spu_tsa[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801176A0 */
unsigned int _spu_transMode[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801176A4 */
unsigned int _spu_addrMode[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801176A8 */
unsigned int _spu_mem_mode[1] __attribute__((section(".data"))) = {
    0x00000002,
};
/* SF2 prototype 0x801176AC */
unsigned int _spu_mem_mode_plus[1] __attribute__((section(".data"))) = {
    0x00000003,
};
/* SF2 prototype 0x801176B0 */
unsigned int _spu_mem_mode_unit[1] __attribute__((section(".data"))) = {
    0x00000008,
};
/* SF2 prototype 0x801176B4 */
unsigned int _spu_mem_mode_unitM[1] __attribute__((section(".data"))) = {
    0x00000007,
};
/* SF2 prototype 0x801176B8 */
unsigned int _spu_inTransfer[1] __attribute__((section(".data"))) = {
    0x00000001,
};
/* SF2 prototype 0x801176BC */
unsigned int _spu_transferCallback[1] __attribute__((section(".data"))) = {
    0x00000000,
};
