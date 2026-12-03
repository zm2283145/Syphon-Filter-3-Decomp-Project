/* MAIN .sdata 0x80121E7C-0x80121EB8 (60 bytes): small initialized globals addressed through gp.
 * Object starts are the addresses MAIN/overlay code loads or stores (gp-relative or lui/lo
 * pairs) plus symbols the matched SF3 code names; every object extends to the next start
 * (.sdata objects are at most 8 bytes with -G8, so longer runs are split into words).
 * Names: from matched SF3 code where it names the address, otherwise D_<address>. */

unsigned int D_80121E7C = 0x00000000;
unsigned int D_80121E80 = 0x0000FFFF;
unsigned int D_80121E84 = 0xFFFFFFFF;
unsigned int mMovementList = 0x00000000;
unsigned int D_80121E8C = 0x00000000;
unsigned int D_80121E90 = 0x00000000;
unsigned int D_80121E94 = 0x00000000;
unsigned int mNPCCombatModeCallback = 0x00000000;
unsigned int mNPCDeactivateCallback = 0x00000000;
unsigned int D_80121EA0 = 0x00000000;
unsigned int D_80121EA4 = 0x00000001;
unsigned int D_80121EA8 = 0x00000000;
unsigned int D_80121EAC = 0x00AC0098;
unsigned int D_80121EB0 = 0x008100C7;
unsigned int D_80121EB4 = 0x010C010C;
