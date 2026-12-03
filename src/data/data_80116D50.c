/* MAIN .data 0x80116D50-0x80116D98 (72 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_80116D50[10] __attribute__((section(".data"))) = {
    0x03010200, 0x01020203, 0x03030303, 0x03020243, 0x02020102, 0x00030303,
    0x00000000, 0x00000001, 0x00000000, 0x00000200,
};
unsigned int D_80116D78[8] __attribute__((section(".data"))) = {
    0x42424242, 0x42424242, 0x42424242, 0x42424242, 0x42424242, 0x42424242,
    0x02024242, 0x00000103,
};
