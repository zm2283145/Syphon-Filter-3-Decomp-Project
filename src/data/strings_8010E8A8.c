/* String literals in MAIN .rdata 0x8010E8A8-0x8010EA94 (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010E8A8[] = "%s: path level (%d) error\n";
RDATA const char D_8010E8C4[] = "%s: dir was not found\n";
RDATA const char D_8010E8DC[] = "CdSearchFile: disc error\n";
RDATA const char D_8010E8F8[] = "CdSearchFile: searching %s...\n";
RDATA const char D_8010E918[] = "%s:  found\n";
RDATA const char D_8010E924[] = "%s: not found\n";
RDATA const char D_8010E934[] = "CD_newmedia: Read error in cd_read(PVD)\n";
RDATA const char D_8010E960[] = "CD001";
RDATA const char D_8010E968[] = "CD_newmedia: Disc format error in cd_read(PVD)\n";
RDATA const char D_8010E998[] = "CD_newmedia: Read error (PT:%08x)\n";
RDATA const char D_8010E9BC[] = "CD_newmedia: sarching dir..\n";
RDATA const char D_8010E9DC[] = "\t%08x,%04x,%04x,%s\n";
RDATA const char D_8010E9F0[] = "CD_newmedia: %d dir entries found\n";
RDATA const char D_8010EA14[] = "CD_cachefile: dir not found\n";
RDATA const char D_8010EA34[] = "CD_cachefile: searching...\n";
RDATA const char D_8010EA50[] = ".";
RDATA const char D_8010EA54[] = "..";
RDATA const char D_8010EA58[] = "\t(%02x:%02x:%02x) %8d %s\n";
RDATA const char D_8010EA74[] = "CD_cachefile: %d files found\n";
