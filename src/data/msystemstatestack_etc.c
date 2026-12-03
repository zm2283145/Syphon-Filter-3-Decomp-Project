/* MAIN data 0x8010F304-0x8010F630 (812 bytes): SF3 counterparts of the SF2 prototype objects
 * mSystemStateStack, tcOverlay, sysTable, gameSysTable and gLevelNames (SYPHON.MAP
 * 0x80105D20-0x80106054), in the same order, 8 bytes later than the prototype offsets (the
 * extra gDispatchFunctions entries). Starts agree with the addresses the matched SF3 code uses
 * (mSystemStateStack 0x8010F304, sysTable 0x8010F33C, gameSysTable 0x8010F354, level-name table
 * 0x8010F594). Values are SF3's: gameSysTable is 48 {id, frame function, ?} entries and
 * gLevelNames 39 pointers to SF3 level-name strings (the prototype had 41). Pointer targets are
 * named after matched symbols where known, otherwise by address. Storage widths only. */

extern char D_8010BE5C[];
extern char D_80121C14[];
extern char D_80121C1C[];
extern char D_80121C24[];
extern char D_80121C2C[];
extern char D_80121C34[];
extern char D_80121C3C[];
extern char D_80121C44[];
extern char D_80121C4C[];
extern char D_80121C54[];
extern char D_80121C5C[];
extern char D_80121C64[];
extern char D_80121C6C[];
extern char D_80121C74[];
extern char D_80121C7C[];
extern char D_80121C84[];
extern char D_80121C8C[];
extern char D_80121C94[];
extern char D_80121C9C[];
extern char D_80121CA4[];
extern char D_80121CAC[];
extern char D_80121CB4[];
extern char D_80121CBC[];
extern char D_80121CC4[];
extern char D_80121CCC[];
extern char D_80121CD4[];
extern char D_80121CDC[];
extern char D_80121CE4[];
extern char D_80121CEC[];
extern char D_80121CF4[];
extern char D_80121CFC[];
extern char D_80121D04[];
extern char D_80121D0C[];
extern char D_80121D14[];
extern char D_80121D1C[];
extern char D_80121D2C[];
extern char D_80121D34[];
extern char D_80121D3C[];
extern char D_80169290[];
extern char GameSysFrameInit[];
extern char MenuCallee_800AA6AC[];
extern char Sf3InitObjectTableRole[];
extern char SysScriptEvent[];
extern char func_8002D2D4[];
extern char func_8002D3F4[];
extern char func_800791AC[];

/* SF2 prototype 0x80105D20 */
unsigned int mSystemStateStack[10] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
/* SF2 prototype 0x80105D48 */
unsigned int tcOverlay[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
/* SF2 prototype 0x80105D58 */
unsigned int sysTable[6] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000001, (unsigned int)SysScriptEvent, 0x00000000,
};
/* SF2 prototype 0x80105D70 */
unsigned int gameSysTable[144] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000001, (unsigned int)D_80169290, 0x00000000,
    0x00000002, 0x00000000, 0x00000000, 0x00000003, (unsigned int)GameSysFrameInit, 0x00000000,
    0x00000004, 0x00000000, 0x00000000, 0x00000005, 0x00000000, 0x00000000,
    0x00000006, 0x00000000, 0x00000000, 0x00000007, 0x00000000, 0x00000000,
    0x00000008, 0x00000000, 0x00000000, 0x00000009, 0x00000000, 0x00000000,
    0x0000000A, 0x00000000, 0x00000000, 0x0000000B, 0x00000000, 0x00000000,
    0x0000000C, 0x00000000, 0x00000000, 0x0000000D, 0x00000000, 0x00000000,
    0x0000000E, (unsigned int)func_800791AC, 0x00000000, 0x0000000F, (unsigned int)func_8002D2D4, 0x00000000,
    0x00000010, 0x00000000, 0x00000000, 0x00000011, 0x00000000, 0x00000000,
    0x00000012, 0x00000000, 0x00000000, 0x00000013, 0x00000000, 0x00000000,
    0x00000014, 0x00000000, 0x00000000, 0x00000015, 0x00000000, 0x00000000,
    0x00000016, 0x00000000, 0x00000000, 0x00000017, 0x00000000, 0x00000000,
    0x00000018, 0x00000000, 0x00000000, 0x00000019, 0x00000000, 0x00000000,
    0x0000001A, 0x00000000, 0x00000000, 0x0000001B, 0x00000000, 0x00000000,
    0x0000001C, 0x00000000, 0x00000000, 0x0000001D, (unsigned int)MenuCallee_800AA6AC, 0x00000000,
    0x0000001E, 0x00000000, 0x00000000, 0x0000001F, (unsigned int)func_8002D3F4, 0x00000000,
    0x00000020, 0x00000000, 0x00000000, 0x00000021, 0x00000000, 0x00000000,
    0x00000022, 0x00000000, 0x00000000, 0x00000023, 0x00000000, 0x00000000,
    0x00000024, 0x00000000, 0x00000000, 0x00000025, 0x00000000, 0x00000000,
    0x00000026, 0x00000000, 0x00000000, 0x00000027, 0x00000000, 0x00000000,
    0x00000028, 0x00000000, 0x00000000, 0x00000029, 0x00000000, 0x00000000,
    0x0000002A, 0x00000000, 0x00000000, 0x0000002B, 0x00000000, 0x00000000,
    0x0000002C, 0x00000000, 0x00000000, 0x0000002D, 0x00000000, 0x00000000,
    0x0000002E, 0x00000000, 0x00000000, 0x0000002F, 0x00000000, 0x00000000,
};
/* SF2 prototype 0x80105FB0 */
unsigned int gLevelNames[39] = {
    (unsigned int)D_80121D3C, (unsigned int)D_80121D34, (unsigned int)D_80121D2C, (unsigned int)Sf3InitObjectTableRole, (unsigned int)D_80121D1C, (unsigned int)D_80121D14,
    (unsigned int)D_80121D0C, (unsigned int)D_80121D04, (unsigned int)D_80121CFC, (unsigned int)D_80121CF4, (unsigned int)D_80121CEC, (unsigned int)D_80121CE4,
    (unsigned int)D_80121CDC, (unsigned int)D_80121CD4, (unsigned int)D_8010BE5C, (unsigned int)D_80121CCC, (unsigned int)D_80121CC4, (unsigned int)D_80121CBC,
    (unsigned int)D_80121CB4, (unsigned int)D_80121CAC, (unsigned int)D_80121CA4, (unsigned int)D_80121C9C, (unsigned int)D_80121C94, (unsigned int)D_80121C8C,
    (unsigned int)D_80121C84, (unsigned int)D_80121C7C, (unsigned int)D_80121C74, (unsigned int)D_80121C6C, (unsigned int)D_80121C64, (unsigned int)D_80121C5C,
    (unsigned int)D_80121C54, (unsigned int)D_80121C4C, (unsigned int)D_80121C44, (unsigned int)D_80121C3C, (unsigned int)D_80121C34, (unsigned int)D_80121C2C,
    (unsigned int)D_80121C24, (unsigned int)D_80121C1C, (unsigned int)D_80121C14,
};
