/* jtbl_8010D318: MAIN .rdata 0x8010D318, 20 bytes: table of 5 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_8005DB84[];
extern char L_8005DBA0[];
extern char L_8005DBBC[];
extern char L_8005DC34[];

const unsigned int jtbl_8010D318[5] = {
    (unsigned int)L_8005DC34, (unsigned int)L_8005DC34, (unsigned int)L_8005DB84, (unsigned int)L_8005DBA0,
    (unsigned int)L_8005DBBC,
};
