/* MAIN .data 0x8011FB40-0x8011FB80 (64 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

extern char D_8011EAC4[];
extern char D_8011FB2C[];
extern char L_800F7F3C[];

unsigned int D_8011FB40[3] __attribute__((section(".data"))) = {
    0x00000000, (unsigned int)L_800F7F3C, (unsigned int)D_8011EAC4,
};
unsigned int D_8011FB4C[1] __attribute__((section(".data"))) = {
    (unsigned int)D_8011FB2C,
};
unsigned int D_8011FB50[1] __attribute__((section(".data"))) = {
    0x1F801070,
};
unsigned int D_8011FB54[1] __attribute__((section(".data"))) = {
    0x1F801074,
};
unsigned int D_8011FB58[1] __attribute__((section(".data"))) = {
    0x1F8010F0,
};
unsigned int D_8011FB5C[4] __attribute__((section(".data"))) = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
unsigned int D_8011FB6C[4] __attribute__((section(".data"))) = {
    0x1F801040, 0x00000000, 0x00000000, 0x00000000,
};
unsigned int D_8011FB7C[1] __attribute__((section(".data"))) = {
    0x00000000,
};
