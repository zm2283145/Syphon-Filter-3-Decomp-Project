/* MAIN .rdata 0x8010CB30-0x8010CB90 (96 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

const unsigned int D_8010CB30[4] __attribute__((section(".rdata"))) = {
    0x00000355, 0x00000000, 0x00000000, 0x00000000,
};
const unsigned int D_8010CB40[4] __attribute__((section(".rdata"))) = {
    0x00000001, 0x00000000, 0x00000000, 0x00000000,
};
const unsigned int D_8010CB50[4] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
const unsigned int D_8010CB60[4] __attribute__((section(".rdata"))) = {
    0x00000022, 0x00000000, 0x00000000, 0x00000000,
};
const unsigned int D_8010CB70[4] __attribute__((section(".rdata"))) = {
    0x00003249, 0x00003249, 0x00003249, 0x00000000,
};
const unsigned int D_8010CB80[4] __attribute__((section(".rdata"))) = {
    0x000002AA, 0x000002AA, 0x000002AA, 0x00000000,
};
