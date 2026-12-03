/* jtbl_8010D4DC: MAIN .rdata 0x8010D4DC, 20 bytes: table of 5 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_80068ABC[];
extern char L_80068AE4[];
extern char L_80068B2C[];
extern char L_80068B74[];
extern char L_80068BC0[];

const unsigned int jtbl_8010D4DC[5] = {
    (unsigned int)L_80068ABC, (unsigned int)L_80068AE4, (unsigned int)L_80068B2C, (unsigned int)L_80068B74,
    (unsigned int)L_80068BC0,
};
