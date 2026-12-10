#include <stdint.h>

/* SF3 retail BIN/MENU.OVL +0x4E18 (916 bytes): MenuFunction_04E18. Placeholder offset name. Builds the
 * cheat/extras menu entry list from gCheatModeFlags: fixed entries per flag, two concatenated caption strings
 * (trailing separator trimmed) and the hard-difficulty entries, then stores the entry count. */
void MenuFunction_04E18(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    extern uint32_t gCheatModeFlags;
    extern Ent D_8014FC88[];
    extern int32_t D_8014F9A4;
    extern char D_8014FE78[];
    extern char D_8014FF18[];
    extern uint8_t gDifficultyHard;
    extern uint8_t D_80146C34[];
    extern uint8_t gStringTable[];
    extern uint8_t D_8014FB90[];
    extern uint8_t D_8014FB94[];
    extern uint8_t D_8014FB98[];
    extern uint8_t D_801500E0[];
    extern uint8_t D_801500E4[];
    extern uint8_t D_801500E8[];
    extern uint8_t D_801500EC[];
    extern uint8_t D_801500FC[];
    extern char *D_80150100;
    extern char *D_80150104;
    extern char *D_80150108;
    extern char *D_8015010C;
    extern char *D_80150110;
    extern char *D_80150114;
    extern char *D_80150118;
    extern char *D_8015011C;
    extern char *D_80150120;
    extern char *D_80150124;
    extern uint8_t D_80150128[];
    extern char *strcat(char *dst, const char *src);
    extern uint32_t strlen(const char *s);
    Ent *e = D_8014FC88;

    if (gCheatModeFlags & 1) {
        e->a = 3;
        e->b = D_801500E0;
        e++;
    }
    if (gCheatModeFlags & 2) {
        e->a = 0;
        e->b = D_801500E4;
        e++;
    }
    if (gCheatModeFlags & 4) {
        e->a = 0;
        e->b = D_801500E8;
        e++;
    }
    if (gCheatModeFlags & 0x8000) {
        e->a = 0;
        e->b = D_801500EC;
        e++;
        e->a = 1;
        e->b = D_8014FB90;
        e++;
    }
    D_8014FE78[0] = 0;
    if (gCheatModeFlags & 0x20)
        strcat(D_8014FE78, D_80150100);
    if (gCheatModeFlags & 0x40)
        strcat(D_8014FE78, D_80150104);
    if (gCheatModeFlags & 0x80)
        strcat(D_8014FE78, D_80150108);
    if (gCheatModeFlags & 0x100)
        strcat(D_8014FE78, D_8015010C);
    if (gCheatModeFlags & 0x200)
        strcat(D_8014FE78, D_80150110);
    if (D_8014FE78[0]) {
        e->a = 0;
        e->b = D_801500FC;
        e++;
        e->a = 1;
        D_8014FE78[strlen(D_8014FE78) - 2] = 0;
        e->b = D_8014FB94;
        e++;
    }
    D_8014FF18[0] = 0;
    if (gCheatModeFlags & 0x400)
        strcat(D_8014FF18, D_80150114);
    if (gCheatModeFlags & 0x800)
        strcat(D_8014FF18, D_80150118);
    if (gCheatModeFlags & 0x1000)
        strcat(D_8014FF18, D_8015011C);
    if (gCheatModeFlags & 0x2000)
        strcat(D_8014FF18, D_80150120);
    if (gCheatModeFlags & 0x4000)
        strcat(D_8014FF18, D_80150124);
    if (D_8014FF18[0]) {
        e->a = 0;
        e->b = D_80150128;
        e++;
        e->a = 1;
        D_8014FF18[strlen(D_8014FF18) - 2] = 0;
        e->b = D_8014FB98;
        e++;
    }
    if (gDifficultyHard) {
        e->a = 0;
        e->b = D_80146C34;
        e++;
        e->a = 0;
        e->b = gStringTable;
        e++;
    }
    D_8014F9A4 = e - D_8014FC88;
}
