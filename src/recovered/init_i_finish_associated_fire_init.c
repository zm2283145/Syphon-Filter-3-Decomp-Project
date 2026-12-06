/* SF3 retail BIN/INIT.OVL +0x637C..+0x6484: iFinishAssociatedFireInit (264 bytes); the assembler pads its .text to 272 (8 unowned alignment bytes, flagged on the row). */
#include "sf2/recovered.h"

/* iFinishAssociatedFireInit (SF2 twin): walks the linked fire-object chain and calls iAssociateFireWithObject. Renamed labels: func_8015EA58->iAssociateFireWithObject. */
/* iFinishAssociatedFireInit: Fire association finish: walks the chain of linked fire objects (type 5) from the object, giving each its predecessor's id at +0x48, and when the chain ends at a real object calls 0x8015EA58 with the chain length and the last fire object. */
void iFinishAssociatedFireInit(struct Gobj { int16_t f0; int16_t f2; uint8_t pad04[0x22]; uint8_t f26; uint8_t f27; } *obj)
{
    struct GOI { uint8_t pad00[0x30]; int32_t f30; uint8_t pad34[0x14]; int16_t f48; uint8_t pad4a[2]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct Gobj **gGobjs __asm__("gGobjArray");
    extern void iAssociateFireWithObject(int32_t count, struct Gobj *last);
    int32_t id;
    int32_t count;
    struct Gobj *prev;
    struct Gobj *g;

    id = gGOI[obj->f2].f30;
    if (id != -1 && !(obj->f27 & 2)) {
        prev = obj;
        count = 1;
        g = gGobjs[id];
        while (id != -1) {
            if (g->f26 != 5)
                break;
            gGOI[id].f48 = prev->f2;
            id = gGOI[g->f2].f30;
            prev = g;
            g = gGobjs[id];
            count++;
        }
        if (id != -1)
            iAssociateFireWithObject(count, prev);
    }
}
