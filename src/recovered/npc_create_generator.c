#include "sf3/recovered.h"

typedef struct {
    uint8_t pad0[2];
    uint16_t flags;
    uint8_t pad4;
    uint8_t healthClass;
    uint8_t pad6[2];
    const uint32_t *parameters;
    const uint8_t *models;
} Generator;

typedef struct {
    uint32_t model;
    uint8_t pad4[32];
    uint32_t flags;
    uint16_t status;
    uint8_t group;
    uint8_t pad43;
    uint32_t parameter;
    uint8_t pad48[28];
} ObjectInfo;

typedef struct {
    uint16_t group;
    uint8_t pad2[6];
    void *model;
    uint8_t pad12[8];
} ModelInfo;

int NPCCreateGenerator(const Generator *input, int id, int parameterIndex, int modelIndex)
{
    extern uint8_t **generatorObjects __asm__("gGobjArray");
    extern ObjectInfo *generatorInfos __asm__("gameObjectsInfo");
    extern ModelInfo *generatorModels __asm__("gameObjectsModelInfo");
    extern ModelInfo *volatile generatorModelsReload;
    extern ObjectInfo *volatile generatorInfosReload;
    extern void EGSAnimHMDLinkModel(void *, void *);
    extern void NPCResetToPathStart(uint8_t *);
    register const Generator *generator __asm__("$19") = input;
    register uint32_t offset __asm__("$17");
    register uint8_t *object __asm__("$18");
    register uint8_t **objects __asm__("$8");
    register int modelOffset __asm__("$16");
    register const uint32_t *parameters __asm__("$2");
    register const uint8_t *models __asm__("$3");
    register ObjectInfo *info __asm__("$4");
    register uint32_t parameter __asm__("$5");
    register int model __asm__("$3");
    register uint32_t group __asm__("$3");
    register uint8_t *argObject __asm__("$4");
    register const uint32_t *parameterAddress __asm__("$6");
    register uint32_t parameterOffset __asm__("$6");
    register uint32_t health __asm__("$2");
    register int16_t *vitals __asm__("$3");

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
    BIND(generator);
    offset = id * 4;
    BIND(offset);
    objects = generatorObjects;
    BIND(objects);
    parameterOffset = parameterIndex * 4;
    __asm__ ("" : "=r"(parameterOffset) : "0"(parameterOffset) : "memory");
    parameters = generator->parameters;
    models = generator->models;
    info = generatorInfos;
    __asm__ ("" : "=r"(parameters), "=r"(models), "=r"(info)
               : "0"(parameters), "1"(models), "2"(info));
    objects = (uint8_t **)((uint32_t)offset + (uint32_t)objects);
    parameterAddress = (uint32_t *)(parameterOffset + (uint32_t)parameters);
    models += modelIndex;
    __asm__ ("" : "=r"(objects), "=r"(parameterAddress), "=r"(models)
               : "0"(objects), "1"(parameterAddress), "2"(models));
    offset = ((offset + id) * 4 - id) * 4;
    BIND(offset);
    info = (ObjectInfo *)((uint32_t)offset + (uint32_t)info);
    object = *objects;
    parameter = *parameterAddress;
    model = *models;
    __asm__ ("" : "=r"(object), "=r"(parameter), "=r"(model)
               : "0"(object), "1"(parameter), "2"(model), "r"(info));

    {
        register uint32_t marker __asm__("$2") = 99;
        __asm__ ("" : "=r"(marker) : "0"(marker), "r"(model));
        info->status = marker;
        __asm__ ("" : "=r"(model) : "0"(model) : "memory");
    }
    modelOffset = (model << 2) + model;
    BIND(modelOffset);
    info->model = model;
    info->parameter = parameter;
    {
        register uint32_t flags __asm__("$2");
        __asm__ ("" : : : "memory");
        flags = generator->flags;
        __asm__ ("" : "=r"(flags) : "0"(flags) : "memory");
        modelOffset <<= 2;
        BIND(modelOffset);
        info->flags = flags & 0x7fff;
    }
    EGSAnimHMDLinkModel(*(void **)(object + 8),
                        ((ModelInfo *)((uint32_t)modelOffset + (uint32_t)generatorModels))->model);
    {
        register ModelInfo *base __asm__("$2") = generatorModelsReload;
        register ObjectInfo *newInfos __asm__("$2");
        __asm__ ("" : "=r"(object) : "0"(object), "r"(base));
        argObject = object;
        BIND(argObject);
        modelOffset += (uint32_t)base;
        BIND(modelOffset);
        newInfos = generatorInfosReload;
        group = ((ModelInfo *)modelOffset)->group;
        __asm__ ("" : "=r"(group) : "0"(group), "r"(newInfos));
        offset += (uint32_t)newInfos;
        BIND(offset);
        ((ObjectInfo *)offset)->group = group;
    }
    object[39] = 0;
    __asm__ ("" : : : "memory");
    health = generator->healthClass;
    vitals = *(int16_t **)(object + 24);
    __asm__ ("" : "=r"(health), "=r"(vitals) : "0"(health), "1"(vitals));
    health = ((health >> 2) << 5) + 100;
    vitals[3] = health;
    vitals[4] = health;
    NPCResetToPathStart(argObject);
    **(uint32_t **)(object + 28) |= 4;
    object[39] &= ~2u;
    GSActivateGameObject(object);
    return 1;
#undef BIND
}
