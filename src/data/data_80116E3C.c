/* MAIN .data 0x80116E3C-0x80116E84 (72 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int mainWordTable_4014[18] __attribute__((section(".data"))) = {
    0x00000003, 0x00000004, 0x00000000, 0x00000002, 0x00000001, 0x00000005,
    0x00000006, 0x00000007, 0x00000008, 0x00000003, 0x00000004, 0x00000000,
    0x00000002, 0x00000001, 0x00000005, 0x00000006, 0x00000007, 0x00000008,
};
