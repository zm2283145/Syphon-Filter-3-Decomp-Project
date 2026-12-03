/* String literals in MAIN .rdata 0x8010B704-0x8010B744 (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010B704[] = "Assertion Failed in file %s on line %d:\n";
RDATA const char D_8010B730[] = "Program Halted!\n";
