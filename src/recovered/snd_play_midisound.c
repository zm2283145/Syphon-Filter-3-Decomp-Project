#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_midi.c, SF2 retail 0x800FDA4C); names from the SF2 SYPHON.MAP. */

int32_t snd_PlayMIDISound(uint8_t *sound, int32_t volume, int32_t pan)
{
    uint8_t *stream = snd_GetRealMIDIStream(sound);
    uint16_t controller;
    if (stream == 0 || *(SfAddress *)(stream + 0x14) == 0)
        return -1;
    if (volume == -1)
        sound[0x12] = sound[0x13];
    else if (volume != -2)
        sound[0x12] = volume;
    if (pan == -1)
        *(uint16_t *)(sound + 0x14) = *(uint16_t *)(sound + 0x16);
    else if (pan != -2)
        *(uint16_t *)(sound + 0x14) = pan;
    stream[0x3c] = sound[0x12];
    *(uint16_t *)(stream + 0x3e) = *(uint16_t *)(sound + 0x14);
    stream[0x3d] = sound[0x18];
    controller = *(uint16_t *)(sound + 0x10);
    *(uint32_t *)(stream + 0x28) = 0;
    *(uint32_t *)(stream + 0x24) = 0;
    *(SfAddress *)(stream + 0x1c) = *(SfAddress *)(stream + 0x18);
    stream[6] |= 5;
    *(uint16_t *)(stream + 0x3a) = controller;
    snd_ResetControllers(stream);
    snd_InsertMIDI(stream);
    return 1;
}
