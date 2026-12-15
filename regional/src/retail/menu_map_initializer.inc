/* PAL adaptation of src/recovered/menu_map_initializer.inc. Address notes refer to the US source. */
/* The retail MENU and MENU2 overlays share this implementation. */
#include <stdint.h>

#define MAP_X(b) ((int32_t)((b) << 14) >> 22)
#define MAP_Y(b) ((int32_t)((b) << 6) >> 24)

static inline int32_t QuantizeDirection(int32_t angle)
{
    angle += 0x100;
    if (angle < 0)
        angle += 0x1000;
    return angle / 512;
}

void iPreinitializeMap(void)
{
    struct MapList {
        int32_t count;
        uint32_t *items;
        void (*project)(int32_t *pos, int16_t *xy);
        int32_t (*current)(void);
    };
    struct Marker { unsigned int obj : 4; unsigned int map : 4; int x : 10; int y : 8; int flags : 2; unsigned int pad : 4; };
    extern uint8_t *gTextCamera;
    extern int32_t mapTextHandles[MAP_TEXT_COUNT];
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern uint32_t InterfaceSetMode(uint32_t iface, uint32_t mode);
    extern int16_t gSysInfo;
    extern const struct MapList menuLevelInfo_80146AF8[];
    extern uint32_t mapFlags;
    extern uint8_t *menuPacketBase;
    extern void FlushAllStreamRequests(void);
    extern int sprintf(char *buf, const char *fmt, ...);
    extern char mapFilenameFormat[];
    extern void mapSpriteCallback(int32_t status);
    extern int32_t StreamHogBlock(const char *name, uint32_t destination, uint32_t capacity,
                                  uint32_t context, uint32_t completion);
    extern uint32_t mapStreamingFlags;
    extern void mapLoadingDone(int32_t status);
    extern uint8_t *gPlayerInfo;
    extern struct Marker mapMarkers[];
    extern int32_t ratan2(int32_t y, int32_t x);
    extern int8_t mMapPlayerPointerOffsets[][6];
    extern void EGSDisplayBuildPoly4F(void *quad, uint32_t rgb, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void EGSDisplayAddPoly(void *display, void *poly);
    extern void EGSDisplayBuildLineF(void *line, uint32_t rgb, int32_t xy0, int32_t xy1);
    extern uint32_t iGetShownObjectives(void);
    extern void InterfacePlaceQuad(uint8_t *quad, uint8_t *display, uint32_t pos, int32_t a, int32_t b);
    extern void iDrawInstructions(int32_t which, int32_t detail);

    struct Vec4 { int32_t w[4]; };
    struct Sprite { uint8_t pad[8]; int16_t w; int16_t h; uint8_t rest[32]; };
    struct MapScratch {
        char filename[16];
        int16_t screen[2][2];
        int32_t position[4];
        int32_t offsets[6];
    } scratch;
    uint8_t *display = gTextCamera;
    const struct MapList *map;
    uint8_t *base;
    uint8_t *player;
    int16_t *dir;
    uint8_t *quad;
    uint8_t *line;
    struct Sprite *spr;
    uint32_t *entry;
    uint32_t bits;
    int32_t mask;
    uint32_t xy;
    int32_t mapNumber;
    int32_t i;
    int32_t j;

    for (i = 0; i < sizeof(mapTextHandles) / sizeof(mapTextHandles[0]); i++)
        TextSetStringIntensity(mapTextHandles[i], 0, 0, 0);
    InterfaceSetMode(0, 0);
    map = &menuLevelInfo_80146AF8[gSysInfo];
    if (map->project) {
        if (map->current)
            mapNumber = map->current();
        else
            mapNumber = 1;
    } else
        mapNumber = 0;
    base = menuPacketBase;
    if (!(mapFlags & 0x80)) {
        spr = (struct Sprite *)(base + (0x1dc74 + SF3_PAL_MENU_DELTA_B));
        for (i = 0; i < 2; i++) {
            spr[i].h = 0;
            spr[i].w = 0;
        }
        FlushAllStreamRequests();
        sprintf(scratch.filename, mapFilenameFormat, mapNumber);
        if (!StreamHogBlock(scratch.filename, (uint32_t)(uintptr_t)(base + (0x6c74 + SF3_PAL_MENU_DELTA_B)), MAP_STREAM_CAPACITY, 0,
                            (uint32_t)(uintptr_t)mapSpriteCallback))
            mapStreamingFlags |= 0x80;
        else
            mapLoadingDone(0);
    } else
        mapLoadingDone(-1);
    player = gPlayerInfo;
    *(struct Vec4 *)scratch.position = **(struct Vec4 **)(player + 0xc);
    map->project(scratch.position, scratch.screen[0]);
    mapMarkers[0].flags = 0;
    if (scratch.screen[0][0] > 0)
        mapMarkers[0].flags = 2;
    if (scratch.screen[0][1] < 0)
        mapMarkers[0].flags |= 1;
    mapMarkers[0].x = scratch.screen[0][0];
    mapMarkers[0].y = scratch.screen[0][1];
    dir = *(int16_t **)(*(uint8_t **)(player + 8) + 0xc);
    scratch.position[0] += dir[2] * 2;
    scratch.position[2] += dir[8] * 2;
    map->project(scratch.position, scratch.screen[1]);
    scratch.position[1] = scratch.screen[1][1] - scratch.screen[0][1];
    scratch.position[0] = scratch.screen[1][0] - scratch.screen[0][0];
    {
        int32_t k;
        int32_t a = QuantizeDirection(ratan2(scratch.position[1], scratch.position[0]));
        for (k = 0; k < 6; k++)
            scratch.offsets[k] = mMapPlayerPointerOffsets[a][k];
    }
    quad = base + (0x1df8c + SF3_PAL_MENU_DELTA_B);
    EGSDisplayBuildPoly4F(quad, 0x5cffff, 0, 0, 0, 0);
    EGSDisplayBuildPoly4F(quad + 0x20, 0, 0, 0, 0, 0);
    *(int16_t *)(base + (0x1df90 + SF3_PAL_MENU_DELTA_B)) = 1;
    *(int16_t *)(base + (0x1dfb0 + SF3_PAL_MENU_DELTA_B)) = 2;
    {
        struct MapScratch *workspace = &scratch;
        uint32_t *poly;
#ifdef SF_PS1_MATCHING
        /* Retail retains the scratch base across both arrow packets. */
        __asm__("" : "=r"(workspace) : "0"(workspace));
#endif
        poly = (uint32_t *)quad;
        do {
            poly[4] = ((scratch.screen[0][0] + scratch.offsets[2]) & 0xffff) | ((scratch.screen[0][1] + scratch.offsets[3]) << 16);
            poly[5] = ((scratch.screen[0][0] + scratch.offsets[0]) & 0xffff) | ((scratch.screen[0][1] + scratch.offsets[1]) << 16);
            poly[6] = (uint16_t)scratch.screen[0][0] | ((uint16_t)scratch.screen[0][1] << 16);
            poly[7] = ((scratch.screen[0][0] + scratch.offsets[4]) & 0xffff) | ((scratch.screen[0][1] + scratch.offsets[5]) << 16);
            for (j = 0; j < 6; j++) {
                if (workspace->offsets[j] > 0)
                    workspace->offsets[j]++;
                else if (workspace->offsets[j] < 0)
                    workspace->offsets[j]--;
            }
#ifdef SF_PS1_MATCHING
            /* The vertex stores and link test share the packet base. */
            __asm__("" : "=r"(poly) : "0"(poly));
#endif
            if (poly[0] == 0)
                EGSDisplayAddPoly(display, poly);
            poly += 8;
        } while ((int32_t)(uintptr_t)poly < (int32_t)(uintptr_t)(quad + 0x40));
    }
    for (i = 0; i < 2; i++) {
        line = base + (0x6c40 + SF3_PAL_MENU_DELTA_B) + i * 0x18;
        EGSDisplayBuildLineF(line, 0xf0b4b4, 0x04000400, 0x04000400);
        EGSDisplayAddPoly(display, line);
        *(int16_t *)(line + 4) = 3;
    }
    if (map->count > 0) {
        mask = iGetShownObjectives();
        for (i = 0; i < map->count; i++) {
            entry = &map->items[i];
            bits = *entry;
            if ((mask >> (bits & 0xf)) & 1) {
                quad = base + (i * 64 + (0x1dfcc + SF3_PAL_MENU_DELTA_B));
                EGSDisplayBuildPoly4F(quad, 0xc08000, 0, 0, 0, 0);
                EGSDisplayBuildPoly4F(quad + 0x20, 0, 0, 0, 0, 0);
                *(int16_t *)(quad + 0x24) = 2;
                if ((bits & 0x3ffff00) == 0x1509c00)
                    goto hidden_marker;
                if ((bits & 0xf0) && map->project && ((bits >> 4) & 0xf) != map->current())
                    goto hidden_marker;
                xy = (MAP_X(*entry) & 0xffff) | (MAP_Y(*entry) << 16);
                goto draw_marker;
            hidden_marker:
                xy = 0x04000400;
            draw_marker:
                InterfacePlaceQuad(quad, display, xy, 1, 1);
                InterfacePlaceQuad(quad + 0x20, display, xy, 2, 2);
            }
        }
    }
    iDrawInstructions(9, 10);
}
