/* jtbl_8010EE90: MAIN .rdata 0x8010EE90, 28 bytes: table of 7 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_80108BDC[];
extern char L_80108BE4[];
extern char L_80108BEC[];
extern char L_80108BF4[];
extern char L_80108BFC[];
extern char L_80108C04[];
extern char L_80108C0C[];

const unsigned int jtbl_8010EE90[7] = {
    (unsigned int)L_80108BDC, (unsigned int)L_80108BE4, (unsigned int)L_80108BEC, (unsigned int)L_80108BF4,
    (unsigned int)L_80108BFC, (unsigned int)L_80108C04, (unsigned int)L_80108C0C,
};
