/* MAIN .rdata 0x8010D1A8-0x8010D2E0 (312 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

extern char L_80062B00[];

const unsigned int D_8010D1A8[1] __attribute__((section(".rdata"))) = {
    (unsigned int)L_80062B00,
};
const unsigned int D_8010D1AC[62] __attribute__((section(".rdata"))) = {
    0xFFA50027, 0xFFAB0023, 0xFF9A001C, 0xFFA10019, 0xFF9AFF5D, 0xFFA1FF6A,
    0xFFA6FF51, 0xFFA6FF63, 0xFFDBFF51, 0xFFE7FF63, 0xFFE7FF5D, 0xFFF0FF6C,
    0x002CFF5D, 0x0036FF6C, 0x0038FF51, 0x003EFF6C, 0x0053FF51, 0x0052FF6C,
    0x005DFF5B, 0x0058FF72, 0x005DFFC6, 0x0058FFC9, 0x0066FFCF, 0x0058FFDA,
    0x00660019, 0x0058001B, 0x00560029, 0x00500023, 0x00150029, 0x00130023,
    0xFFF30029, 0xFFF50023, 0xFFAF0029, 0xFFAB0023, 0xFFA9002F, 0xFFA50027,
    0xFFA90073, 0xFFA5006D, 0xFFA90082, 0xFF9D0075, 0xFFA90098, 0xFF9D0097,
    0xFFAE009D, 0xFFA900A3, 0xFFD2009D, 0xFFCE00A3, 0xFFDA009D, 0xFFDA00AF,
    0xFFF3009D, 0xFFFB00AF, 0xFFFB0095, 0x000700A3, 0xFFFB0079, 0x00070077,
    0xFFFB006F, 0xFFFF006F, 0xFFFB0042, 0xFFFF003F, 0xFFFB0031, 0x000D0031,
    0xFFF30029, 0x00150029,
};
const unsigned int D_8010D2A4[3] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00000000, 0x00000000,
};
const unsigned int D_8010D2B0[4] __attribute__((section(".rdata"))) = {
    0x00000000, 0x00001000, 0x00000000, 0x00000000,
};
const unsigned int D_8010D2C0[4] __attribute__((section(".rdata"))) = {
    0x00001000, 0x00000000, 0x00000000, 0x00000000,
};
const char D_8010D2D0[16] __attribute__((section(".rdata"))) = "h%03d  z%02dx";
