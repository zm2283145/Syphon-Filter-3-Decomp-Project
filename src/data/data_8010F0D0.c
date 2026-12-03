/* MAIN .data 0x8010F0D0-0x8010F0F0 (32 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int gEGSIdentityMatrix[1] __attribute__((section(".data"))) = {
    0x00001000,
};
unsigned int D_8010F0D4[1] __attribute__((section(".data"))) = {
    0x00000000,
};
unsigned int D_8010F0D8[1] __attribute__((section(".data"))) = {
    0x00001000,
};
unsigned int D_8010F0DC[1] __attribute__((section(".data"))) = {
    0x00000000,
};
unsigned int D_8010F0E0[4] __attribute__((section(".data"))) = {
    0x00001000, 0x00000000, 0x00000000, 0x00000000,
};
