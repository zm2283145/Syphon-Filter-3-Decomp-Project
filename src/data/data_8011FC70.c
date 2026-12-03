/* MAIN .data 0x8011FC70-0x8011FD08 (152 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

extern char D_801227AC[];
extern char L_80010000[];
extern char hmdMin[];

unsigned int D_8011FC70[1] __attribute__((section(".data"))) = {
    0x00000000,
};
unsigned int D_8011FC74[7] __attribute__((section(".data"))) = {
    0x00000000, (unsigned int)L_80010000, 0x000FB510, (unsigned int)hmdMin, 0x00012A38, (unsigned int)D_801227AC,
    0x000241A4,
};
unsigned int D_8011FC90[2] __attribute__((section(".data"))) = {
    0x1F8010A0, 0x1F8010A4,
};
unsigned int D_8011FC98[6] __attribute__((section(".data"))) = {
    0x1F8010A8, 0x1F801810, 0x1F801814, 0x00000000, 0x00000000, 0x00000000,
};
unsigned int D_8011FCB0[4] __attribute__((section(".data"))) = {
    0x0000007F, 0x0000007F, 0x0000007F, 0x00000000,
};
unsigned int D_8011FCC0[2] __attribute__((section(".data"))) = {
    0x1F801800, 0x1F801801,
};
unsigned int D_8011FCC8[1] __attribute__((section(".data"))) = {
    0x1F801802,
};
unsigned int D_8011FCCC[1] __attribute__((section(".data"))) = {
    0x1F801803,
};
unsigned int D_8011FCD0[1] __attribute__((section(".data"))) = {
    0x1F801018,
};
unsigned int D_8011FCD4[1] __attribute__((section(".data"))) = {
    0x1F801020,
};
unsigned int D_8011FCD8[1] __attribute__((section(".data"))) = {
    0x1F8010F0,
};
unsigned int D_8011FCDC[1] __attribute__((section(".data"))) = {
    0x1F8010F4,
};
unsigned int D_8011FCE0[4] __attribute__((section(".data"))) = {
    0x1F801098, 0x1F801090, 0x1F8010A8, 0x1F8010A0,
};
unsigned int D_8011FCF0[6] __attribute__((section(".data"))) = {
    0x1F8010B8, 0x1F8010B0, 0x1F8010D8, 0x1F8010D0, 0x1F801070, 0x1F801074,
};
