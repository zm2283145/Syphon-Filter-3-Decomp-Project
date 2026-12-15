/* SF3 unit: obj_path_dispatch | SF3ObjPathDispatch */
#include "sf3/recovered.h"

/* Authored name for the OBJ_PATH.BNR message dispatcher at module offset zero. */
void SF3ObjPathDispatch(uint8_t *input)
{
    extern void PathHandleEx(uint8_t *, void *, int32_t, int32_t, int32_t, int32_t, uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern int32_t PathGetNumPoints(uint8_t *);
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void ObjectSavePosition(uint8_t *, uint8_t *);
    extern int32_t ObjectRestorePositionNPathInfo(uint8_t *, const uint8_t *);
    extern void PATHObjInit(uint8_t *, int32_t);
    extern uint8_t gPathData_80116D20[];
    extern void ObjectRemoveAndIgnoreBulletHoles(uint8_t *);
    extern void ObjectGlassForceShatter(int32_t, uint8_t *, int32_t, int32_t, int32_t);
    register uint8_t *message __asm__("$18") = input;
    register uint8_t *gobj __asm__("$16");
    register uint32_t type __asm__("$4");
    register uint8_t *info __asm__("$2");
    register uint32_t variant __asm__("$5");
    register int32_t flags __asm__("$17");
    register uint32_t updateMessage __asm__("$3");
    /* Preserve the caller's stack allocation around the path completion byte. */
    struct {
        uint8_t done;
        uint8_t pad[7];
        int32_t position[4];
    } result;
    register uint32_t state __asm__("$2");
    register uint32_t extra __asm__("$3");
    int32_t point;

    {
        register int32_t index __asm__("$2");
        register SfAddress *objects __asm__("$3");
        register int32_t id __asm__("$3");
        register int32_t offset __asm__("$2");
        register uint8_t *base __asm__("$3");
        __asm__ ("" : "=r"(message) : "0"(message));
        index = *(int32_t *)(message + 8);
        objects = gGobjArray;
        __asm__ ("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
        gobj = (uint8_t *)(uintptr_t)objects[index];
        __asm__ volatile ("" : "=r"(gobj) : "0"(gobj) : "memory");
        id = *(int16_t *)(gobj + 2);
        __asm__ volatile ("" : "=r"(id) : "0"(id) : "memory");
        type = *(uint16_t *)message;
        __asm__ ("" : "=r"(id), "=r"(type) : "0"(id), "1"(type));
        offset = id * 19;
        __asm__ ("" : "=r"(offset) : "0"(offset) : "memory");
        base = gameObjectsInfo;
        __asm__ ("" : "=r"(offset), "=r"(base) : "0"(offset), "1"(base));
        info = (uint8_t *)((uintptr_t)(offset * 4) + (uintptr_t)base);
        __asm__ ("" : "=r"(info) : "0"(info));
        updateMessage = 9;
        __asm__ ("" : "=r"(updateMessage) : "0"(updateMessage));
        variant = info[42];
        flags = *(int16_t *)(info + 74);
        __asm__ ("" : "=r"(variant), "=r"(flags) : "0"(variant), "1"(flags));
    }

    if (type == updateMessage) {
        register int32_t flipped __asm__("$2");
        register uint8_t reverse __asm__("$18");
        register uint8_t *path __asm__("$5");
        register uint8_t *pathObject __asm__("$4");
        register int32_t direction __asm__("$6");
        register int32_t motion __asm__("$7");
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0 ||
            !*(uint32_t *)(gobj + 12) || !(gobj[0] & 8))
            goto finish;
        flipped = flags ^ 1;
        reverse = flipped & 1;
        result.done = 0;
        if (flags == 10) {
            pathObject = gobj;
            __asm__ ("" : "=r"(pathObject) : "0"(pathObject));
            path = gPathData_80116D20;
            direction = 1;
            motion = 0;
        } else {
            motion = reverse;
            direction = 1;
            if (motion)
                direction = 2;
            pathObject = gobj;
            __asm__ ("" : "=r"(pathObject) : "0"(pathObject));
            path = gPathData_80116D20;
            motion <<= 1;
        }
        PathHandleEx(pathObject, path, direction, motion, -1, -1, &result.done);
        {
            register int32_t reverseWord __asm__("$2");
            if (!result.done)
                goto finish;
            reverseWord = reverse;
            __asm__ ("" : "=r"(reverseWord) : "0"(reverseWord));
            if (reverseWord)
                goto finish;
        }
        state = gobj[0] & ~8;
        extra = gobj[36] & ~0x40;
        goto set_movement;
    } else if (type == 5) {
        *(volatile uint8_t *)gobj |= 0x40;
        /* Keep the flag test after the object update in the old scheduler. */
        __asm__ volatile ("" : "=r" (flags) : "0" (flags) : "memory");
        if (flags == 10 || (flags & 2))
            CobjAddBulletCollisionBoxGobj((SfAddress)(uintptr_t)gobj, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 1, 0);
    } else if (type == 4) {
        *(volatile uint8_t *)gobj &= ~0x40;
        __asm__ volatile ("" : "=r" (flags) : "0" (flags) : "memory");
        if (flags == 10 || (flags & 2))
            CobjRemoveBulletCollisionBoxGobj(gobj);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
    } else if (type == 39) {
        uint8_t storage = gobj[1];
        if (!(storage & 0x80))
            **(uint16_t **)(message + 16) = *(uint16_t *)(*(uint8_t **)(gobj + 24) + 8);
        else if (!(flags & 1))
            **(uint32_t **)(message + 12) = gobj[0] | (storage << 8);
        else
            ObjectSavePosition(gobj, message);
    } else if (type == 12) {
        register int32_t *frame __asm__("$3");
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        register uint8_t *holeObject __asm__("$4");
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 || (gobj[0] & 0x80))
            goto finish;
        gobj[0] |= 0x80;
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        result.position[0] = frame[5];
        y = frame[6];
        __asm__ volatile ("" : "=r"(y) : "0"(y) : "memory");
        holeObject = gobj;
        __asm__ ("" : "=r"(holeObject) : "0"(holeObject));
        result.position[1] = y;
        z = frame[7];
        __asm__ ("" : "=r"(z) : "0"(z));
        result.position[1] = -y;
        result.position[2] = z;
        ObjectRemoveAndIgnoreBulletHoles(holeObject);
        ObjectGlassForceShatter(*(int32_t *)(message + 4), gobj, 6,
                                (uintptr_t)result.position, (uintptr_t)result.position);
        gobj[39] |= 2;
    } else if (type == 40) {
        if (!(gobj[1] & 0x80)) {
            *(uint16_t *)(*(uint8_t **)(gobj + 24) + 8) = **(uint16_t **)(message + 16);
        } else if (!(flags & 1)) {
            gobj[0] = (*(uint8_t **)(message + 12))[0];
            gobj[1] = (*(uint8_t **)(message + 12))[1];
        } else if ((uint8_t)ObjectRestorePositionNPathInfo(gobj, message)) {
            gobj[0] |= 0x20;
        } else {
            point = 0;
            if (gobj[0] & 0x20)
                point = PathGetNumPoints(gobj) - 1;
            PathSetPositionToPoint(gobj, point);
        }
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 &&
            (*(uint32_t *)gobj & 0x8008) == 0x8008)
            gobj[36] |= 0x40;
    } else if (type == 16 || type == 18) {
        if ((*(uint32_t *)gobj & 0x8028) == 0x8000) {
            state = gobj[0] | 0x28;
            extra = gobj[36] | 0x40;
set_movement:
            gobj[0] = state;
            gobj[36] = extra;
        }
    } else if (type == 2) {
        register int32_t health __asm__("$18");
        health = *(int16_t *)(*(uint8_t **)(gobj + 24) + 8);
        PATHObjInit(gobj, variant);
        if (flags == 10)
            *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) = health;
        if (!(flags & 1)) {
            int32_t index = *(int16_t *)(gobj + 2);
            SysPostMessage(16, 4, index, index, 0, 0, 0, 0);
        }
    }
finish:
    /* Keep the original flags register live through the common exit. */
    __asm__ volatile ("" : : "r" (flags));
}

