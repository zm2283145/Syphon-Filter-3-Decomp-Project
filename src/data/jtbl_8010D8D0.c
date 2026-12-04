/* jtbl_8010D8D0: MAIN .rdata 0x8010D8D0, 64 bytes: table of 16 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_800A788C[];
extern char L_800A78D0[];
extern char L_800A7900[];
extern char L_800A7930[];
extern char L_800A7960[];
extern char L_800A7988[];
extern char L_800A79F8[];
extern char L_800A7A70[];
extern char L_800A7AA0[];
extern char L_800A7AD0[];
extern char L_800A7B00[];
extern char L_800A7B3C[];
extern char L_800A7D3C[];

const unsigned int jtbl_8010D8D0[16] = {
    (unsigned int)L_800A7900, (unsigned int)L_800A7930, (unsigned int)L_800A788C, (unsigned int)L_800A78D0,
    (unsigned int)L_800A7D3C, (unsigned int)L_800A7960, (unsigned int)L_800A7988, (unsigned int)L_800A788C,
    (unsigned int)L_800A7AA0, (unsigned int)L_800A7AD0, (unsigned int)L_800A79F8, (unsigned int)L_800A7A70,
    (unsigned int)L_800A7D3C, (unsigned int)L_800A7B00, (unsigned int)L_800A7B3C, (unsigned int)L_800A79F8,
};
