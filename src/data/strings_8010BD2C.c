/* String literals in MAIN .rdata 0x8010BD2C-0x8010BDCC (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010BD2C[] = "OBJ_GEN";
RDATA const char D_8010BD34[] = "\\FOG%s\\%s.FOG;1";
RDATA const char D_8010BD44[] = "INIT.OVL";
RDATA const char D_8010BD50[] = "\\%s\\SLF.RFF;1";
RDATA const char D_8010BD60[] = "MOVIE.OVL";
RDATA const char D_8010BD6C[] = "\\COMMON\\%s;1";
RDATA const char D_8010BD7C[] = "\\%s\\%s;1";
RDATA const char D_8010BD88[] = "\\REL\\%s;1";
RDATA const char D_8010BD94[] = "C:\\DEVEL\\GAMECODE";
RDATA const char D_8010BDA8[] = "\\BIN\\%s;1";
RDATA const char D_8010BDB4[] = "TITLE2.OVL";
RDATA const char D_8010BDC0[] = "TITLE.OVL";
