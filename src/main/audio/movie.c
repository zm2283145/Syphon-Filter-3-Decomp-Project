/* SF3 unit: doppler_pitch_mod | snd_GetDopplerPitchMod */
#include "sf3/recovered.h"

int32_t snd_GetDopplerPitchMod(int32_t value)
{
    return (value * 3 * 127 * 4) / 741;
}

/* SF3 unit: snd_prepare_movie_sound | snd_PrepareMovieSound */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_system.c, SF2 retail 0x800F877C); names from the SF2 SYPHON.MAP. */

void snd_PrepareMovieSound(int32_t volume, int32_t reverb)
{
    typedef struct SfSpuVolume { int16_t left, right; } SfSpuVolume;
    typedef struct SfSpuExtAttr { SfSpuVolume volume; int32_t reverb; int32_t mix; } SfSpuExtAttr;
    typedef struct SfSpuCommonAttr {
        uint32_t mask;
        SfSpuVolume mvol;
        SfSpuVolume mvolmode;
        SfSpuVolume mvolx;
        SfSpuExtAttr cd;
        SfSpuExtAttr ext;
    } SfSpuCommonAttr;
    void SpuSetCommonAttr(SfSpuCommonAttr *attr);
    SfSpuCommonAttr attr;
    int16_t level;
    attr.mask = 0x3c0;
    attr.cd.reverb = reverb != 0;
    attr.cd.mix = 1;
    level = volume * 0x7fff / 127;
    attr.cd.volume.left = level;
    attr.cd.volume.right = level;
    SpuSetCommonAttr(&attr);
}

/* SF3 unit: snd_amefunctions_needed | snd_AMEFunctionsNeeded */
#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_ame.c, SF2 retail 0x800F87E4); names from the SF2 SYPHON.MAP. */

void snd_AMEFunctionsNeeded(void)
{
    extern uint32_t gLockMasterTick[2];
    extern SfAddress g_sndproc_AMEFunction[2];
    extern uint32_t sf_ame_word_8011F394;
    extern uint8_t snd_AMEFunction[];
    gLockMasterTick[0] = 1;
    g_sndproc_AMEFunction[0] = (SfAddress)(uintptr_t)snd_AMEFunction;
    sf_ame_word_8011F394 = 0;
    ((void (*)(uint32_t, uint32_t))(uintptr_t)snd_AMEFunction)(0, 0);
    gLockMasterTick[0] = 0;
}

/* SF3 unit: snd_ame_function | snd_AMEFunction */
#include "sf3/recovered.h"

/* SF3 MAIN 0x800FDE9C (2472 bytes, plus its 23-entry jump table at 0x8010EAD4). snd_AMEFunction: SF2 prototype
 * SYPHON.MAP name (SF2 0x800F23FC; 989snd, the studio sound driver; game code, gcc-2.8.1-psx). Fresh C written from
 * the SF3 disassembly (m2c draft as a guide; no SF1/SF2 source exists). Called with a null stream by
 * snd_AMEFunctionsNeeded to clear the 16 channel groups; otherwise called by snd_ProcessMIDITick for a 0xF0 0x75 sysex
 * and interprets the AME (adaptive music) command stream up to the 0xF7 terminator: 7- or 14-bit commands for excite /
 * register comparisons with if-skip / else / endif nesting, stopping or starting other streams of the same MIDI block
 * (copying volume, pan and reverb), macro definition and recursive macro calls, channel-group definitions and group
 * mute/unmute by excite or register range, and register set/increment/decrement. Returns 0 when the calling stream was
 * stopped, otherwise the position after the command block. */

// RDATA 0x8010EAD4
typedef struct SfAMEStream {
    uint8_t pad_00[6];
    uint8_t flags;              /* 0x06 */
    uint8_t pad_07[0xD];
    uint8_t *bank;              /* 0x14 */
    uint8_t *start;             /* 0x18 */
    uint8_t *data;              /* 0x1C */
    struct SfAMEBlock *block;   /* 0x20 */
    uint32_t ticks;             /* 0x24 */
    int32_t delta;              /* 0x28 */
    uint8_t pad_2c[0xE];
    int16_t repeats;            /* 0x3A */
    uint8_t volume;             /* 0x3C */
    uint8_t reverb;             /* 0x3D */
    uint16_t pan;               /* 0x3E */
} SfAMEStream;

typedef struct SfAMEBlock {
    uint8_t pad_00[0x10];
    SfAMEStream *streams[1];    /* 0x10 */
} SfAMEBlock;

typedef struct SfAMEGroup {
    uint8_t count;
    uint8_t reg;
    uint8_t channel[16];
    uint8_t lo[16];
    uint8_t hi[16];
    uint8_t unk_32[2];
} SfAMEGroup;

extern int32_t gGlobalExcite;
extern SfAMEGroup gAMEGroups[16];
extern uint8_t gAMERegisters[16];
extern uint8_t *gAMEMacros[];

uint8_t *snd_AMEFunction(SfAMEStream *stream, uint8_t *data)
{
    SfAMEGroup *group;
    int32_t i;
    int32_t skip;
    int32_t done;
    int32_t stop;
    int32_t value;
    int16_t cmd;
    uint8_t *p;

    if (stream == 0) {
        int32_t n;
        int32_t k;

        for (n = 0; n < 16; n++) {
            gAMEGroups[n].count = 0;
            gAMEGroups[n].reg = 0;
            for (k = 0; k < 16; k++) {
                gAMEGroups[n].channel[k] = 0;
                gAMEGroups[n].lo[k] = 0;
                gAMEGroups[n].hi[k] = 0;
            }
            gAMEGroups[n].unk_32[0] = 0;
            gAMEGroups[n].unk_32[1] = 0;
        }
        return (uint8_t *)1;
    }
    p = data;
    skip = 0;
    done = 0;
    stop = 0;
    do {
        if (stream->flags & 8) {
            cmd = *p++;
        } else {
            cmd = (p[0] << 7) | p[1];
            p += 2;
        }
        switch (cmd) {
        case 0:
            if (skip == 0) {
                if (gGlobalExcite < p[0] + 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 1:
            if (skip == 0) {
                if (gGlobalExcite != p[0] + 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 2:
            if (skip == 0) {
                if (gGlobalExcite > p[0] - 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 3:
            if (skip == 0) {
                SfAMEStream *other = stream->block->streams[p[0]];
                if (other == stream) {
                    stop = 1;
                    done = 1;
                    stream->flags |= 2;
                } else {
                    snd_StopMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 4:
            if (skip == 1)
                skip = 2;
            break;
        case 5:
            if (skip == 2)
                skip = 0;
            break;
        case 6:
            if (skip == 0) {
                if (gAMERegisters[p[0]] > p[1] - 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p += 2;
            break;
        case 7:
            if (skip == 0) {
                if (gAMERegisters[p[0]] < p[1] + 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p += 2;
            break;
        case 11:
            gAMEMacros[p[0]] = p + 1;
            p++;
            while (*p != 0xF7)
                p++;
            p++;
            break;
        case 12:
            if (skip == 0) {
                if (snd_AMEFunction(stream, gAMEMacros[p[0]]) == 0) {
                    stop = 1;
                    done = 1;
                    stream->flags |= 2;
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 13:
            if (skip == 0) {
                SfAMEStream *other;
                stream->flags |= 2;
                stop = 1;
                other = stream->block->streams[gAMERegisters[p[0]] - 1];
                done = 1;
                if (other != 0 && other->bank != 0 && !(other->flags & 4)) {
                    other->volume = stream->volume;
                    other->pan = stream->pan;
                    other->reverb = stream->reverb;
                    other->repeats = 0;
                    other->delta = 0;
                    other->ticks = 0;
                    other->data = other->start;
                    other->flags |= 5;
                    snd_ResetControllers((uint8_t *)other);
                    snd_InsertMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 14:
            if (skip == 0) {
                SfAMEStream *other = stream->block->streams[gAMERegisters[p[0]] - 1];
                if (other != 0 && other->bank != 0 && !(other->flags & 4)) {
                    other->volume = stream->volume;
                    other->pan = stream->pan;
                    other->reverb = stream->reverb;
                    other->repeats = 0;
                    other->delta = 0;
                    other->ticks = 0;
                    other->data = other->start;
                    other->flags |= 5;
                    snd_ResetControllers((uint8_t *)other);
                    snd_InsertMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 15:
            if (skip == 0) {
                int32_t g;
                int32_t n;

                g = *p++;
                gAMEGroups[g].reg = *p++;
                n = 0;
                while (*p != 0xF7) {
                    gAMEGroups[g].channel[n] = *p++;
                    gAMEGroups[g].lo[n] = *p++;
                    gAMEGroups[g].hi[n] = *p++;
                    n++;
                }
                gAMEGroups[g].count = n;
                p++;
            } else {
                while (*p != 0xF7)
                    p++;
                p++;
                if (skip == 1)
                    skip = 0;
            }
            break;
        case 16:
            if (skip == 0) {
                group = &gAMEGroups[p[0]];
                if (group->reg == 0)
                    value = gGlobalExcite;
                else
                    value = gAMERegisters[group->reg - 1];
                for (i = 0; i < gAMEGroups[p[0]].count; i++) {
                    if (gAMEGroups[p[0]].lo[i] - 1 < value && value < gAMEGroups[p[0]].hi[i] + 1)
                        snd_UnmuteMIDIChannel((uint8_t *)stream, gAMEGroups[p[0]].channel[i]);
                    else
                        snd_MuteMIDIChannel((uint8_t *)stream, gAMEGroups[p[0]].channel[i]);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 17:
            if (skip == 0) {
                SfAMEStream *other;
                stop = 1;
                stream->flags |= 2;
                other = stream->block->streams[p[0]];
                done = 1;
                if (other != 0 && other->bank != 0 && !(other->flags & 4)) {
                    other->volume = stream->volume;
                    other->pan = stream->pan;
                    other->reverb = stream->reverb;
                    other->repeats = 0;
                    other->delta = 0;
                    other->ticks = 0;
                    other->data = other->start;
                    other->flags |= 5;
                    snd_ResetControllers((uint8_t *)other);
                    snd_InsertMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 18:
            if (skip == 0) {
                SfAMEStream *other = stream->block->streams[p[0]];
                if (other != 0 && other->bank != 0 && !(other->flags & 4)) {
                    other->volume = stream->volume;
                    other->pan = stream->pan;
                    other->reverb = stream->reverb;
                    other->repeats = 0;
                    other->delta = 0;
                    other->ticks = 0;
                    other->data = other->start;
                    other->flags |= 5;
                    snd_ResetControllers((uint8_t *)other);
                    snd_InsertMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 19:
            if (skip == 0) {
                gAMERegisters[p[0]] = p[1];
            } else if (skip == 1) {
                skip = 0;
            }
            p += 2;
            break;
        case 20:
            if (skip == 0) {
                if (gAMERegisters[p[0]] < 0x7F)
                    gAMERegisters[p[0]]++;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 21:
            if (skip == 0) {
                if (gAMERegisters[p[0]] != 0)
                    gAMERegisters[p[0]]--;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 22:
            if (skip == 0) {
                if (gAMERegisters[p[0]] != p[1])
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p += 2;
            break;
        }
        if (*p == 0xF7)
            done = 1;
    } while (!done);
    if (stop)
        return 0;
    return p;
}

/* SF3 unit: sound_global_excite | snd_GetGlobalExcite snd_SetGlobalExcite */
#include "sf3/recovered.h"

extern int32_t sf3_sound_excite_word;

void snd_SetGlobalExcite(int32_t value)
{
    if (value >= 128)
        value = 127;
    if (value < 0)
        value = 0;
    sf3_sound_excite_word = value;
}

int32_t snd_GetGlobalExcite(void)
{
    return sf3_sound_excite_word;
}

