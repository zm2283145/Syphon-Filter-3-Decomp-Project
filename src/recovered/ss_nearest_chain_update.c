#include <stdint.h>

typedef struct {
    uint8_t pad00[48];
    int32_t next;
    uint8_t pad34[24];
} ChainObjectInfo;

extern ChainObjectInfo *gameObjectsInfo;
extern uint8_t *gPlayerInfo[];
extern int16_t ssScriptSelectedItem;
extern int16_t ssNearestChainId;
extern int16_t ssNearestChainPrevId;
extern uint8_t ssNearestChainValid;
extern int16_t ssNearestChainDistance;
extern int32_t ObjectIDGetFuzzyXZDistance(int32_t first, int32_t second);
extern void ObjectRadarRemove(int32_t id);

void ssNearestChainObjectUpdate(uint16_t id)
{
    uint16_t current = id;
    int16_t nearest = -1;
    int16_t bestDistance = 666;
    uint16_t first = id;
    uint16_t playerId;
    int32_t distance;
    uint32_t index, scaled;

    ssNearestChainPrevId = ssNearestChainId;
    ssNearestChainId = -1;
    playerId = *(uint16_t *)(gPlayerInfo[0] + 2);
    while ((int16_t)current != -1) {
        distance = ObjectIDGetFuzzyXZDistance((int16_t)current, (int16_t)playerId) >> 5;
        index = current;
        scaled = index << 2;
        if (distance < bestDistance) {
            bestDistance = distance;
            nearest = current;
        }
        /* Start the native 76-byte stride before the distance comparison. */
        current = ((ChainObjectInfo *)((uint8_t *)gameObjectsInfo +
                   (((scaled + index) << 2) - index) * 4))->next;
    }
    if (ssScriptSelectedItem == 0) {
        current = first;
        while ((int16_t)current != -1) {
            ObjectRadarRemove(current);
            current = gameObjectsInfo[current].next;
        }
    }
    if (nearest != -1) {
        ssNearestChainValid = 1;
        ssNearestChainId = nearest;
        ssNearestChainDistance = bestDistance;
    }
}
