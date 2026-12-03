/* jtbl_8010C134: MAIN .rdata 0x8010C134, 60 bytes: table of 15 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_8003270C[];
extern char L_8003271C[];
extern char L_80032734[];
extern char L_8003278C[];
extern char L_800328E8[];
extern char L_80032A2C[];

const unsigned int jtbl_8010C134[15] = {
    (unsigned int)L_80032734, (unsigned int)L_80032A2C, (unsigned int)L_8003270C, (unsigned int)L_8003271C,
    (unsigned int)L_80032734, (unsigned int)L_8003278C, (unsigned int)L_8003278C, (unsigned int)L_8003278C,
    (unsigned int)L_8003278C, (unsigned int)L_800328E8, (unsigned int)L_8003271C, (unsigned int)L_8003270C,
    (unsigned int)L_800328E8, (unsigned int)L_800328E8, (unsigned int)L_80032734,
};
