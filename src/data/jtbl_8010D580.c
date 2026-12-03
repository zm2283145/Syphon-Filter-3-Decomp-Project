/* jtbl_8010D580: MAIN .rdata 0x8010D580, 36 bytes: table of 9 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_8008035C[];
extern char L_800803EC[];
extern char L_80080414[];
extern char L_8008045C[];
extern char L_80080510[];
extern char L_80080624[];
extern char L_80080634[];
extern char L_80080644[];
extern char L_80080740[];

const unsigned int jtbl_8010D580[9] = {
    (unsigned int)L_8008035C, (unsigned int)L_800803EC, (unsigned int)L_80080510, (unsigned int)L_80080624,
    (unsigned int)L_80080634, (unsigned int)L_80080740, (unsigned int)L_80080414, (unsigned int)L_8008045C,
    (unsigned int)L_80080644,
};
