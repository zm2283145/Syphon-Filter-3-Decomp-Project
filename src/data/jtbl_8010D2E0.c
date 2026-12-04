/* jtbl_8010D2E0: MAIN .rdata 0x8010D2E0, 52 bytes: table of 13 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_8005B8B0[];
extern char L_8005B8B8[];
extern char L_8005B8CC[];
extern char L_8005BBF0[];
extern char L_8005BC4C[];
extern char L_8005BCC4[];
extern char L_8005BD58[];
extern char L_8005BDF8[];

const unsigned int jtbl_8010D2E0[13] = {
    (unsigned int)L_8005B8CC, (unsigned int)L_8005B8B0, (unsigned int)L_8005B8B0, (unsigned int)L_8005B8B0,
    (unsigned int)L_8005B8CC, (unsigned int)L_8005B8B8, (unsigned int)L_8005B8CC, (unsigned int)L_8005B8CC,
    (unsigned int)L_8005BDF8, (unsigned int)L_8005BBF0, (unsigned int)L_8005BC4C, (unsigned int)L_8005BCC4,
    (unsigned int)L_8005BD58,
};
