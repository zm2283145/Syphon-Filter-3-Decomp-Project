/* MAIN .data 0x80120D10-0x80120D18 (8 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_80120D10[1] __attribute__((section(".data"))) = {
    0x00000000,
};
unsigned int D_80120D14[1] __attribute__((section(".data"))) = {
    0x00000000,
};
