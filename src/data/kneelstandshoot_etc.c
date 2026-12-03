/* Initialized MAIN data reproduced from the retail bytes (0x80117BF0-0x80117D54).
 * Object names from the SF2 prototype SYPHON.MAP; each object is byte-identical to its SF2
 * prototype counterpart. Extents run to the next prototype symbol and may include unnamed
 * static data. Element types are storage widths only; the original struct layouts are not
 * reconstructed yet. */

/* SF2 prototype 0x8010E210 */
unsigned int kneelStandShoot[13] = {
    0x00140001, 0x00060000, 0x00090001, 0x003F001E, 0x00000006, 0x00140002, 0x00060000, 0x00090001,
    0x003F001E, 0x00000006, 0x00000000, 0x00060000, 0x00000000,
};

/* SF2 prototype 0x8010E244 */
unsigned int kneelRollShootRoll[20] = {
    0x00140001, 0x00060000, 0x00090001, 0x00000002, 0x00000006, 0x7FFE0003, 0x00070000, 0x00090001,
    0x003F0028, 0x00000006, 0x7FFE0004, 0x00070000, 0x00100001, 0x00007FFE, 0x00000007, 0x001E0009,
    0x0006003F, 0x00000000, 0x00000000, 0x00000006,
};

/* SF2 prototype 0x8010E294 */
unsigned int strafeOutStrafeBack[13] = {
    0x7FFE0005, 0x00060000, 0x00090000, 0x003F0028, 0x00000006, 0x7FFE0006, 0x00060000, 0x00090000,
    0x003F001E, 0x00000006, 0x00000000, 0x00060000, 0x00000000,
};

/* SF2 prototype 0x8010E2C8 */
unsigned int goToSafePointAndBack[10] = {
    0x7FFE0007, 0x00060000, 0x00090000, 0x003F003C, 0x00000006, 0x7FFE0008, 0x00060000, 0x00000000,
    0x00000000, 0x00000006,
};

/* SF2 prototype 0x8010E2F0 */
unsigned int look[5] = {
    0x0078000B, 0x0006001F, 0x00000000, 0x00000000, 0x00000006,
};

/* SF2 prototype 0x8010E304 */
unsigned int openDoor[10] = {
    0x00140002, 0x00060000, 0x000D0001, 0x00000014, 0x00010006, 0x0001000E, 0x00060000, 0x00000001,
    0x00000000, 0x00000006,
};

/* SF2 prototype 0x8010E32C */
unsigned int flipSwitch[8] = {
    0x00140002, 0x00060000, 0x000C0001, 0x00000014, 0x00010006, 0x00000000, 0x00060000, 0x00000000,
};

/* SF2 prototype 0x8010E36C */
unsigned int grenade[10] = {
    0x00050011, 0x00060000, 0x000A0001, 0x00007FFF, 0x00010006, 0x00050011, 0x00060000, 0x00000001,
    0x00000000, 0x00000006,
};
