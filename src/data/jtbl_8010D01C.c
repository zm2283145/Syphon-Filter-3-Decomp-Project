/* jtbl_8010D01C: MAIN .rdata 0x8010D01C, 36 bytes: table of 9 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_800497A4[];
extern char L_800497D8[];
extern char L_80049838[];
extern char L_80049864[];
extern char L_80049A4C[];
extern char L_80049A64[];

const unsigned int jtbl_8010D01C[9] = {
    (unsigned int)L_80049A4C, (unsigned int)L_800497D8, (unsigned int)L_800497A4, (unsigned int)L_80049838,
    (unsigned int)L_80049A4C, (unsigned int)L_80049838, (unsigned int)L_80049864, (unsigned int)L_80049864,
    (unsigned int)L_80049A64,
};
