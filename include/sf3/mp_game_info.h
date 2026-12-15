#ifndef SF3_MP_GAME_INFO_H
#define SF3_MP_GAME_INFO_H

#include <stdint.h>

typedef struct { char s[5]; } SfMpName;
typedef struct {
    SfMpName name;
    uint8_t pad05[3];
    uint32_t flags0 : 8;
    uint32_t flags8 : 1;
    uint32_t options : 3;
    uint32_t flags12 : 4;
    uint32_t value : 8;
    uint32_t flags24 : 8;
    uint8_t rest[56];
} SfMpPlayer;
typedef struct {
    SfMpPlayer player[2];
    uint8_t a;
    uint8_t b;
    uint8_t pad[2];
    uint8_t flags;
    uint8_t pad2[3];
    uint8_t choices[10][5];
    uint8_t tail[2];
} SfMpGameInfo;

extern SfMpGameInfo gMpGameInfo;
#endif
