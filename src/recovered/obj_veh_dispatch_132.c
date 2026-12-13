/* OBJ_VEH +0xAA8. The module dispatcher forwards messages for type 132.
 * Only the level-9 variant rotates about Z. Other levels use the X rotation. */
#include <stdint.h>

typedef struct { int32_t x, y, z; } Triple;
typedef struct { Triple xyz; int32_t pad; } Rotation;
typedef struct { uint16_t kind, pad; int32_t from, to; } Message;
extern uint8_t **gGobjArray;
extern uint8_t *gameObjectsInfo;
extern uint8_t gCameraArray[];
extern int16_t sf_level_index_8012E2C4;
extern void EGSDisplayAddAnim(void *, void *);
extern void EGSDisplayDeleteAnim(void *, void *);
extern void EGSFrameRotateYXZ(void *, int32_t, Rotation *);
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
extern void InitFunction_09648(void *);
/* The retail loader provides the module base in S7. The empty constraints
 * preserve the original three-word vector copies and their separate pad loads. */
#ifdef SF_PS1_MATCHING
register const uint8_t *module __asm__("$23");
#define VEH_REG(reg) __asm__(reg)
#define VEH_ORDER() __asm__ volatile("" : : : "memory")
#define VEH_KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#else
extern const uint8_t *module;
#define VEH_REG(reg)
#define VEH_ORDER() ((void)0)
#define VEH_KEEP(value) ((void)(value))
#endif

void SF3ObjVehDispatch132(uint8_t *raw)
{
    Message *msg = (Message *)raw;
    Rotation normal, special;
    uint8_t *obj, *info;
    int id, kind, addMessage;
    register int subtype VEH_REG("$5");
    int tag;
    const uint8_t *base;
    register Rotation *rot VEH_REG("$8");
    register Rotation *alt VEH_REG("$7");

    VEH_ORDER();
    base = module;
    VEH_KEEP(base);
    base += 0x2D48;
    {
        const Rotation *v = (const Rotation *)base;
        int x = v->xyz.x;
        register int y VEH_REG("$3") = v->xyz.y;
        int z = v->xyz.z;
        normal.xyz.x = x;
        normal.xyz.y = y;
        normal.xyz.z = z;
    }
    VEH_ORDER();
    normal.pad = ((const Rotation *)base)->pad;
    VEH_ORDER();
    base = module;
    VEH_KEEP(base);
    base += 0x2D58;
    {
        const Rotation *v = (const Rotation *)base;
        int x = v->xyz.x;
        register int y VEH_REG("$3") = v->xyz.y;
        int z = v->xyz.z;
        special.xyz.x = x;
        special.xyz.y = y;
        special.xyz.z = z;
    }
    VEH_ORDER();
    special.pad = ((const Rotation *)base)->pad;
    VEH_ORDER();
    rot = &normal;
    VEH_KEEP(rot);

    obj = gGobjArray[msg->to];
    info = *(int16_t *)(obj + 2) * 76 + gameObjectsInfo;
    kind = msg->kind;
#ifdef SF_PS1_MATCHING
    __asm__ volatile("" : : : "$3", "$7");
#endif
    addMessage = 16;
    subtype = info[42];
    tag = *(int16_t *)(info + 74);
#ifdef SF_PS1_MATCHING
    __asm__("" : "=r"(addMessage) : "0"(addMessage), "r"(subtype), "r"(tag), "r"(kind));
#else
    (void)subtype;
#endif
    alt = &special;

    if (kind == addMessage) {
        EGSDisplayAddAnim(gCameraArray, *(void **)(obj + 8));
    } else if (kind == 17) {
        EGSDisplayDeleteAnim(gCameraArray, *(void **)(obj + 8));
    } else if (kind == 9) {
        if (tag == 666) {
            obj[39] &= ~1;
            EGSDisplayDeleteAnim(gCameraArray, *(void **)(obj + 8));
        } else {
            uint8_t *anim = *(uint8_t **)(obj + 8);
            EGSFrameRotateYXZ(*(void **)(anim + 12), 0, sf_level_index_8012E2C4 == 9 ? alt : rot);
            obj[39] |= 1;
            id = *(int16_t *)(obj + 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        }
    } else if (kind == 2) {
        InitFunction_09648(obj);
        id = *(int16_t *)(obj + 2);
        SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    }
}
