/* Initialized MAIN data reproduced from the retail bytes (0x8010EF00-0x8010EF40).
 * Object names from the SF2 prototype SYPHON.MAP; each object is byte-identical to its SF2
 * prototype counterpart. Extents run to the next prototype symbol and may include unnamed
 * static data. Element types are storage widths only; the original struct layouts are not
 * reconstructed yet. */

/* SF2 prototype 0x801058F0 */
unsigned int hmdMin[4] = {
    0xFFFFFFD0, 0xFFFFFF9C, 0xFFFFFFE0, 0x00000000,
};

/* SF2 prototype 0x80105900 */
unsigned int hmdMax[4] = {
    0x00000030, 0x00000064, 0x00000080, 0x00000000,
};

/* SF2 prototype 0x80105910 */
unsigned int gFoo[4] = {
    0x00000000, 0xFFFFF001, 0x00000000, 0x00000000,
};

/* SF2 prototype 0x80105920 */
unsigned int gNPCGouraudLight[4] = {
    0x00000960, 0x00000000, 0x00000960, 0x00000000,
};
