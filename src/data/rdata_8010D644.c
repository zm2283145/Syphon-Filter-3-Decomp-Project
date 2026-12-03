/* MAIN .rdata 0x8010D644-0x8010D6A4 (96 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

const unsigned int D_8010D644[8] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};
const unsigned int D_8010D664[4] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000FFF, 0x00000000, 0x00000000,
};
const unsigned int D_8010D674[4] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
const unsigned int D_8010D684[4] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00001000, 0x00000000, 0x00000000,
};
const unsigned int D_8010D694[4] __attribute__((section(".rdata"))) = {
    0x00000003, 0x00000009, 0x00000003, 0x00000000,
};
