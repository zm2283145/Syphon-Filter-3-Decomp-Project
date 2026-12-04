/* MAIN .rdata 0x8010B664-0x8010B704 (160 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

const unsigned int D_8010B664[40] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00001000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00001000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00001000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
