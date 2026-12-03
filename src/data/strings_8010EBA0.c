/* String literals in MAIN .rdata 0x8010EBA0-0x8010EBCC (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010EBA0[] = "DMA bus error: code=%08x\n";
RDATA const char D_8010EBBC[] = "MADR[%d]=%08x\n";
