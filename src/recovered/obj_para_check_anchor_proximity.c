#include "sf3/recovered.h"

void SF3ObjParaCheckAnchorProximity(uint8_t *gobj, uint8_t *o, int32_t *out)
{
    typedef struct { int32_t x, y, z, pad; } ParaVec;
    extern uint8_t SF3ObjParaCheckRouteCondition(uint8_t *o, int32_t a, int32_t b);
    extern uint8_t SF3ObjParaAdvanceRoute(uint8_t *o, int32_t a, int32_t b);
    extern void SF3ObjParaCopyLinkVector(uint8_t *o, ParaVec *v);
    extern int32_t SF3ObjParaGetLinkField124(uint8_t *o);
    extern uint8_t SF3ObjParaMeetsLinkThreshold(uint8_t *o);
    ParaVec c;
    ParaVec s;
    ParaVec e;
    uint8_t *q;

    s = **(ParaVec **)(o + 0xC);
    SF3ObjParaAdvanceRoute(o, 2, 5);
    SF3ObjParaCopyLinkVector(o, &c);
    c.y += 0x180;
    if (SF3ObjParaCheckRouteCondition(o, 2, 5) && SF3ObjParaMeetsLinkThreshold(o)
        && (uint32_t)(s.x - c.x + 0x70) < 0xE1
        && (uint32_t)(s.y - c.y + 0x70) < 0xE1
        && (uint32_t)(s.z - c.z + 0x70) < 0xE1) {
        SysPostMessage(0x18, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), SF3ObjParaGetLinkField124(o), 0, 0, 0);
        SF3ObjParaCopyLinkVector(o, &e);
        q = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
        *(int32_t *)(q + 0x40) = (*(int32_t *)(q + 0x40) | 0x40) & ~0x80;
        *(ParaVec *)(q + 0x44) = e;
        *(ParaVec *)(q + 0x54) = e;
    }
    out[0] = c.x - s.x;
    out[1] = c.y - s.y;
    out[2] = c.z - s.z;
}
