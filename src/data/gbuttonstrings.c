/* gButtonStrings: MAIN data 0x80116E84, 36 bytes. Name from the SF2 prototype SYPHON.MAP
 * (0x8010D460); same layout as the prototype with SF3 addresses in the 9 pointer slots.
 * Pointer targets are named after matched symbols where known, otherwise by address.
 * Element type is the storage width only; the original declaration is not reconstructed. */

extern char D_80121E14[];
extern char D_80121E18[];
extern char D_80121E1C[];
extern char D_80121E20[];
extern char D_80121E24[];
extern char D_80121E28[];
extern char D_80121E2C[];
extern char D_80121E30[];
extern char D_80121E34[];

unsigned int gButtonStrings[9] = {
    (unsigned int)D_80121E34, (unsigned int)D_80121E30, (unsigned int)D_80121E2C, (unsigned int)D_80121E28,
    (unsigned int)D_80121E24, (unsigned int)D_80121E20, (unsigned int)D_80121E1C, (unsigned int)D_80121E18,
    (unsigned int)D_80121E14,
};
