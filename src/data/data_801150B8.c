/* MAIN .data 0x801150B8-0x801150F4 (60 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

unsigned int D_801150B8[15] __attribute__((section(".data"))) = {
    0x00000033, 0xFFFF0000, 0x0000002A, 0x570D05FF, 0x0000FFFF, 0x00000034,
    0xFFFF0000, 0x0000002A, 0x570D05FF, 0x0000FFFF, 0x00000035, 0xFFFF0000,
    0x0000002A, 0x570D05FF, 0x0000FFFF,
};
