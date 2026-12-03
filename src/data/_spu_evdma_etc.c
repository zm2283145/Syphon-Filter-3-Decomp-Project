/* MAIN data 0x801210B0-0x801210E4 (52 bytes): SF3 counterparts of the SF2 prototype objects
 * at 0x801176EC-0x80117720 (SYPHON.MAP). The span between the neighbouring matched objects has the
 * same size as in the prototype, so the objects keep the prototype names and extents; values are
 * SF3's, pointer slots (pointers in both games) are relocated. Element types are storage
 * widths; the original declarations are not reconstructed. */

/* SF2 prototype 0x801176EC */
unsigned int _spu_EVdma[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801176F0 */
unsigned int _spu_keystat[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801176F4 */
unsigned int _spu_trans_mode[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801176F8 */
unsigned int _spu_rev_flag[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x801176FC */
unsigned int _spu_rev_reserve_wa[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x80117700 */
unsigned int _spu_rev_offsetaddr[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x80117704 */
unsigned int _spu_rev_attr[5] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
/* SF2 prototype 0x80117718 */
unsigned int _spu_RQvoice[1] __attribute__((section(".data"))) = {
    0x00000000,
};
/* SF2 prototype 0x8011771C */
unsigned int _spu_RQmask[1] __attribute__((section(".data"))) = {
    0x00000000,
};
