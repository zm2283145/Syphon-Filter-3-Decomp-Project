#include "sf3/recovered.h"

typedef struct {
    uint8_t reserved[2];
    int16_t id;
} ArenaActor;

typedef struct {
    int32_t count;
    int16_t reserved[16];
    int16_t hotboxes[16];
    int16_t lookup[16];
} ArenaHotboxes;

extern ArenaActor *arenaPlayer[], *arenaPlayer2[];
extern uint8_t arenaMultiplayer[];
extern ArenaHotboxes arenaPlayerHotboxes[], arenaOtherHotboxes[];
extern uint32_t arenaPlayerText[], arenaOtherText[];

extern void HotboxIDMatchToObjectID(int32_t, int16_t *);
extern uint32_t TextIsStringShowing(uint32_t);
extern void TextRemoveString(uint32_t);

void SF3FOG_Arena1ClearInteraction(int32_t id)
{
    ArenaHotboxes *hotboxes;
    uint32_t *strings, *current;
    int32_t count, i;

    if (id == arenaPlayer[0]->id)
        goto player_hotboxes;
    if (!arenaMultiplayer[0])
        goto other_hotboxes;
    hotboxes = (ArenaHotboxes *)((uint8_t *)arenaOtherHotboxes +
                (id == arenaPlayer2[0]->id ? 0xB28 : 0));
    goto clear_hotboxes;
other_hotboxes:
    hotboxes = arenaOtherHotboxes;
    goto clear_hotboxes;
player_hotboxes:
    hotboxes = arenaPlayerHotboxes;

clear_hotboxes:
    count = hotboxes->count;
    for (i = 0; i < count; ++i) {
        HotboxIDMatchToObjectID(hotboxes->hotboxes[i], &hotboxes->lookup[i]);
        SysPostMessage(17, 5, id, hotboxes->hotboxes[i], id, 0, 0, 0);
    }
    hotboxes->count = 0;

    if (id == arenaPlayer[0]->id)
        goto player_text;
    if (!arenaMultiplayer[0])
        goto other_text;
    strings = arenaOtherText + (id == arenaPlayer2[0]->id ? 0xB28 / sizeof(*strings) : 0);
    goto clear_text;
other_text:
    strings = arenaOtherText;
    goto clear_text;
player_text:
    strings = arenaPlayerText;

clear_text:
    for (i = 0, current = strings; i < 41; ++i, ++current) {
        if (TextIsStringShowing(*current))
            TextRemoveString(*current);
    }
}
