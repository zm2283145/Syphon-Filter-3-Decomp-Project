#include "sf3/recovered.h"

typedef struct SfLevelMatrixRecord76 {
    uint32_t definition;
    SfMatrixView32 matrix;
    uint8_t rest[40];
} SfLevelMatrixRecord76;

int32_t LevelGetGameObjectMatrix(int32_t index, SfMatrixView32 *output)
{
    int32_t result;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    else {
        result = 1;
        *output = ((const SfLevelMatrixRecord76 *)gameObjectsInfo)[index].matrix;
    }
    return result;
}
