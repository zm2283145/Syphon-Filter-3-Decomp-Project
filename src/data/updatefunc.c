/* updateFunc: MAIN data 0x801179D0, 28 bytes. Name from the SF2 prototype SYPHON.MAP
 * (0x8010DF9C); same layout as the prototype with SF3 addresses in the 5 pointer slots.
 * Pointer targets are named after matched symbols where known, otherwise by address.
 * Element type is the storage width only; the original declaration is not reconstructed. */

extern char func_80070938[];
extern char func_80073B74[];
extern char func_800768C8[];
extern char func_800789BC[];
extern char func_80078B94[];

unsigned int updateFunc[7] = {
    (unsigned int)func_800768C8, 0x00000000, 0x00000000, (unsigned int)func_800789BC,
    (unsigned int)func_80070938, (unsigned int)func_80078B94, (unsigned int)func_80073B74,
};
