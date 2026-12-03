/* String literals in MAIN .rdata 0x8010EEB0-0x8010EEF8 (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010EEB0[] = "SPU:T/O [%s]\n";
RDATA const char D_8010EEC0[] = "wait (reset)";
RDATA const char D_8010EED0[] = "wait (wrdy H -> L)";
RDATA const char D_8010EEE4[] = "wait (dmaf clear/W)";
