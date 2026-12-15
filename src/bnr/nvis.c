/* SF3 unit: obj_nvis_dispatch | SF3ObjNvisDispatch */
#include <stdint.h>

extern uint8_t *gameObjectsInfo;
extern int32_t gLevelGameObjCount;
extern void NIGHTVISIONObjInit(uint8_t *record, int32_t id);
extern void SysPostMessage(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                           uint32_t, uint32_t);

void SF3ObjNvisDispatch(const uint8_t *packet)
{
    register const uint8_t *message __asm__("$19") = packet;
    register int32_t idLow __asm__("$3");
    register uint32_t type __asm__("$5");
    register int32_t id __asm__("$18");
    register int32_t offset __asm__("$2");
    register uint8_t *record __asm__("$4");
    register uint8_t *slot __asm__("$3");
    register int32_t index __asm__("$16");
    register int32_t entryOffset __asm__("$17");
    uint32_t forwardingScratch[3]; /* Retain the native frame without initializing its unused slots. */

    __asm__ volatile ("" : "=r"(message), "=m"(forwardingScratch) : "0"(message) : "memory");
    idLow = *(const int16_t *)(message + 8);
    type = *(const uint16_t *)message;
    id = *(const int32_t *)(message + 8);
    __asm__ ("" : "=r"(idLow), "=r"(type), "=r"(id) : "0"(idLow), "1"(type), "2"(id));
    offset = idLow * 19;
    __asm__ ("" : "=r"(offset) : "0"(offset));
    slot = (uint8_t *)((uintptr_t)gameObjectsInfo + (uint32_t)(offset * 4));
    __asm__ ("" : "=r"(slot) : "0"(slot));
    record = slot;
    if (type - 16u < 2) {
        register int32_t count __asm__("$2");
        uint32_t flags;
        __asm__ ("" : : "r"(record));
        if (type == 16)
            flags = slot[36] | 2;
        else
            flags = slot[36] & 0xFD;
        slot[36] = flags;
        count = gLevelGameObjCount;
        index = 0;
        if (count <= 0)
            return;
        entryOffset = 0;
        do {
            register uint32_t kind __asm__("$3");
            register const uint8_t *current __asm__("$2");
            register uint32_t actorKind __asm__("$2");
            current = (const uint8_t *)((uint32_t)entryOffset + (uintptr_t)gameObjectsInfo);
            __asm__ ("" : "=r"(current) : "0"(current));
            kind = current[42];
            actorKind = 62;
            __asm__ ("" : "=r"(actorKind) : "0"(actorKind), "r"(kind));
            if (kind == actorKind || kind == 121 || kind == 69)
                SysPostMessage(message[0], 5, id, index, 0, 0, 0, 0);
            count = gLevelGameObjCount;
            index++;
            entryOffset += 76;
        } while (index < count);
    } else if (type == 2) {
        NIGHTVISIONObjInit(record, id);
    }
}

