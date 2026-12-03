/* jtbl_8010CD60: MAIN .rdata 0x8010CD60, 68 bytes: table of 17 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_8003D9D8[];
extern char L_8003D9F0[];
extern char L_8003DA54[];
extern char L_8003DA9C[];
extern char L_8003DAEC[];
extern char L_8003DB04[];
extern char L_8003DB4C[];
extern char L_8003DB64[];

const unsigned int jtbl_8010CD60[17] = {
    (unsigned int)L_8003D9D8, (unsigned int)L_8003D9F0, (unsigned int)L_8003DA54, (unsigned int)L_8003DA9C,
    (unsigned int)L_8003DAEC, (unsigned int)L_8003DB64, (unsigned int)L_8003DB64, (unsigned int)L_8003DB64,
    (unsigned int)L_8003DB64, (unsigned int)L_8003DB64, (unsigned int)L_8003DB64, (unsigned int)L_8003DB64,
    (unsigned int)L_8003DB64, (unsigned int)L_8003DB64, (unsigned int)L_8003DB64, (unsigned int)L_8003DB04,
    (unsigned int)L_8003DB4C,
};
