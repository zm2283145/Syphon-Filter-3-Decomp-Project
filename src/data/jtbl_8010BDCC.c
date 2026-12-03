/* jtbl_8010BDCC: MAIN .rdata 0x8010BDCC, 64 bytes: table of 16 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_8002C490[];
extern char L_8002C504[];
extern char L_8002C514[];
extern char L_8002C5B0[];
extern char L_8002C6A4[];
extern char L_8002C6D0[];

const unsigned int jtbl_8010BDCC[16] = {
    (unsigned int)L_8002C490, (unsigned int)L_8002C6D0, (unsigned int)L_8002C6D0, (unsigned int)L_8002C504,
    (unsigned int)L_8002C5B0, (unsigned int)L_8002C6D0, (unsigned int)L_8002C6D0, (unsigned int)L_8002C6A4,
    (unsigned int)L_8002C6D0, (unsigned int)L_8002C6D0, (unsigned int)L_8002C6D0, (unsigned int)L_8002C514,
    (unsigned int)L_8002C514, (unsigned int)L_8002C6D0, (unsigned int)L_8002C6D0, (unsigned int)L_8002C6D0,
};
