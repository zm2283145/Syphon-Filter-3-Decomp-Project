/* String literals in MAIN .rdata 0x8010EBD0-0x8010ED7C (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010EBD0[] = "CdlReadS";
RDATA const char D_8010EBDC[] = "CdlSeekP";
RDATA const char D_8010EBE8[] = "CdlSeekL";
RDATA const char D_8010EBF4[] = "CdlGetTD";
RDATA const char D_8010EC00[] = "CdlGetTN";
RDATA const char D_8010EC0C[] = "CdlGetlocP";
RDATA const char D_8010EC18[] = "CdlGetlocL";
RDATA const char D_8010EC24[] = "?";
RDATA const char D_8010EC28[] = "CdlSetmode";
RDATA const char D_8010EC34[] = "CdlSetfilter";
RDATA const char D_8010EC44[] = "CdlDemute";
RDATA const char D_8010EC50[] = "CdlMute";
RDATA const char D_8010EC58[] = "CdlReset";
RDATA const char D_8010EC64[] = "CdlPause";
RDATA const char D_8010EC70[] = "CdlStop";
RDATA const char D_8010EC78[] = "CdlStandby";
RDATA const char D_8010EC84[] = "CdlReadN";
RDATA const char D_8010EC90[] = "CdlBackward";
RDATA const char D_8010EC9C[] = "CdlForward";
RDATA const char D_8010ECA8[] = "CdlPlay";
RDATA const char D_8010ECB0[] = "CdlSetloc";
RDATA const char D_8010ECBC[] = "CdlNop";
RDATA const char D_8010ECC4[] = "CdlSync";
RDATA const char D_8010ECCC[] = "DiskError";
RDATA const char D_8010ECD8[] = "DataEnd";
RDATA const char D_8010ECE0[] = "Acknowledge";
RDATA const char D_8010ECEC[] = "Complete";
RDATA const char D_8010ECF8[] = "DataReady";
RDATA const char D_8010ED04[] = "NoIntr";
RDATA const char D_8010ED0C[] = "CD timeout: ";
RDATA const char D_8010ED1C[] = "%s:(%s) Sync=%s, Ready=%s\n";
RDATA const char D_8010ED38[] = "DiskError: ";
RDATA const char D_8010ED44[] = "com=%s,code=(%02x:%02x)\n";
RDATA const char D_8010ED60[] = "CDROM: unknown intr";
RDATA const char D_8010ED74[] = "(%d)\n";
