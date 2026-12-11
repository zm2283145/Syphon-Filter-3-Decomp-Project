#include "sf3/recovered.h"

typedef struct {
    uint8_t pad00[20];
    uint8_t active;
} ArenaResultStatus;

typedef struct {
    uint8_t pad00[0xf0];
    SfAddress interface;
    ArenaResultStatus *status;
} ArenaPlayerView;

typedef struct {
    uint8_t pad00[0x20];
    ArenaPlayerView *player;
} ArenaObjectView;

extern ArenaObjectView *arena_result_owner;
extern uint8_t arena_result_done[];

uint8_t SF3FOG_Arena1ClaimResult(ArenaObjectView *object)
{
    ArenaObjectView *owner = arena_result_owner;
    uint8_t result;

    if (!owner) {
        object->player->status->active = 1;
        InterfaceSetMode(object->player->interface, 12);
        InterfaceSetDoneCallback(object->player->interface, (SfAddress)(uintptr_t)arena_result_done);
        arena_result_owner = object;
        result = 1;
    } else {
        result = owner == object;
    }
    return result;
}
