#include "sf3/recovered.h"

/* gameObjectsInfo and pathInfo are SF2 prototype SYPHON.MAP names. Game
 * object records are 76 bytes; only the path-data word at +0x2c is viewed.
 * The incomplete array type keeps gameObjectsInfo on absolute addressing
 * while pathInfo stays GP-relative, as in retail. */
typedef struct SfGameObjectInfo76 {
    uint8_t unknown_00[0x2c];
    uint32_t path_data;
    uint8_t unknown_30[0x1c];
} SfGameObjectInfo76;

extern SfGameObjectInfo76 *gameObjectsInfoFar[];
extern uint32_t pathInfo;

void npcChangePathData(int32_t index, uint32_t data)
{
    pathInfo = data;
    gameObjectsInfoFar[0][index].path_data = data;
}