/* String literals in MAIN .rdata 0x8010ED94-0x8010EE24 (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010ED94[] = "CD_sync";
RDATA const char D_8010ED9C[] = "CD_ready";
RDATA const char D_8010EDA8[] = "%s...\n";
RDATA const char D_8010EDB0[] = "%s: no param\n";
RDATA const char D_8010EDC0[] = "CD_cw";
RDATA const char D_8010EDC8[] = "$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp yos $";
RDATA const char D_8010EE00[] = "CD_init:";
RDATA const char D_8010EE0C[] = "addr=%08x\n";
RDATA const char D_8010EE18[] = "CD_datasync";
