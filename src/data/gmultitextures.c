/* gMultiTextures: MAIN data 0x801173D0, 36 bytes. Name from the SF2 prototype SYPHON.MAP
 * (0x8010D9AC); same layout as the prototype with SF3 addresses in the 3 pointer slots.
 * Pointer targets are named after matched symbols where known, otherwise by address.
 * Element type is the storage width only; the original declaration is not reconstructed. */

extern char D_801315D4[];
extern char D_801316E4[];
extern char D_80131794[];

unsigned int gMultiTextures[9] = {
    0x00000006, 0x00000000, (unsigned int)D_801315D4, 0x00000004,
    0x00000000, (unsigned int)D_80131794, 0x00000004, 0x00000000,
    (unsigned int)D_801316E4,
};
