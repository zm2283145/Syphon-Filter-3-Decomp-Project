#include "sf3/recovered.h"

SfAddress snd_FindMIDIBlock(uint32_t id)
{
    SfAddress block = sf3_sound_midi_head;
    while (block != 0 && ((SfMidiNode *)(uintptr_t)block)->id != id)
        block = ((SfMidiNode *)(uintptr_t)block)->next;
    return block;
}
