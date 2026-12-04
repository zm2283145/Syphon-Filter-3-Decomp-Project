#include "sf3/recovered.h"

/* ObjectHierarchialPartsProcessing: SF2 prototype SYPHON.MAP name. Calls fn on every game object
 * that hangs off the given parent (parent id in its object info: field 72 for class-4 objects,
 * field 48 otherwise) and passes test, then on that part's own linked object. Field names are
 * guesses. */
typedef struct {
    uint8_t pad0[42];
    uint8_t kind;
    uint8_t pad43[5];
    int32_t parent;
    uint8_t pad52[20];
    int16_t link;
    int16_t pad74;
} ObjectInfo76;

extern int32_t gLevelGameObjCount;

void ObjectHierarchialPartsProcessing(uint8_t *parent, void *arg, uint8_t (*test)(uint8_t *, int),
                                      void (*fn)(uint8_t *, void *))
{
    int i;
    int id;
    uint8_t *part;

    for (i = 0; i < gLevelGameObjCount; i++) {
        part = (uint8_t *)gGobjArray[i];
        if (part == NULL)
            continue;
        if (part[38] != 4)
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].parent;
        else
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].link;
        if (id != *(int16_t *)(parent + 2))
            continue;
        if (!test(part, ((ObjectInfo76 *)gameObjectsInfo)[i].kind))
            continue;
        fn(part, arg);
        if (part[38] != 4) {
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].link;
            if (id != -1)
                fn((uint8_t *)gGobjArray[id], arg);
        }
    }
}
