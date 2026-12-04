/* jtbl_8011FB34: MAIN .data 0x8011FB34, 12 bytes: table of 3 code addresses
 * (switch jump table or function-pointer table; the owning routine is not matched yet).
 * Placeholder names: L_<address> for code labels, matched function names where known. */

extern char L_800F7AAC[];
extern char L_800F7D54[];
extern char L_800F7E9C[];

unsigned int jtbl_8011FB34[3] = {
    (unsigned int)L_800F7D54, (unsigned int)L_800F7AAC, (unsigned int)L_800F7E9C,
};
