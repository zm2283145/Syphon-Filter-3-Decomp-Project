/* MAIN .rdata 0x8010D068-0x8010D168 (256 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

const unsigned int D_8010D068[16] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
const unsigned int D_8010D0A8[8] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000001, 0x00000000,
    0x00000000, 0x00000000,
};
const unsigned int D_8010D0C8[4] __attribute__((section(".rdata"))) = {
    0xFFFFFF56, 0x00000000, 0x00000000, 0x00000000,
};
const unsigned int D_8010D0D8[4] __attribute__((section(".rdata"))) = {
    0x00000000, 0x000003E9, 0x00000000, 0x00000000,
};
const unsigned int D_8010D0E8[20] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000001, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};
const unsigned int D_8010D138[12] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00001000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
