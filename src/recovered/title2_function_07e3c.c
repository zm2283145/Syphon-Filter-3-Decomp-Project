#include "sf2/recovered.h"

/* SF3 retail BIN/TITLE2.OVL +0x7E3C (228 bytes): Title2Function_07E3C. Placeholder offset name; no SF1/SF2
 * name is attested. Multiplayer-chooser teardown: resets the arena/player selectors, deletes the six tally
 * sprites that hold a handle, flushes stream requests, clears the loaded flags, forces the interface off and
 * closes the chooser file. Fresh C from the SF3 disassembly. */
typedef struct SfTallySprite {
    uint8_t unknown_00[20];
    uint8_t r, g, b;
    uint8_t unknown_17[17];
    int32_t handle;
} SfTallySprite;

extern uint8_t *mData;

void Title2Function_07E3C(void)
{
    extern int32_t mMpArenasLoaded;
    extern int32_t mMpPlayersLoaded;
    extern void Title2Function_0B654(int32_t unused, int32_t count);
    extern void Title2Function_0B6E4(int32_t player, int32_t count);
    int32_t i;

    Title2Function_0B654(0, 10);
    Title2Function_0B6E4(0, 12);
    Title2Function_0B6E4(1, 5);
    for (i = 0; i < 6; i++) {
        SfTallySprite *sprite = (SfTallySprite *)(mData + 0x1D048) + i;
        if (sprite->handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)sprite);
    }
    FlushAllStreamRequests();
    mMpArenasLoaded = 0;
    mMpPlayersLoaded = 0;
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x17CE8) = 4075;
    EGSFileClose((SfAddress *)(mData + 0x18CEC));
}

