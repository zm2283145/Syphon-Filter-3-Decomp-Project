/* MAIN .data 0x80112CDC-0x80112D90 (180 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_80112CDC[35] __attribute__((section(".data"))) = {
    0x00000004, 0xFFFF0000, 0x00000000, 0x000D05FF, 0x0000000B, 0x00000005,
    0xFFFF0000, 0x00000000, 0x000E05FF, 0x0000000B, 0x00000006, 0xFFFF0000,
    0x00000000, 0x000F05FF, 0x0000000B, 0x00010010, 0xFFFF0000, 0x00000000,
    0x000D05FF, 0x0000000B, 0x00010011, 0xFFFF0000, 0x00000000, 0x000E05FF,
    0x0000000B, 0x00010012, 0xFFFF0000, 0x00000000, 0x000F05FF, 0x0000000B,
    0x0000FFFF, 0xFFFF0000, 0x000000FF, 0x000000FF, 0x0000FFFF,
};
unsigned int D_80112D68[10] __attribute__((section(".data"))) = {
    0x00000004, 0xFFFF0000, 0xFD000012, 0x5E0D05FF, 0x0000FFFF, 0x00000005,
    0xFFFF0000, 0xFD000012, 0x5E0E05FF, 0x0000FFFF,
};
