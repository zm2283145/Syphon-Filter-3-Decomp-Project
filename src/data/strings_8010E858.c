/* String literals in MAIN .rdata 0x8010E858-0x8010E89C (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010E858[] = "CdRead: sector error\n";
RDATA const char D_8010E870[] = "CdRead: Shell open...\n";
RDATA const char D_8010E888[] = "CdRead: retry...\n";
