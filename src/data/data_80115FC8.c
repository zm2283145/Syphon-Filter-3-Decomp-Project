/* MAIN .data 0x80115FC8-0x80115FDC (20 bytes), split at the addresses MAIN code or data pointers
 * reference. Owning functions are not matched yet, so names are D_<address> placeholders
 * unless matched SF3 code names the address. Storage widths only. A 32-byte zero run at
 * the start of a compilation unit's .rdata is the per-unit header static the SF2 prototype
 * also has (there followed by the 'h/object.h' assert literal). */

#define RDATA __attribute__((section(".rdata")))

extern char D_8010CA28[];
extern char iCallbackBEAT[];
extern char iCallbackSLASH_KNEEL[];
extern char iCallbackSLIT[];
extern char iCallback_80110A54[];

unsigned int D_80115FC8[5] __attribute__((section(".data"))) = {
    (unsigned int)iCallbackSLIT, (unsigned int)iCallbackBEAT, (unsigned int)iCallbackSLASH_KNEEL, (unsigned int)iCallback_80110A54, (unsigned int)D_8010CA28,
};
