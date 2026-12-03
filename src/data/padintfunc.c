/* padIntFunc: MAIN data 0x80121018, 48 bytes. Name from the SF2 prototype SYPHON.MAP
 * (0x80117654); same layout as the prototype with SF3 addresses in the 5 pointer slots.
 * Pointer targets are named after matched symbols where known, otherwise by address.
 * Element type is the storage width only; the original declaration is not reconstructed. */

extern char func_80109908[];
extern char func_80109950[];
extern char func_80109A28[];
extern char func_80109AD4[];
extern char func_80109B98[];

unsigned int padIntFunc[12] = {
    (unsigned int)func_80109908, (unsigned int)func_80109950, (unsigned int)func_80109A28, (unsigned int)func_80109AD4,
    (unsigned int)func_80109B98, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x1F801040, 0x1F801070, 0x00000000,
};
