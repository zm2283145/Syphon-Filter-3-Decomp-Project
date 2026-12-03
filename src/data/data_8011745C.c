/* MAIN .data 0x8011745C-0x8011746C (16 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_8011745C[4] __attribute__((section(".data"))) = {
    0x00000005, 0x00000005, 0x00000005, 0x00000005,
};
