/* MAIN .sdata 0x80121E50-0x80121E74 (36 bytes): small initialized globals addressed through gp.
 * Object starts are the addresses MAIN/overlay code loads or stores (gp-relative or lui/lo
 * pairs) plus symbols the matched SF3 code names; every object extends to the next start
 * (.sdata objects are at most 8 bytes with -G8, so longer runs are split into words).
 * Names: from matched SF3 code where it names the address, otherwise D_<address>. */

unsigned char D_80121E50 = 0x28;
unsigned char D_80121E51 = 0x30;
unsigned short D_80121E52 = 0x0050;
char D_80121E54[4] = "0P(";
unsigned int D_80121E58[2] = { 0x00000001, 0x00001F81 };
unsigned int D_80121E60[2] = { 0x00000000, 0x00000000 };
unsigned short D_80121E68 = 0x0020;
unsigned short D_80121E6A = 0x0000;
unsigned int D_80121E6C = 0x00000000;
unsigned int D_80121E70 = 0x00000000;
