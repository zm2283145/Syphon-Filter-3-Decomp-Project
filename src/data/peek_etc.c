/* MAIN data 0x80117D54-0x80117DA8. Native references, not prototype
 * offsets, locate the four bone tables, direction vector and music table.
 * The peek group includes NPCDoAction's byte lookup at +0x20. */

/* SF2 prototype 0x8010E394 */
unsigned int peek[10] = {
    0x00280014, 0x0006001F, 0x00150000, 0x00007FFE, 0x00000006, 0x00000000,
    0x00060000, 0x00000000, 0xFFC3874B, 0x0D0E0C0B,
};
signed char mBoneHitTorso[4] __attribute__((section(".data"))) = {5, 6, 14, 13};
signed char mBoneHitRight[4] __attribute__((section(".data"))) = {5, 6, 3, 4};
signed char mBoneHitLeft[4] __attribute__((section(".data"))) = {11, 12, 9, 10};
signed char mBoneHitFrontBack[4] __attribute__((section(".data"))) = {14, 13, 0, 0};

/* SF2 prototype 0x8010E3C8 */
unsigned int xDir[4] = {
    0x00001000, 0x00000000, 0x00000000, 0x00000000,
};
/* SF2 prototype 0x8010E3D8 */
signed char mExciteLevelModTable[12] = {
    10, 6, 6, 6, 10, 0, 1, 25, 35, 75, 25, 0,
};
