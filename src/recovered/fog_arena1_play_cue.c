#include <stdint.h>

typedef struct { uint8_t selection; uint8_t reserved[67]; } ArenaSelection;
typedef struct { int32_t firstCue, cueCount; } ArenaCueGroup;

extern void *arenaPlayer[], *arenaPlayer2[];
extern ArenaSelection arenaSelection[];
extern ArenaCueGroup arenaCueGroups[];
extern uint32_t arenaCuesPlayed;

extern int32_t rand(void);
extern void SysPlayXA(int32_t id, uint8_t *actor, int32_t priority, int32_t unused, int32_t volume);

void SF3FOG_Arena1PlayPlayerCue(void *player, int32_t unusedCue)
{
    int32_t side, cue, i, probes;
    int32_t first, limit, bank;
    uint8_t selection;

    if (player == arenaPlayer[0])
        goto first_player;
    side = -1;
    if (player != arenaPlayer2[0])
        goto choose;
    side = 1;
    goto choose;
first_player:
    side = 0;

choose:
    selection = arenaSelection[side].selection;
    limit = arenaCueGroups[selection].cueCount - 1;
    first = arenaCueGroups[selection].firstCue;
    bank = (side == 0) * 16;
    probes = 0;
    if (first == -1 || rand() % 100 < 35)
        return;

    cue = rand() % limit;
    if (arenaCuesPlayed & (1u << (cue + bank))) {
        uint32_t cueBit = 1;
        int32_t next = cue + 1;
        do {
            cue = next;
            if (cue > limit)
                cue = 0;
            if (probes++ >= limit) {
                for (i = 0; i < limit; ++i)
                    arenaCuesPlayed &= ~(cueBit << (i + bank));
                probes = 0;
                cue = 0;
            }
            if (!(arenaCuesPlayed & (cueBit << (cue + bank))))
                break;
            next = cue + 1;
        } while (1);
    }
    arenaCuesPlayed |= 1u << (cue + bank);
    SysPlayXA(first + cue, 0, 0, 0, 80);
}
