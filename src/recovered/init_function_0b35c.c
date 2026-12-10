#include "sf2/recovered.h"

/* SF3 retail BIN/INIT.OVL +0xB35C (816 bytes): InitFunction_0B35C. Placeholder offset name; no SF1/SF2
 * name is attested. Per-player reset of the two gPlayerInfo records (0x594 bytes each): clears the record and
 * reinitialises its flag words and per-slot tables. Fresh C from the SF3 disassembly. */
typedef struct {
    uint8_t pad000[0x10];
    uint32_t flags10;
    int32_t f014;
    uint8_t pad018[0x1C];
    uint32_t flags34;
    uint8_t pad038[0xAC];
    int32_t f0E4;
    uint8_t pad0E8[0x130];
    uint8_t f218;
    uint8_t pad219[3];
    int32_t f21C;
    int32_t f220;
    int32_t f224;
    int16_t f228[4];
    int16_t f230;
    int16_t f232;
    uint8_t pad234[0x48];
    uint8_t f27C;
    uint8_t pad27D[0x12F];
    int32_t f3AC;
    uint8_t f3B0;
    uint8_t f3B1;
    uint8_t pad3B2[2];
    int32_t f3B4;
    int16_t f3B8[8];
    int16_t f3C8[8];
    int32_t f3D8;
    int32_t f3DC[8];
    int16_t f3FC[8];
    int16_t f40C[8];
    int16_t f41C[8];
    int16_t f42C[8];
    int32_t f43C;
    int16_t f440[10];
    int16_t f454[10];
    uint8_t f468[10];
    uint8_t f472[10];
    uint8_t f47C[10];
    uint8_t pad486[2];
    int32_t f488[41];
    uint8_t f52C[41];
    uint8_t pad555[3];
    int32_t f558;
    uint8_t f55C;
    uint8_t pad55D[3];
    int16_t f560;
    int16_t f562;
    uint8_t pad564[4];
    int32_t f568;
    int32_t f56C;
    int32_t f570;
    uint8_t pad574[0x10];
    int32_t f584;
    int32_t f588;
    int32_t f58C;
    int32_t f590;
} SfPlayerInfoInit;

void InitFunction_0B35C(void)
{
    extern SfPlayerInfoInit gPlayerInfo[2];
    extern void *memset();
    int32_t i, j;

    for (i = 0; i < 2; i++) {
        memset(&gPlayerInfo[i], 0, sizeof(SfPlayerInfoInit));
        gPlayerInfo[i].f014 = -1;
        gPlayerInfo[i].f0E4 = 0;
        gPlayerInfo[i].f218 = 1;
        gPlayerInfo[i].f21C = 0;
        gPlayerInfo[i].f220 = 0;
        gPlayerInfo[i].f224 = 0;
        gPlayerInfo[i].f230 = -1;
        gPlayerInfo[i].f232 = -1;
        gPlayerInfo[i].f27C = 0;
        gPlayerInfo[i].f3AC = 0;
        gPlayerInfo[i].f3B0 = 1;
        gPlayerInfo[i].f3B1 = 1;
        gPlayerInfo[i].f568 = -1;
        gPlayerInfo[i].f56C = -1;
        gPlayerInfo[i].f570 = -1;
        gPlayerInfo[i].f584 = -1;
        gPlayerInfo[i].f588 = -1;
        gPlayerInfo[i].f58C = -1;
        gPlayerInfo[i].f590 = -1;
        gPlayerInfo[i].flags10 |= 4;
        gPlayerInfo[i].flags34 &= ~0x10000;
        for (j = 3; j >= 0; j--)
            gPlayerInfo[i].f228[j] = -1;
        gPlayerInfo[i].f3B4 = 0;
        gPlayerInfo[i].f3D8 = 0;
        for (j = 0; j < 8; j++) {
            gPlayerInfo[i].f3C8[j] = 0;
            gPlayerInfo[i].f3B8[j] = -1;
            gPlayerInfo[i].f3DC[j] = -1;
            gPlayerInfo[i].f42C[j] = -1;
            gPlayerInfo[i].f3FC[j] = -1;
            gPlayerInfo[i].f40C[j] = -1;
            gPlayerInfo[i].f41C[j] = -1;
        }
        gPlayerInfo[i].f43C = 0;
        for (j = 0; j < 10; j++) {
            gPlayerInfo[i].f440[j] = -1;
            gPlayerInfo[i].f472[j] = 0;
            gPlayerInfo[i].f468[j] = 0;
            gPlayerInfo[i].f454[j] = 0;
            gPlayerInfo[i].f47C[j] = 0;
        }
        for (j = 0; j < 41; j++) {
            gPlayerInfo[i].f488[j] = -1;
            gPlayerInfo[i].f52C[j] = 0;
        }
        gPlayerInfo[i].f558 = -1;
        gPlayerInfo[i].f55C = 0;
        gPlayerInfo[i].f560 = -1;
        gPlayerInfo[i].f562 = -1;
    }
}
