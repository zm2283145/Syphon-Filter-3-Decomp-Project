/* SF3 retail BIN/INIT.OVL +0x3D18..+0x3EB8: AllocateGOBJ (416 bytes); its .text is exactly the retail allocation. */
#include "sf2/recovered.h"

/* AllocateGOBJ (SF2 twin): GOBJ pool allocation. */
/* AllocateGOBJ: GOBJ allocation: allocates the GOBJ pool and gGobjArray for every level game object, initialises each GOBJ and links it to its gameObjectsInfo entry, or clears the entry for invisible-class objects. */
void AllocateGOBJ(void)
{
    struct GOI { int32_t def; char pad04[0x20]; uint8_t f24; uint8_t f25; uint8_t pad26[4]; uint8_t f2a; uint8_t pad2b[9]; void *f34; char f38[0x14]; };
    struct GMI { uint16_t f0; char pad[18]; };
    struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; int32_t f8; int32_t fc; int32_t f10; int32_t f14; void *f18; int32_t f1c; int32_t f20; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern int32_t gLevelGameObjCount;
    extern uint8_t LevelGameObjectIsInvisibleClass(int16_t id);
    int32_t n;
    int32_t i;
    struct Gobj *g;
    struct GOI *info;

    n = gLevelGameObjCount;
    g = (struct Gobj *)EGSMemMalloc(n * 40);
    gGobjArray = (SfAddress *)EGSMemMalloc(n * 4);
    for (i = 0; i < gLevelGameObjCount; i++) {
        gGobjArray[i] = 0;
        info = &gGOI[i];
        g->f18 = info->f38;
        g->f10 = 0;
        g->f14 = 0;
        g->f8 = 0;
        g->fc = 0;
        g->f20 = 0;
        info->f2a = gGMI[info->def].f0;
        if (!LevelGameObjectIsInvisibleClass(i)) {
            g->f2 = i;
            g->f0 = 0;
            g->f1 = 0;
            g->f27 = 0;
            g->f4 = 0;
            g->f24 = 6;
            g->f25 = 0;
            g->f26 = 0;
            g->f1c = 0;
            gGOI[i].f34 = g;
            gGobjArray[i] = (SfAddress)g;
            g++;
        } else {
            struct GOI *o = &gGOI[(int16_t)i];
            o->f25 = 0;
            o->f24 = 0;
            o->f34 = 0;
        }
    }
}
