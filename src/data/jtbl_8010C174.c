/* jtbl_8010C174: MAIN .rdata 0x8010C174, 20 bytes: table of 5 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_80037170[];
extern char L_800371E0[];
extern char L_80037200[];
extern char L_8003721C[];
extern char L_80037290[];

const unsigned int jtbl_8010C174[5] = {
    (unsigned int)L_80037170, (unsigned int)L_800371E0, (unsigned int)L_80037200, (unsigned int)L_8003721C,
    (unsigned int)L_80037290,
};
