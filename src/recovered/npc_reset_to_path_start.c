#include "sf3/recovered.h"
void NPCResetToPathStart(uint8_t *gobj)
{
    typedef struct {
        uint32_t w00;
        uint32_t w04;
        uint32_t w08;
        unsigned int path : 4;
        unsigned int mode : 2;
        unsigned int f6 : 2;
        unsigned int f8 : 4;
        unsigned int f12 : 1;
        unsigned int f13 : 1;
        unsigned int f14 : 1;
        int16_t h0e;
        int16_t h10;
        uint8_t b12;
        uint8_t start;
        uint8_t b14;
        uint8_t b15;
        uint8_t b16;
        uint8_t b17;
    } SfNgNpc;
    typedef struct {
        uint8_t pad00[0x18];
        int32_t x;
        int32_t y;
        int32_t z;
        uint16_t flags;
        uint8_t pad26[4];
        uint8_t type;
        uint8_t pad2b[0x1F];
        int16_t h4a;
    } SfNgRecord;
    typedef struct { int16_t x; int16_t y; int16_t z; uint16_t flags; } SfNgPath;
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfNgVec;
    extern SfNgRecord *sfNgObjects __asm__("gameObjectsInfo");
    extern SfNgPath *pathInfo;
    extern uint8_t *sfNgPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfNgPlayer2 __asm__("sf_gPlayer2Info");
    extern uint32_t D_8012F630[];
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, SfNgPath **second);
    extern void PlayerCASInit(uint8_t *gobj, int32_t mode);
    extern void EGSFrameUpdateHierarchy(void *frame);
    SfNgNpc *npc;
    SfNgVec pos;
    int32_t start;
    register int32_t st __asm__("$4");
    int16_t flag;
    register int32_t nf __asm__("$2");
    SfNgPath *p;
    register uint16_t fl __asm__("$3");
    uint32_t *pp;
    uint8_t *frame;

    npc = *(SfNgNpc **)(gobj + 0x1C);
    gobj[0x26] = 2;
    npc->w00 = 0;
    npc->w04 = 0;
    npc->f8 = 15;
    npc->b12 = 255;
    npc->b14 = 255;
    npc->b15 = 255;
    npc->f6 = 0;
    npc->h0e = 2400;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &start, &pathInfo);
    if (pathInfo == 0) {
        start = 99;
    } else if (start < 0) {
        start = 2;
    } else if (start >= 99) {
        start = 98;
    }
    npc->mode = 0;
    st = start;
    npc->b16 = 0;
    npc->b17 = 0;
    npc->h10 = -1;
    npc->w08 = 0;
    npc->start = st;
    npc->f12 = 0;
    npc->f13 = 0;
    fl = sfNgObjects[*(int16_t *)(gobj + 2)].flags;
    if (fl & 0x80) {
        npc->w00 |= 1;
    } else if ((fl & 0x3F) == 0x17) {
        nf = (fl & 0xFFC0) | 9;
        sfNgObjects[*(int16_t *)(gobj + 2)].flags = nf;
        npc->mode = 2;
        npc->w04 |= 0x400;
        npc->w00 |= 0x20000;
        npc->w04 |= 0x8000000;
        npc->w04 |= 0x20000;
    }
    flag = 0;
    if (gobj == sfNgPlayer1 || gobj == sfNgPlayer2
        || (sfNgObjects[*(int16_t *)(gobj + 2)].type != 0x41 && (sfNgObjects[*(int16_t *)(gobj + 2)].flags & 0x4000)))
        flag = 1;
    if (flag)
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 6) = 1000;
    NPCUninitSlot((SfNpcSlot *)gobj);
    p = pathInfo;
    *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x1C) + 0xA) = 0;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    sfNgObjects[*(int16_t *)(gobj + 2)].x = pos.x;
    sfNgObjects[*(int16_t *)(gobj + 2)].y = -pos.y;
    sfNgObjects[*(int16_t *)(gobj + 2)].z = pos.z;
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC);
    pp = (uint32_t *)&pos;
    if (*(int32_t *)(frame + 0x20) == 0) {
        *(int32_t *)(frame + 0x14) = pos.x;
        *(int32_t *)(frame + 0x18) = -pos.y;
        *(int32_t *)(frame + 0x1C) = pos.z;
    } else {
        EGSFrameSetPosition((SfFrame *)frame, 0, pp);
    }
    EGSFrameUpdateHierarchy(*(void **)(*(uint8_t **)(gobj + 8) + 0xC));
    npc->path = (pathInfo->flags & 0xF0) >> 4;
    *(uint8_t *)(*(uint8_t **)(gobj + 8) + 0xB) &= 0xDF;
    if (sfNgObjects[*(int16_t *)(gobj + 2)].flags >> 15)
        gobj[0x27] |= 2;
    PlayerCASInit(gobj, (D_8012F630[(sfNgObjects[*(int16_t *)(gobj + 2)].flags & 0x3F) * 9] >> 27) & 7);
    npc->f14 = 0;
    fl = sfNgObjects[*(int16_t *)(gobj + 2)].type;
    {
    register int32_t special __asm__("$2") = (uint32_t)(fl - 2) < 2;
    __asm__ ("" : "=r"(special), "=r"(fl) : "0"(special), "1"(fl));
    if (special) {
        if ((uint8_t)fl == 3)
            npc->f14 = 1;
        {
            register uint32_t mask __asm__("$2") = ~48u;
            register uint32_t modeWord __asm__("$4");
            register uint32_t moveFlags __asm__("$2");
            register uint32_t one __asm__("$3");
            __asm__ ("" : "=r"(mask) : "0"(mask));
            modeWord = *(uint32_t *)((uint8_t *)npc + 12);
            __asm__ ("" : "=r"(modeWord) : "0"(modeWord));
            one = 0x10000;
            __asm__ ("" : "=r"(modeWord), "=r"(one) : "0"(modeWord), "1"(one));
            modeWord &= mask;
            __asm__ ("" : "=r"(modeWord) : "0"(modeWord));
            moveFlags = npc->w04;
            __asm__ ("" : "=r"(moveFlags) : "0"(moveFlags));
            *(uint32_t *)((uint8_t *)npc + 12) = modeWord | 32;
            __asm__ ("" : "=r"(moveFlags) : "0"(moveFlags) : "memory");
            npc->w04 = moveFlags | one;
        }
        gobj[0x27] |= 0x10;
    } else {
        npc->w04 &= ~0x10000;
        npc->mode = (sfNgObjects[*(int16_t *)(gobj + 2)].flags >> 12) & 3;
        if (npc->mode >= 3)
            npc->mode = 2;
    }
    }
    if (sfNgObjects[*(int16_t *)(gobj + 2)].h4a == 15) {
        *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) = 0x7FFF;
        npc->w04 |= 0x400000;
    }
    gobj[0] = 0;
    gobj[1] = 0;
    *(int32_t *)(gobj + 4) = 0;
}
