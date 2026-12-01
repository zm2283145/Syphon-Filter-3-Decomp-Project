#include "sf3/recovered.h"

void SysChangeLevel(int32_t level, uint32_t no_continue, uint32_t pushing)
{
    SfRectangleView rectangle = sf3_change_clear_rectangle;
    char sound_name[32];
    uint8_t sound_result[32];
    char fog_name[80];
    SfAddress heap;

    ClearImage(&rectangle, 0, 0, 0);
    DrawSync(0);
    if ((uint32_t)level >= 39)
        level = 0;
    gContinueLevel[0] = 0;
    sf3_level_index[0] = (int16_t)level;
    if (level >= 29)
        sf3_change_multiplayer[0] = 1;
    else
        sf3_change_multiplayer[0] = 0;
    sprintf(fog_name, sf3_change_fog_format,
            sf3_level_index[0] >= 19 ?
                &sf3_change_fog_secondary : &sf3_change_fog_primary,
            (const char *)(uintptr_t)sf3_level_names[sf3_level_index[0]]);
    EGSFileOpenFog(fog_name);
    SysLoadOverlay(sf3_change_overlay_name, sf3_heap_origin, 0);
    EGSMemSetHeap(gLevelStartHeap[0]);
    sprintf(sound_name, sf3_change_sound_format,
            (const char *)(uintptr_t)sf3_level_names[sf3_level_index[0]]);
    sf3_change_init_sound(sound_name, 0, sound_result, 0);
    heap = EGSMemGetHeap();
    gLevelPostSoundHeap[0] = heap;
    sf3_change_clear_heap(heap);
    if (pushing)
        SysStatePush(12);
    else
        SysHalt(4);
    gContinueLevel[0] = !no_continue;
}
