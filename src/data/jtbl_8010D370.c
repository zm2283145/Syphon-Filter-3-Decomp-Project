/* jtbl_8010D370: MAIN .rdata 0x8010D370, 100 bytes: table of 25 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_800620B8[];
extern char L_8006211C[];
extern char L_80062194[];
extern char L_800621F4[];

const unsigned int jtbl_8010D370[25] = {
    (unsigned int)L_800621F4, (unsigned int)L_800621F4, (unsigned int)L_80062194, (unsigned int)L_80062194,
    (unsigned int)L_8006211C, (unsigned int)L_8006211C, (unsigned int)L_8006211C, (unsigned int)L_8006211C,
    (unsigned int)L_8006211C, (unsigned int)L_8006211C, (unsigned int)L_8006211C, (unsigned int)L_8006211C,
    (unsigned int)L_8006211C, (unsigned int)L_8006211C, (unsigned int)L_8006211C, (unsigned int)L_8006211C,
    (unsigned int)L_8006211C, (unsigned int)L_8006211C, (unsigned int)L_8006211C, (unsigned int)L_8006211C,
    (unsigned int)L_800620B8, (unsigned int)L_800620B8, (unsigned int)L_800620B8, (unsigned int)L_800620B8,
    (unsigned int)L_800620B8,
};
