#include <stdint.h>

/* main: SF2 prototype SYPHON.MAP name (port of the SF2 agent source sf2_main.c with the SF3
 * changes: sets ssScriptFlag2, the multiplayer record block is 196 bytes and its first option byte
 * starts at 0, and gLanguage (the byte SF2 used as gCurrentDisc) is reset to -1). gcc emits the SDK
 * __main call itself. AUTHORED names (no MAP symbol): sf_main_cheat_available_801223a4,
 * sf_main_default_player_name_80121b60, MainLoop (SF2 counterpart name of 0x80029FB8). */
typedef struct { char s[5]; } SfMpName;
typedef struct {
    SfMpName name;
    uint8_t pad05[3];
    uint32_t flags0 : 8;
    uint32_t flags8 : 1;
    uint32_t options : 3;
    uint32_t flags12 : 4;
    uint32_t value : 8;
    uint32_t flags24 : 8;
    uint8_t rest[56];
} SfMpPlayer;
typedef struct {
    SfMpPlayer player[2];
    uint8_t a;
    uint8_t b;
    uint8_t pad[2];
    uint8_t flags;
    uint8_t pad2[55];
} SfMpGameInfo;

extern SfMpGameInfo gMpGameInfo;
extern char sf_main_default_player_name_80121b60[5] __attribute__((aligned(4)));
extern uint8_t ssScriptFlag2;
extern void EGSMiscMemset(uint32_t *dst, int value, int size);
extern int ResetCallback(void);
extern void EGSDeviceSetVideoType(int32_t type);
extern void MainLoop(void);

int main(void)
{
    extern uint8_t sf_main_cheat_available_801223a4[];
    extern int8_t gLanguage_a[] __asm__("gLanguage");
    SfMpPlayer *p;
    int32_t *def;
    int i;

    ssScriptFlag2 = 1;
    sf_main_cheat_available_801223a4[0] = 0;
    EGSMiscMemset((uint32_t *)&gMpGameInfo, 0, sizeof(gMpGameInfo));
    gMpGameInfo.a = 0;
    gMpGameInfo.b = 10;
    gMpGameInfo.flags |= 1;
    gMpGameInfo.flags &= ~2;
    for (i = 0, def = (int32_t *)sf_main_default_player_name_80121b60; i < 2; i++) {
        p = &gMpGameInfo.player[i];
        __builtin_memcpy(p, def, 5);
        p->flags0 = 0;
        p->options = 7;
        p->value = 100;
    }
    ResetCallback();
    EGSDeviceSetVideoType(0);
    gLanguage_a[0] = -1;
    MainLoop();
    return 0;
}
