#include "sf3/recovered.h"

/* iTextGetButton: SYPHON.MAP name. Ported to SF3 from the matched SF2 source (claude/sf2-main-b, SF2 0x800A8C24); symbols relocated to SF3 addresses. */

int iTextGetButton(uint8_t *token, void *sprite_)
{
    typedef struct SfTextCharSprite {
        uint8_t pad[12];
        uint8_t u;
        uint8_t v;
        uint8_t w;
        uint8_t h;
    } SfTextCharSprite;
    extern uint8_t mButtonCoords[][3];
    extern uint8_t mPercentCoords[4];
    extern uint8_t mButtonDCoords[4];
    extern uint8_t mButtonUCoords[4];
    extern uint8_t mButtonRLCoords[4];
#define sprite ((SfTextCharSprite *)sprite_)
    uint8_t *uv = 0;

    switch (token[0]) {
    case 'd':
        uv = mButtonDCoords;
        break;
    case 'u':
        uv = mButtonUCoords;
        break;
    case 'c':
    case 'o':
        uv = mButtonCoords[5];
        break;
    case 's':
        switch (token[1]) {
        case 'q':
            uv = mButtonCoords[7];
            break;
        case 'e':
            uv = mButtonCoords[8];
            break;
        case 't':
            uv = mButtonCoords[11];
            break;
        }
        break;
    case 'x':
        uv = mButtonCoords[6];
        break;
    case 't':
        uv = mButtonCoords[4];
        break;
    case 'l':
        switch (token[1]) {
        case '1':
            uv = mButtonCoords[2];
            break;
        case '2':
            uv = mButtonCoords[0];
            break;
        }
        break;
    case 'r':
        switch (token[1]) {
        case '1':
            uv = mButtonCoords[3];
            break;
        case '2':
            uv = mButtonCoords[1];
            break;
        case 'l':
            uv = mButtonRLCoords;
            break;
        }
        break;
    case '%':
        uv = mPercentCoords;
        break;
    }
    if (uv) {
        uint8_t w = uv[2];
        uint8_t u = uv[0];
        uint8_t v = uv[1];
        sprite->h = 8;
        sprite->w = w;
        sprite->u = u;
        sprite->v = v;
        return w + 2;
    }
    return 0;
#undef sprite
}
