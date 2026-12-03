/* String literals in MAIN .rdata 0x8010D890-0x8010D8B0 (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010D890[] = "\\MOVIE2.HOG;1";
RDATA const char D_8010D8A0[] = "\\MOVIE1.HOG;1";
