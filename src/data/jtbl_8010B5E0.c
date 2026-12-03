/* jtbl_8010B5E0: MAIN .rdata 0x8010B5E0, 20 bytes: table of 5 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_80022C08[];
extern char L_80022CA4[];
extern char L_80022CAC[];
extern char L_80022CC4[];

const unsigned int jtbl_8010B5E0[5] = {
    (unsigned int)L_80022C08, (unsigned int)L_80022C08, (unsigned int)L_80022CA4, (unsigned int)L_80022CAC,
    (unsigned int)L_80022CC4,
};
