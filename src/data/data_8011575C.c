/* MAIN .data 0x8011575C-0x80115784 (40 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_8011575C[5] __attribute__((section(".data"))) = {
    0x0000FFFF, 0xFFFF0000, 0x000000FF, 0x000000FF, 0x0000FFFF,
};
unsigned int D_80115770[5] __attribute__((section(".data"))) = {
    0x0000FFFF, 0xFFFF0000, 0x000000FF, 0x000000FF, 0x0000FFFF,
};
