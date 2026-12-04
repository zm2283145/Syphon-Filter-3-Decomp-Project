/* jtbl_8010B7EC: MAIN .rdata 0x8010B7EC, 56 bytes: table of 14 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_8002A288[];
extern char L_8002A2C4[];
extern char L_8002A338[];
extern char L_8002A388[];
extern char L_8002A410[];
extern char L_8002A4A0[];
extern char L_8002A708[];
extern char L_8002A75C[];
extern char L_8002A7C0[];
extern char L_8002A7D8[];

const unsigned int jtbl_8010B7EC[14] = {
    (unsigned int)L_8002A2C4, (unsigned int)L_8002A7D8, (unsigned int)L_8002A7D8, (unsigned int)L_8002A288,
    (unsigned int)L_8002A388, (unsigned int)L_8002A2C4, (unsigned int)L_8002A7D8, (unsigned int)L_8002A410,
    (unsigned int)L_8002A4A0, (unsigned int)L_8002A708, (unsigned int)L_8002A75C, (unsigned int)L_8002A338,
    (unsigned int)L_8002A338, (unsigned int)L_8002A7C0,
};
