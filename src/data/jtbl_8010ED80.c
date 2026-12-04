/* jtbl_8010ED80: MAIN .rdata 0x8010ED80, 20 bytes: table of 5 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_80105E54[];
extern char L_80105F54[];
extern char L_80105FA0[];
extern char L_80106020[];
extern char L_801060A0[];

const unsigned int jtbl_8010ED80[5] = {
    (unsigned int)L_80105FA0, (unsigned int)L_80105F54, (unsigned int)L_80105E54, (unsigned int)L_80106020,
    (unsigned int)L_801060A0,
};
