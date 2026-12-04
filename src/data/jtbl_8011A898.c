/* jtbl_8011A898: MAIN .data 0x8011A898, 60 bytes: table of 15 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_800F529C[];
extern char L_800F52B4[];
extern char L_800F5394[];
extern char L_800F55C4[];
extern char L_800F5800[];
extern char L_800F5A80[];
extern char L_800F5AA4[];
extern char L_800F5AB8[];
extern char L_800F5AF8[];
extern char L_800F5B40[];
extern char L_800F5B70[];
extern char L_800F5B94[];
extern char L_800F5E44[];
extern char L_800F60A4[];
extern char L_800F61F4[];

unsigned int jtbl_8011A898[15] = {
    (unsigned int)L_800F5B70, (unsigned int)L_800F5B94, (unsigned int)L_800F5394, (unsigned int)L_800F5A80,
    (unsigned int)L_800F5AB8, (unsigned int)L_800F5AF8, (unsigned int)L_800F5800, (unsigned int)L_800F55C4,
    (unsigned int)L_800F5E44, (unsigned int)L_800F5AA4, (unsigned int)L_800F52B4, (unsigned int)L_800F5B40,
    (unsigned int)L_800F60A4, (unsigned int)L_800F529C, (unsigned int)L_800F61F4,
};
