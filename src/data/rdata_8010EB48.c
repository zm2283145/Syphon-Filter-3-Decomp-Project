/* MAIN .rdata 0x8010EB48-0x8010EBA0 (88 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

const unsigned int D_8010EB50[8] __attribute__((section(".rdata"))) = {
    0x20414D44, 0x54415453, 0x45205355, 0x524F5252, 0x0A782520, 0x00000000,
    0x00000000, 0x00000000,
};
const unsigned int D_8010EB70[12] __attribute__((section(".rdata"))) = {
    0x735F7370, 0x5F74726F, 0x69727073, 0x622C6574, 0x7A203A67, 0x73657220,
    0x74756C6F, 0x206E6F69, 0x7265766F, 0x776F6C66, 0x0000000A, 0x00000000,
};
