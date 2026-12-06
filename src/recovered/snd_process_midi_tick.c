#include "sf3/recovered.h"

/* SF3 MAIN 0x80100B2C (1816 bytes). snd_ProcessMIDITick: SF2 prototype SYPHON.MAP name (SF2 0x800F70D4; 989snd, the
 * studio sound driver; game code, gcc-2.8.1-psx). Fresh C written from the SF3 disassembly (m2c draft as a guide; no
 * SF1/SF2 source exists). Once per sound tick, unless already running (D_8012219C) or MIDI playback is paused (then it
 * only flags gMIDITickSuspended), walks gMIDIPlayList: a stream that is being started (flag 1) gets its pulses-per-
 * tick from the tempo and PPQ and its first delta; otherwise its tick counter counts down. While the counter is zero
 * it reads the next MIDI event (with running status): meta 0x2F (loop/end of track, chaining to the stream's follow-on
 * sound), meta 0x51 (tempo), sysex 0x75 (AME hook through g_sndproc_AMEFunction), note off/on (mute mask), controllers
 * 0 (bank), 7 (volume), 10 (pan), 64 (damper), program change, channel pressure and pitch bend, then the next delta in
 * 1/100 pulses with the fractional remainder carried in the accumulator. Ended streams are stopped. */

typedef struct SfMIDIStream {
    uint8_t pad_00[6];
    uint8_t flags;              /* 0x06 */
    uint8_t status;             /* 0x07 running status */
    uint8_t pad_08[0xC];
    uint8_t *bank;              /* 0x14 */
    uint8_t *start;             /* 0x18 */
    uint8_t *data;              /* 0x1C */
    uint8_t pad_20[4];
    uint32_t ticks;             /* 0x24 */
    int32_t delta;              /* 0x28 */
    uint32_t tempo;             /* 0x2C */
    int32_t ppt;                /* 0x30 */
    int32_t accum;              /* 0x34 */
    int16_t ppq;                /* 0x38 */
    int16_t repeats;            /* 0x3A */
    uint8_t pad_3c[4];
    int16_t mute;               /* 0x40 */
    uint16_t damper;            /* 0x42 */
    uint8_t program[16];        /* 0x44 */
    uint8_t volume[16];         /* 0x54 */
    int16_t pan[16];            /* 0x64 */
    uint8_t pad_84[0x20];
    struct SfMIDIStream *next;  /* 0xA4 */
    uint8_t *sound;             /* 0xA8 */
} SfMIDIStream;

extern SfMIDIStream *gMIDIPlayList;
extern uint32_t gPauseMIDIPlayback;
extern uint32_t gMIDITickSuspended;
extern uint8_t *(*g_sndproc_AMEFunction)(SfMIDIStream *stream, uint8_t *data);
extern uint32_t D_8012219C;
extern int32_t gMicsPerTick;
extern int32_t snd_PlayMIDISound(uint8_t *sound, int32_t volume, int32_t pan);
extern void snd_StopMIDI(SfMIDIStream *stream);
extern void snd_MIDINoteOn(SfMIDIStream *stream);
extern void snd_MIDINoteOff(SfMIDIStream *stream);
extern void snd_ReleaseDamper(SfMIDIStream *stream);
extern void snd_PitchBend(SfMIDIStream *stream);
extern uint8_t *snd_FindBankByNum(uint8_t num);
extern int16_t snd_MIDITo360Pan(uint8_t pan);

void snd_ProcessMIDITick(void)
{
    SfMIDIStream *stream;
    SfMIDIStream *next;
    uint8_t *bank;
    uint32_t len;
    int32_t done;
    int32_t stop;
    int32_t delta;
    uint32_t tempo;

    if (D_8012219C)
        return;
    if (gPauseMIDIPlayback) {
        gMIDITickSuspended = 1;
        return;
    }
    D_8012219C = 1;
    gMIDITickSuspended = 0;
    stream = gMIDIPlayList;
    while (stream) {
        if (stream->flags & 1) {
            stream->ppt = (gMicsPerTick * 1000) / (stream->tempo / (int16_t)(stream->ppq / 10));
            stream->status = 0;
            delta = ReadVarLen(stream->data, &len) * 100;
            stream->ticks = (stream->tempo * (delta / 100) / stream->ppq + (gMicsPerTick - 1)) / gMicsPerTick;
            stream->delta = delta;
            stream->accum = 0;
            stream->data += len;
            stream->flags &= ~1;
        } else {
            stream->ticks--;
        }
        done = 0;
        stop = 0;
        while (!done && stream->ticks == 0) {
            if ((int8_t)*stream->data < 0) {
                stream->status = *stream->data;
                stream->data++;
            }
            if (stream->status == 0xFF) {
                switch (*stream->data) {
                case 0x2F:
                    if (--stream->repeats != 0) {
                        stream->data = stream->start;
                        if (stream->repeats < 0)
                            stream->repeats = 0;
                    } else {
                        stop = 1;
                        if (stream->sound)
                            snd_PlayMIDISound(stream->sound, -2, -2);
                        done = 1;
                    }
                    break;
                case 0x51:
                    stream->data += 2;
                    tempo = (stream->data[0] << 16) | (stream->data[1] << 8) | stream->data[2];
                    stream->tempo = tempo;
                    stream->data += 3;
                    stream->ppt = (gMicsPerTick * 1000) / (tempo / (int16_t)(stream->ppq / 10));
                    break;
                }
            } else if (stream->status == 0xF0) {
                if (*stream->data == 0x75 && g_sndproc_AMEFunction) {
                    stream->data++;
                    stream->data = g_sndproc_AMEFunction(stream, stream->data);
                    if (stream->data == 0) {
                        stop = 1;
                        if (stream->sound)
                            snd_PlayMIDISound(stream->sound, -2, -2);
                        done = 1;
                    } else {
                        stream->data++;
                    }
                } else {
                    while (*stream->data != 0xF7)
                        stream->data++;
                    stream->data++;
                }
            } else {
                switch (stream->status & 0xF0) {
                case 0x80:
                    snd_MIDINoteOff(stream);
                    stream->data += 2;
                    break;
                case 0x90:
                    if (stream->data[1] == 0)
                        snd_MIDINoteOff(stream);
                    else if (!((stream->mute >> (stream->status & 0xF)) & 1))
                        snd_MIDINoteOn(stream);
                    stream->data += 2;
                    break;
                case 0xD0:
                    snd_MIDINoteOff(stream);
                    stream->data++;
                    break;
                case 0xE0:
                    snd_PitchBend(stream);
                    stream->data += 2;
                    break;
                case 0xB0:
                    switch (stream->data[0]) {
                    case 0:
                        bank = snd_FindBankByNum(stream->data[1]);
                        if (bank == 0)
                            done = stop = 1;
                        else
                            stream->bank = bank;
                        break;
                    case 7:
                        stream->volume[stream->status & 0xF] = stream->data[1];
                        break;
                    case 0xA:
                        stream->pan[stream->status & 0xF] = snd_MIDITo360Pan(stream->data[1]);
                        break;
                    case 0x40:
                        if (stream->data[1] >= 0x40)
                            stream->damper |= 1 << (stream->status & 0xF);
                        else
                            snd_ReleaseDamper(stream);
                        break;
                    }
                    stream->data += 2;
                    break;
                case 0xC0:
                    stream->program[stream->status & 0xF] = stream->data[0];
                    stream->data++;
                    break;
                }
            }
            if (!done) {
                stream->delta = ReadVarLen(stream->data, &len) * 100 + stream->accum;
                if (stream->delta < 0 || stream->delta < stream->ppt / 2) {
                    stream->accum = stream->delta;
                    stream->delta = 0;
                }
                if (stream->delta) {
                    stream->ticks = (stream->tempo * (stream->delta / 100) / stream->ppq + (gMicsPerTick - 1)) / gMicsPerTick;
                    stream->accum = stream->delta - stream->ppt * stream->ticks;
                }
                stream->data += len;
            }
        }
        if (stop) {
            next = stream->next;
            snd_StopMIDI(stream);
            stream = next;
        } else {
            stream = stream->next;
        }
    }
    D_8012219C = 0;
}
