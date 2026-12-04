/* MAIN .sdata 0x80121A44-0x80121AA4 (96 bytes): small initialized globals addressed through gp.
 * Object starts are the addresses MAIN/overlay code loads or stores (gp-relative or lui/lo
 * pairs) plus symbols the matched SF3 code names; every object extends to the next start
 * (.sdata objects are at most 8 bytes with -G8, so longer runs are split into words).
 * Names: from matched SF3 code where it names the address, otherwise D_<address>. */

extern char gDLA_none[];

unsigned int D_80121A44[2] = { 0x000000C0, 0x00F000C0 };
unsigned int D_80121A4C = 0x00000000;
unsigned int D_80121A50 = 0x00F00180;
unsigned int D_80121A54[2] = { 0x01800200, 0x00800080 };
unsigned int D_80121A5C = (unsigned int)gDLA_none;
unsigned short sf3_infrared_model[3] = { 0x0000, 0x0000, 0x0000 };
unsigned short D_80121A66 = 0x0000;
unsigned short D_80121A68 = 0x0000;
unsigned short D_80121A6A = 0x0000;
unsigned int D_80121A6C = 0x00000000;
unsigned int D_80121A70 = 0x00000000;
unsigned int D_80121A74 = 0x00000000;
unsigned int D_80121A78 = 0x00000000;
unsigned int gImagePtr = 0x00000000;
unsigned int sf3_infrared_active = 0x00000000;
unsigned int D_80121A84 = 0x00000000;
unsigned int mEGSHMDAnimationFinishedCallback = 0x00000000;
unsigned short D_80121A8C = 0x0000;
unsigned short D_80121A8E = 0x0001;
char D_80121A90[8] = "IR ERR";
unsigned char D_80121A98 = 0x12;
unsigned char D_80121A99 = 0x00;
unsigned short D_80121A9A = 0x0000;
unsigned int D_80121A9C = 0x000000C8;
unsigned int D_80121AA0 = 0x00000000;
