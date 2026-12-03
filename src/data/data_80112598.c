/* MAIN .data 0x80112598-0x801125D4 (60 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_80112598[15] __attribute__((section(".data"))) = {
    0x00000013, 0xFFFF0000, 0x000000FF, 0x14250601, 0x00000011, 0x00000014,
    0xFFFF0000, 0x000000FF, 0x14250601, 0x00000011, 0x00000015, 0xFFFF0000,
    0x000000FF, 0x14250601, 0x00000011,
};
