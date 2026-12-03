/* MAIN .data 0x8011557C-0x80115694 (280 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_8011557C[35] __attribute__((section(".data"))) = {
    0x00000002, 0x797A0000, 0x0000FDFF, 0x770E05FF, 0x0000FFFF, 0x00000003,
    0x797A0000, 0x0000FDFF, 0x770E05FF, 0x0000FFFF, 0x00000005, 0x3C340000,
    0x0000FDFF, 0x770E05FF, 0x0000FFFF, 0x00000006, 0x3C340000, 0x0000FDFF,
    0x770E05FF, 0x0000FFFF, 0x0014000E, 0xFF010000, 0x000000FF, 0x00050201,
    0x0000FFFF, 0x0000000E, 0xFF8D0000, 0x000000FF, 0x00020102, 0x0000FFFF,
    0x0000FFFF, 0xFFFF0000, 0x000000FF, 0x000000FF, 0x0000FFFF,
};
unsigned int D_80115608[30] __attribute__((section(".data"))) = {
    0x00000002, 0xFFFF0000, 0x00000053, 0x000000FF, 0x0000FFFF, 0x00000003,
    0xFFFF0000, 0x00000053, 0x000000FF, 0x0000FFFF, 0x00000005, 0xFFFF0000,
    0x00000042, 0x000000FF, 0x0000FFFF, 0x00000006, 0xFFFF0000, 0x00000042,
    0x000000FF, 0x0000FFFF, 0x0000000E, 0xFFFF0000, 0x00000053, 0x000201FF,
    0x0000FFFF, 0x0000FFFF, 0xFFFF0000, 0x000000FF, 0x000000FF, 0x0000FFFF,
};
unsigned int D_80115680[5] __attribute__((section(".data"))) = {
    0x00000002, 0x797A0000, 0x0000FDFF, 0x830E05FF, 0x0000FFFF,
};
