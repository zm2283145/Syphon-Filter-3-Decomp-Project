/* String literals in MAIN .rdata 0x8010E518-0x8010E804 (word aligned, zero padded).
 * The original code addressed them as anonymous literals; the D_<address> names are
 * placeholders until the owning functions are matched. The section attribute keeps the
 * short literals out of .sdata (-G8), as the compiler's literal pool did. */

#define RDATA __attribute__((section(".rdata")))

RDATA const char D_8010E518[] = "$Id: sys.c,v 1.140 1998/01/12 07:52:27 noda Exp yos $";
RDATA const char D_8010E550[] = "ResetGraph:jtb=%08x,env=%08x\n";
RDATA const char D_8010E570[] = "ResetGraph(%d)...\n";
RDATA const char D_8010E584[] = "SetGraphDebug:level:%d,type:%d reverse:%d\n";
RDATA const char D_8010E5B0[] = "SetGrapQue(%d)...\n";
RDATA const char D_8010E5C4[] = "DrawSyncCallback(%08x)...\n";
RDATA const char D_8010E5E0[] = "SetDispMask(%d)...\n";
RDATA const char D_8010E5F4[] = "DrawSync(%d)...\n";
RDATA const char D_8010E608[] = "%s:bad RECT";
RDATA const char D_8010E614[] = "(%d,%d)-(%d,%d)\n";
RDATA const char D_8010E628[] = "%s:";
RDATA const char D_8010E62C[] = "ClearImage";
RDATA const char D_8010E638[] = "ClearImage2";
RDATA const char D_8010E644[] = "LoadImage";
RDATA const char D_8010E650[] = "StoreImage";
RDATA const char D_8010E65C[] = "MoveImage";
RDATA const char D_8010E668[] = "ClearOTag(%08x,%d)...\n";
RDATA const char D_8010E680[] = "ClearOTagR(%08x,%d)...\n";
RDATA const char D_8010E698[] = "DrawOTag(%08x)...\n";
RDATA const char D_8010E6AC[] = "PutDrawEnv(%08x)...\n";
RDATA const char D_8010E6C4[] = "DrawOTagEnv(%08x,&08x)...\n";
RDATA const char D_8010E6E0[] = "PutDispEnv(%08x)...\n";
RDATA const char D_8010E6F8[] = "GPU timeout:que=%d,stat=%08x,chcr=%08x,madr=%08x\n";
RDATA const char D_8010E72C[] = "LoadImage2";
RDATA const char D_8010E738[] = "not supported light mode %d\n";
RDATA const char D_8010E758[] = "(%d %d %d) (%d %d %d) (%d %d %d)\n";
RDATA const char D_8010E77C[] = "(%d %d %d)\n";
RDATA const char D_8010E788[] = "VSync: timeout\n";
RDATA const char D_8010E798[] = "$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $";
RDATA const char D_8010E7CC[] = "unexpected interrupt(%04x)\n";
RDATA const char D_8010E7E8[] = "intr timeout(%04x:%04x)\n";
