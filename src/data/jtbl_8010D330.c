/* jtbl_8010D330: MAIN .rdata 0x8010D330, 60 bytes: table of 15 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_8005DD64[];
extern char L_8005DD74[];
extern char L_8005DD84[];
extern char L_8005DD8C[];

const unsigned int jtbl_8010D330[15] = {
    (unsigned int)L_8005DD8C, (unsigned int)L_8005DD8C, (unsigned int)L_8005DD8C, (unsigned int)L_8005DD8C,
    (unsigned int)L_8005DD64, (unsigned int)L_8005DD74, (unsigned int)L_8005DD84, (unsigned int)L_8005DD8C,
    (unsigned int)L_8005DD8C, (unsigned int)L_8005DD8C, (unsigned int)L_8005DD8C, (unsigned int)L_8005DD8C,
    (unsigned int)L_8005DD8C, (unsigned int)L_8005DD8C, (unsigned int)L_8005DD8C,
};
