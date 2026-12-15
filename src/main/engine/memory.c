/* SF3 unit: texture_create | EGSTextureCreate */
#include "sf3/recovered.h"

extern void GsGetTimInfo(uint32_t *data, uint32_t *output);

uint32_t EGSTextureCreate(SfSpriteRecord44 *texture)
{
    uint32_t *data = (uint32_t *)(uintptr_t)texture->word[0];
    uint32_t *info = &texture->word[3];
    if (data == 0 || data[0] != 16)
        return 19;
    GsGetTimInfo(data + 1, info);
    texture->word[10] = 0;
    ((uint8_t *)texture)[9] = 0;
    ((uint8_t *)texture)[8] = 0;
    return 0;
}

/* SF3 unit: egs_texture_load | EGSTextureLoad */
#include "sf2/recovered.h"
/* Ported from SF2 src/recovered/sf2_egstexture_load.c; names from the SF2 SYPHON.MAP. */

int EGSTextureLoad(uint8_t *texture)
{
    struct rect { short x, y, w, h; };
    struct texinfo { unsigned int flags; struct rect image; uint32_t *pixels; struct rect clut; uint32_t *palette; };
    extern void LoadImage(struct rect *, uint32_t *);
    struct rect image;
    struct rect clut;
    struct texinfo *info;
    DrawSync(0);
    info = (struct texinfo *)(texture + 12);
    if (!info)
        return 19;
    image.x = info->image.x;
    image.y = info->image.y;
    image.w = info->image.w;
    image.h = info->image.h;
    LoadImage(&image, info->pixels);
    if ((info->flags >> 3) & 1) {
        clut.x = info->clut.x;
        clut.y = info->clut.y;
        clut.w = info->clut.w;
        clut.h = info->clut.h;
        LoadImage(&clut, info->palette);
    }
    texture[9] = 1;
    return 0;
}

/* SF3 unit: egs_texture_create_sprite | EGSTextureCreateSprite */
#include "sf3/recovered.h"

int EGSTextureCreateSprite(uint8_t *tex, uint8_t *spr, int x, int y, int16_t w, uint16_t h)
{
    typedef struct { uint16_t offx; uint16_t offy; } Position;
    extern Position POSITION;
    extern uint16_t GetTPage_l(int tp, int abr, int x, int y) __asm__("GetTPage");
    int fmt;
    int shift;
    unsigned int tpage;

    if (tex == 0) {
        return 19;
    }
    fmt = *(uint32_t *)(tex + 12) & 3;
    shift = 2 - fmt;
    tpage = GetTPage_l(fmt, 0, *(int16_t *)(tex + 16), *(int16_t *)(tex + 18));
    *(uint32_t *)spr = fmt << 24;
    *(int16_t *)(spr + 4) = x - POSITION.offx;
    *(int16_t *)(spr + 6) = y - POSITION.offy;
    tpage &= 0x1f;
    if (w == 0) {
        *(uint16_t *)(spr + 8) = *(uint16_t *)(tex + 20) << shift;
    } else {
        *(uint16_t *)(spr + 8) = w;
    }
    if (h == 0) {
        *(uint16_t *)(spr + 10) = *(uint16_t *)(tex + 22);
    } else {
        *(uint16_t *)(spr + 10) = h;
    }
    *(uint16_t *)(spr + 12) = tpage;
    *(int16_t *)(spr + 24) = *(uint16_t *)(spr + 8) >> 1;
    *(int16_t *)(spr + 26) = *(uint16_t *)(spr + 10) >> 1;
    if (tpage < 16) {
        spr[14] = (*(int16_t *)(tex + 16) - tpage * 64) << shift;
    } else {
        spr[14] = (*(int16_t *)(tex + 16) - (tpage - 16) * 64) << shift;
    }
    spr[15] = *(uint16_t *)(tex + 18);
    *(uint16_t *)(spr + 16) = *(uint16_t *)(tex + 28);
    *(uint16_t *)(spr + 18) = *(uint16_t *)(tex + 30);
    spr[20] = 128;
    spr[21] = 128;
    spr[22] = 128;
    *(int32_t *)(spr + 32) = 0;
    *(int16_t *)(spr + 28) = 4096;
    *(int16_t *)(spr + 30) = 4096;
    *(int32_t *)(spr + 36) = 0;
    return 0;
}

/* SF3 unit: texture_get_sprite_xy | EGSTextureGetSpriteXY */
#include "sf3/recovered.h"

typedef struct SfTextureXY {
    int16_t x, y;
} SfTextureXY;

/* Screen origin added to sprite coordinates (descriptive guess name). */
extern SfTextureXY sf3_texture_origin;

uint32_t EGSTextureGetSpriteXY(SfMultiRecord44 *sprite, SfTextureXY *output)
{
    if (sprite == NULL)
        return 22;
    output->x = (int16_t)((uint16_t)sprite->field.x + (uint16_t)sf3_texture_origin.x);
    output->y = (int16_t)((uint16_t)sprite->field.y + (uint16_t)sf3_texture_origin.y);
    return 0;
}
/* SF3 unit: sprite_set_transparency | EGSTextureSetSpriteTransparency */
#include "sf3/recovered.h"

int32_t EGSTextureSetSpriteTransparency(SfSprite *sprite, uint32_t mode)
{
    if (sprite == 0)
        return 0x16;
    sprite->flags &= ~0x40000000u;
    sprite->flags &= ~0x10000000u;
    sprite->flags &= ~0x20000000u;
    if (mode != 4u) {
        sprite->flags |= 0x40000000u;
        sprite->flags |= (mode & 3u) << 28;
    }
    return 0;
}

/* SF3 unit: mem_init | EGSMemInit */
#include "sf3/recovered.h"

extern uint8_t sf3_heap_origin[];
extern SfAddress sf3_end_of_memory;
extern SfAddress sf3_static_chunk;
extern SfAddress sf3_static_chunk_current;
extern SfAddress sf3_static_chunk_end;

void EGSMemInit(SfAddress top)
{
    register SfAddress span __asm__("$2") = top;
    register SfAddress base __asm__("$3") =
        (SfAddress)(uintptr_t)sf3_heap_origin;
    sf3_end_of_memory = span;
    /* Retain the observed span arithmetic between the state stores. */
    __asm__ volatile ("" : "=r"(span) : "0"(span) : "memory");
    span -= base;
    sf3_static_chunk = base;
    __asm__ volatile ("" : "=r"(base) : "0"(base), "r"(span) : "memory");
    base = span + base;
    sf3_static_chunk_current = base;
    sf3_static_chunk_end = base;
}

/* SF3 unit: mem_register_overlay | EGSMemRegisterVariableOverlayEnd */
#include "sf3/recovered.h"

extern SfAddress sf3_static_chunk;

void EGSMemRegisterVariableOverlayEnd(SfAddress end)
{
    sf3_static_chunk = end;
}

/* SF3 unit: mem_avail | EGSMemAvail */
#include "sf3/recovered.h"

extern uint32_t sf3_static_chunk;
extern uint32_t sf3_static_chunk_current;

uint32_t EGSMemAvail(void)
{
    return sf3_static_chunk_current - sf3_static_chunk;
}

/* SF3 unit: mem_malloc | EGSMemFree EGSMemMalloc */
#include "sf3/recovered.h"

extern SfAddress sf3_static_chunk_current;
extern void *sf3_sdk_memset(void *output, int32_t value, uint32_t size);

SfAddress EGSMemMalloc(int32_t request)
{
    uint32_t size = (uint32_t)request;
    register SfAddress current __asm__("$2") = sf3_static_chunk_current;
    uint8_t clear = 1;
    SfAddress cursor;
    if (request < 0) {
        clear = 0;
        size = 0u - size;
    }
    if (size == 0)
        return 0;
    cursor = current - size;
    cursor -= cursor & 3u;
    sf3_static_chunk_current = cursor;
    if (clear)
        sf3_sdk_memset((void *)(uintptr_t)cursor, 0, size);
    return cursor;
}

void EGSMemFree(SfAddress cursor)
{
    sf3_static_chunk_current = cursor;
}

/* SF3 unit: mem_heap_access | EGSMemGetHeap EGSMemSetHeap */
#include "sf3/recovered.h"

extern SfAddress sf3_static_chunk_current;

void EGSMemSetHeap(SfAddress address)
{
    sf3_static_chunk_current = address;
    __asm__ volatile ("" : : : "memory");
}

SfAddress EGSMemGetHeap(void)
{
    return sf3_static_chunk_current;
}

/* SF3 unit: list_init | EGSListInit */
#include "sf3/recovered.h"

extern uint16_t sf3_list_count;
extern SfAddress sf3_list_cache;
extern SfListNode sf3_list_pool[910];

void EGSListInit(void)
{
    int32_t index;
    sf3_list_count = 0;
    for (index = 0; index < 910; ++index) {
        if (index < 909)
            sf3_list_pool[index].next =
                (SfAddress)(uintptr_t)&sf3_list_pool[index + 1];
        else
            sf3_list_pool[index].next = 0;
        /* Offset 4 is the previous link in this pool. */
        if (index)
            sf3_list_pool[index].unknown_04 =
                (SfAddress)(uintptr_t)&sf3_list_pool[index - 1];
        else
            sf3_list_pool[index].unknown_04 = 0;
        sf3_list_pool[index].value = 0xbadbadffu;
    }
    sf3_list_cache = (SfAddress)(uintptr_t)sf3_list_pool;
    __asm__ volatile ("" : : : "memory");
}

/* SF3 unit: list_find | EGSListFind */
#include "sf3/recovered.h"

SfAddress EGSListFind(const SfAddress *head, const SfListNode *wanted_node,
                      uint32_t value)
{
    const SfListNode *node = (const SfListNode *)(uintptr_t)*head;
    while (node != NULL) {
        if (node == wanted_node || node->value == value)
            return (SfAddress)(uintptr_t)node;
        node = (const SfListNode *)(uintptr_t)node->next;
    }
    return 0;
}

/* SF3 unit: egs_list_is_valid_member | EGSListIsValidMember */
/* EGSListIsValidMember: name is a GUESS (SF3-only routine between EGSListFind and EGSListAdd, no SF2 map counterpart).
 * Walks a node list (next link at +8) while every node is a valid KSEG0 RAM pointer; returns 1 when
 * target is found. Invalid nodes leave through a bare return, as in retail (v0 keeps the failed test). */
#include <stdint.h>
typedef uint32_t SfAddress;
#define VALID_PTR(p) (((p) >> 24) == 0x80 && ((p) & 0xFFFFFF) > 0xFFFF && (p) <= 0x801FF000 && ((p) & 3) == 0)
int EGSListIsValidMember(SfAddress node, SfAddress target)
{
    if (node != 0) {
        do {
            if (!VALID_PTR(node)) return;
            if (node == target) return 1;
            node = *(SfAddress *)(node + 8);
        } while (node != 0);
    }
    return 0;
}

/* SF3 unit: list_add | EGSListAdd EGSListAddToEnd */
#include "sf3/recovered.h"

extern SfAddress sf3_list_cache;
extern uint16_t sf3_list_count;

SfAddress EGSListAdd(SfAddress *list, uint32_t value)
{
    SfListNode *node = (SfListNode *)(uintptr_t)sf3_list_cache;
    if (node) {
        sf3_list_cache = node->next;
        ((SfListNode *)(uintptr_t)sf3_list_cache)->unknown_04 = 0;
        node->value = value;
        node->next = *list;
        node->unknown_04 = 0;
        if (*list)
            ((SfListNode *)(uintptr_t)*list)->unknown_04 =
                (SfAddress)(uintptr_t)node;
        *list = (SfAddress)(uintptr_t)node;
        ++sf3_list_count;
        return *list;
    }
    return 0;
}

SfAddress EGSListAddToEnd(SfAddress *list, SfListNode *end, uint32_t value)
{
    SfListNode *node = (SfListNode *)(uintptr_t)sf3_list_cache;
    if (node) {
        sf3_list_cache = node->next;
        ((SfListNode *)(uintptr_t)sf3_list_cache)->unknown_04 = 0;
        node->value = value;
        node->next = 0;
        node->unknown_04 = 0;
        if (!*list) {
            *list = (SfAddress)(uintptr_t)node;
        } else {
            if (!end) {
                end = (SfListNode *)(uintptr_t)*list;
                while (end->next)
                    end = (SfListNode *)(uintptr_t)end->next;
            }
            end->next = (SfAddress)(uintptr_t)node;
            node->unknown_04 = (SfAddress)(uintptr_t)end;
        }
        ++sf3_list_count;
        return *list;
    }
    return 0;
}

/* SF3 unit: list_remove | EGSListRemove */
#include "sf3/recovered.h"

extern SfAddress sf3_list_cache;
extern uint16_t sf3_list_count;

void EGSListRemove(SfAddress *list, SfListNode *node)
{
    SfAddress address;
    SfAddress previous;
    SfAddress next;
    SfListNode *cache;
    if (!node || !*list)
        return;
    address = (SfAddress)(uintptr_t)node;
    if ((address >> 24) != 0x80 || (address & 0x00ffffffu) < 0x10000u ||
        address > 0x801ff000u || (address & 3))
        return;
    next = node->next;
    if (!EGSListFind(list, node, 0))
        return;
    previous = node->unknown_04;
    if (previous)
        ((SfListNode *)(uintptr_t)previous)->next = node->next;
    else
        *list = next;
    if (next)
        ((SfListNode *)(uintptr_t)next)->unknown_04 = node->unknown_04;
    cache = (SfListNode *)(uintptr_t)sf3_list_cache;
    sf3_list_cache = (SfAddress)(uintptr_t)node;
    cache->unknown_04 = (SfAddress)(uintptr_t)node;
    node->unknown_04 = 0;
    node->next = (SfAddress)(uintptr_t)cache;
    --sf3_list_count;
}

/* SF3 unit: list_flush | EGSListFlush */
#include "sf3/recovered.h"

void EGSListFlush(SfAddress *list)
{
    SfListNode *node = (SfListNode *)(uintptr_t)*list;
    while (node) {
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
        EGSListRemove(list, node);
        node = next;
    }
    *list = 0;
}

/* SF3 unit: misc_memset | EGSMiscMemset */
#include "sf3/recovered.h"

/* Adapted from the SF2 project's MIT-licensed matching C. */
void EGSMiscMemset(uint32_t *dest, uint32_t value, uint32_t size)
{
    register uint32_t *ptr __asm__("$4") = dest;
    register uint32_t byte __asm__("$5") = value & 0xff;
    {
        register uint32_t shifted8 __asm__("$2") = byte << 8;
        register uint32_t lo __asm__("$3") = byte | shifted8;
        register uint32_t shifted16 __asm__("$2") = byte << 16;
        register uint32_t shifted24 __asm__("$5") = byte << 24;
        register uint32_t hi __asm__("$2") = shifted16 | shifted24;
        register uint32_t fill __asm__("$3") = lo | hi;
        while (size >= 4) {
            *ptr++ = fill;
            size -= 4;
        }
    }
}

/* SF3 unit: misc_bit_copy | EGSMiscBitCopy */
#include "sf3/recovered.h"

void EGSMiscBitCopy(uint8_t *destination, const uint8_t *source, int32_t bits)
{
    uint32_t alignment = (uint32_t)(uintptr_t)source |
                         (uint32_t)(uintptr_t)destination;
    int32_t width;
    if (alignment & 1)
        width = 1;
    else if (alignment & 2)
        width = 2;
    else
        width = 4;
    switch (width) {
    case 1:
        while (bits > 0) {
            *destination++ = *source++;
            bits -= 8;
        }
        break;
    case 2:
        while (bits > 0) {
            *(uint16_t *)destination = *(const uint16_t *)source;
            source += 2;
            bits -= 16;
            destination += 2;
        }
        break;
    case 4:
        while (bits > 0) {
            *(uint32_t *)destination = *(const uint32_t *)source;
            source += 4;
            bits -= 32;
            destination += 4;
        }
        break;
    }
}

/* SF3 unit: sys_debug_init | EGSDebugInit */
#include "sf3/recovered.h"

uint32_t EGSDebugInit(uint32_t value)
{
    sf3_debug_flags.flag_02 = (uint8_t)value;
    return 0;
}

