/* jtbl_8010E808: MAIN .rdata 0x8010E808, 20 bytes: table of 5 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_800F889C[];
extern char L_800F88A8[];
extern char L_800F88B4[];
extern char L_800F88C0[];
extern char L_800F88CC[];

const unsigned int jtbl_8010E808[5] = {
    (unsigned int)L_800F889C, (unsigned int)L_800F88A8, (unsigned int)L_800F88B4, (unsigned int)L_800F88C0,
    (unsigned int)L_800F88CC,
};
