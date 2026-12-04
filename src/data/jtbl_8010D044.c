/* jtbl_8010D044: MAIN .rdata 0x8010D044, 36 bytes: table of 9 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_80049D20[];
extern char L_80049DEC[];
extern char L_80049EB8[];
extern char L_80049ED0[];
extern char L_80049ED8[];
extern char L_80049EF0[];
extern char L_80049F08[];

const unsigned int jtbl_8010D044[9] = {
    (unsigned int)L_80049EF0, (unsigned int)L_80049DEC, (unsigned int)L_80049D20, (unsigned int)L_80049EB8,
    (unsigned int)L_80049EF0, (unsigned int)L_80049EB8, (unsigned int)L_80049ED0, (unsigned int)L_80049ED8,
    (unsigned int)L_80049F08,
};
