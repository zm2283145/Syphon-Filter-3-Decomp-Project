/* MAIN .data 0x8011FB2C-0x8011FB34 (8 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

extern char D_8010E798[];

unsigned int D_8011FB2C[2] __attribute__((section(".data"))) = {
    (unsigned int)D_8010E798, 0x00000000,
};
