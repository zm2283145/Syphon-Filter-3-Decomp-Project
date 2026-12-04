/* MAIN .rdata 0x8010DA60-0x8010DA98 (56 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

const unsigned int D_8010DA60[3] __attribute__((section(".rdata"))) = {
    0x5215A552, 0x9352159C, 0x158A5215,
};
const unsigned int D_8010DA6C[3] __attribute__((section(".rdata"))) = {
    0x520BB85E, 0xAF5E09AF, 0x08B8520A,
};
const unsigned int D_8010DA78[3] __attribute__((section(".rdata"))) = {
    0x00158152, 0x01000001, 0x067C5200,
};
const unsigned int sf3_text_camera_defaults[5] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
