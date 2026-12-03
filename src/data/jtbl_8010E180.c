/* jtbl_8010E180: MAIN .rdata 0x8010E180, 28 bytes: table of 7 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_800B2BCC[];
extern char L_800B2BDC[];
extern char L_800B2C0C[];
extern char L_800B2C64[];
extern char L_800B2CC8[];
extern char L_800B2DF8[];

const unsigned int jtbl_8010E180[7] = {
    (unsigned int)L_800B2BCC, (unsigned int)L_800B2DF8, (unsigned int)L_800B2DF8, (unsigned int)L_800B2CC8,
    (unsigned int)L_800B2C0C, (unsigned int)L_800B2C64, (unsigned int)L_800B2BDC,
};
