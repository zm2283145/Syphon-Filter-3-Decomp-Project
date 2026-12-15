/* PAL adaptation of src/recovered/reloc_dispatch.c. Address notes below refer to US. */
#include "sf3/recovered.h"

typedef struct {
    SfAddress target;
    volatile uint32_t flags;
    char name[1];
} RelocEntry;

typedef struct {
    uint8_t reserved[48];
    SfAddress base;
    uint8_t reserved52[56];
    uint32_t offset;
} RelocHog;

struct SfHogHandleView4 {
    SfAddress address;
};

extern const RelocHog *relocHog;
extern int sprintf(char *destination, const char *format, ...);

#define BIND(value) __asm__ ("" : "=r"(value) : "0"(value))

SfAddress __relocDispatch(void *owner, RelocEntry *module, SfAddress arg, SfAddress extra)
{
    typedef SfAddress (*Callback)(void *, int, SfAddress, SfAddress);
    char name[32];
    SfHogHandleView4 handle;
    register void *object __asm__("$16") = owner;
    register RelocEntry *entry __asm__("$23") = module;
    register SfAddress parameter __asm__("$17") = arg;
    register SfAddress context __asm__("$18") = extra;
    register SfAddress target __asm__("$2");

    BIND(object);
    BIND(entry);
    BIND(parameter);
    if (!(entry->flags & 1)) {
        register char *filename __asm__("$4") = name;
        register const RelocHog *info __asm__("$3") = relocHog;
        register uint32_t base __asm__("$2");
        register uint32_t relative __asm__("$3");
        register uintptr_t gp __asm__("$28");
        register const char *format __asm__("$5");
        BIND(filename);
        BIND(info);
        format = (const char *)(gp + 0x24c);
        BIND(format);
        base = info->base;
        relative = info->offset;
        __asm__ ("" : "=r"(base), "=r"(relative) : "0"(base), "1"(relative));
        handle.address = base + relative;
        sprintf(filename, format, entry->name);
        EGSHogGetBlockByName(&handle, name, &entry->target);
        entry->flags |= 1;
    }

    target = entry->target;
    BIND(target);
    entry = (RelocEntry *)target;
    __asm__ volatile ("" : : "r"(entry));
    return ((Callback)target)(object, 0, parameter, context);
}
