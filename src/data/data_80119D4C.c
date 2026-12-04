/* MAIN .data 0x80119D4C-0x80119D5C (16 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_80119D4C[3] __attribute__((section(".data"))) = {
    0x00000000, 0x00000000, 0x00000000,
};
unsigned int D_80119D58[1] __attribute__((section(".data"))) = {
    0x00000000,
};
