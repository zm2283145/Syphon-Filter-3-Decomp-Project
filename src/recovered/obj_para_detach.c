#include <stdint.h>

typedef struct ParaObject ParaObject;
typedef struct {
    uint8_t pad00[0x104];
    uint32_t flags;
    uint8_t pad108[0x7c];
    ParaObject *parent;
} ParaLink;

struct ParaObject {
    uint16_t flags;
    int16_t id;
    uint8_t pad04[8];
    ParaLink *link;
};

extern void SysPostMessage(uint32_t, uint32_t, uint32_t, uint32_t,
                           uint32_t, uint32_t, uint32_t, uint32_t);
extern void MovementGobjDetachFromParent(ParaObject *);
extern void CASRequestAction(int32_t, int32_t);
extern void SysPlaySong(int32_t, int32_t, ParaObject *, int32_t);

void SF3ObjParaDetach(ParaObject *object)
{
    ParaObject *parent;
#ifdef SF_PS1_MATCHING
    register int32_t stackAddress __asm__("$29");
    register ParaLink *link __asm__("$2") = object->link;
    __asm__("" : "=r"(link) : "0"(link));
#else
    ParaLink *link = object->link;
#endif
    parent = link->parent;
    if (parent) {
        int32_t id = parent->id;
        SysPostMessage(15, 4, id, id, 0, 0, 0, 0);
        MovementGobjDetachFromParent(object);
        object->link->flags |= 0x200;
        SysPostMessage(1, 2, 0xffff, 0xffff, 0x170000 | (uint16_t)object->id, 0, 0, 0);
        CASRequestAction(object->id, 134);
#ifdef SF_PS1_MATCHING
        /* The native sound call is skipped on the low-address scratch stack. */
        if (stackAddress < 0) {
            __asm__ volatile("" : : : "$4");
            SysPlaySong(0, 68, object, 0);
        }
#else
        SysPlaySong(0, 68, object, 0);
#endif
    }
}
