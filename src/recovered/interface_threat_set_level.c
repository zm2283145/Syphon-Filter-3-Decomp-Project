#include <stdint.h>

typedef struct ThreatTargetIdView {
    int16_t target;
} ThreatTargetIdView;

typedef struct ThreatLevelView {
    uint8_t pad00[232];
    int32_t level;
} ThreatLevelView;

extern uint8_t *gameObjectsInfo;
extern int16_t gInterfaceHighlightSlot;
extern uint8_t *gPlayerInfo;
extern uint8_t *gPlayer2Info;
extern uint8_t gMultiPlayerFlag;
extern uint32_t iFadeColor(uint32_t color, uint32_t target);

int32_t iInterfaceThreatSetLevel(uint8_t *threat)
{
    uint8_t *obj = *(uint8_t **)threat;
    int16_t id = *(int16_t *)(obj + 2);
    int16_t kind = gameObjectsInfo[id * 76 + 42];
    int32_t level = 0;
    int32_t target;

    if (!(obj[39] & 0x10)) {
        switch (kind) {
        case 11:
            level = id == gInterfaceHighlightSlot ? 4096 : 2048;
            break;
        default:
            if (obj[38] == 2 || kind == 24) {
                target = (*(ThreatTargetIdView **)(obj + 20))->target;
                if (target == *(int16_t *)(gPlayerInfo + 2))
                    goto target_level;
                if (!gMultiPlayerFlag)
                    goto color;
                if (target != *(int16_t *)(gPlayer2Info + 2))
                    goto color;
target_level:
                /* Retail reloads the record pointer after comparing the target IDs. */
                level = (*(ThreatLevelView * volatile *)(obj + 20))->level & 0xFFFF3FFF;
                if ((uint32_t)level > 4096)
                    level = (level > 4096) << 12;
            }
            break;
        }
    } else {
        level = -1;
    }
color:
    *(int32_t *)(threat + 4) = level;
    if (level < 0) {
        level = 0xFA6464;
        switch (kind) {
        case 107:
            if (obj[0] == 0)
                level = 0xFF;
            break;
        }
    } else if (level < 1363) {
        level *= 768;
        level /= 4096;
        level = 0xFF00 | (uint8_t)level;
    } else if (level < 2727) {
        level = (level - 1363) * 768;
        level /= 4096;
        level = 0xFF | ((uint8_t)~level << 8);
    } else {
        level = 0xFF;
    }
    *(uint32_t *)(threat + 20) = iFadeColor(*(uint32_t *)(threat + 20), level) | 0x28000000;
    return *(int32_t *)(threat + 4);
}
