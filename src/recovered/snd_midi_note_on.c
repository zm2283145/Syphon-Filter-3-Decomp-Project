#include "sf3/recovered.h"

/* SF3 MAIN 0x8010128C (1004 bytes). snd_MIDINoteOn: SF2 prototype SYPHON.MAP name (989snd, the studio sound driver;
 * game code, gcc-2.8.1-psx). Port of SF2 claude/sf2-match-main 10ddc48 snd_MIDINoteOn
 * (src/recovered/sf2_claude_main_r17.c, SF2 0x800FE4F8, 1004 bytes), unchanged; SF3 symbol addresses only. 989snd MIDI
 * note-on for a track: collects the tones of the channel's program for the note, then under the voice-allocator lock
 * allocates a voice per tone, builds the voice parameters (volumes from bank volume * track volume and velocity *
 * channel volume over 127 with the channel pan + track pan wrapped at 360, the program entry and tone pan data; pitch
 * from the channel bend with the tone's bend ranges, fine tune, VAG, ADSR, priority, group, velocity) and keys it on.
 * The channel arrays are indexed as trk + (ch << 1). Fresh C */
void snd_MIDINoteOn(uint8_t *trk)
{
    typedef struct SfVoiceParams {
        int16_t vol_l_00;
        int16_t vol_r_02;
        int16_t chan_04;
        int16_t note_06;
        int32_t zero_08;
        int16_t pitch_0c;
        int16_t fine_0e;
        int32_t vag_10;
        int32_t loop_14;
        uint16_t adsr1_18;
        uint16_t adsr2_1a;
        int32_t priority_1c;
        int32_t zero_20;
        int32_t group_24;
        uint8_t *tone_28;
        uint8_t *prog_2c;
        uint8_t vel_30;
        uint8_t pad_31[7];
    } SfVoiceParams;
    extern int32_t snd_CollectTones(uint8_t *bank, int32_t prog, int32_t note, uint8_t **out);
    extern int32_t snd_LockVoiceAllocator(int32_t needs);
    extern void snd_UnlockVoiceAllocator(void);
    extern int32_t snd_StartVoiceAllocation(int32_t priority, uint8_t *owner, int32_t proc);
    extern void snd_FinishVoiceAllocation(int32_t voice, SfVoiceParams *info, int32_t key_on);
    extern void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                                int32_t d, int32_t e, int16_t *out);
    uint8_t *tones[16];
    SfVoiceParams params;
    int32_t ch;
    int32_t prog;
    int32_t count;
    uint8_t note;
    uint8_t vel;
    int32_t i;
    int32_t voice;
    int32_t pan;
    int32_t bend;
    int32_t t;
    int32_t n;
    int32_t f;

    ch = trk[7] & 0xf;
    prog = (trk + ch)[0x44];
    note = (*(uint8_t **)(trk + 0x1c))[0];
    vel = (*(uint8_t **)(trk + 0x1c))[1];
    count = snd_CollectTones(*(uint8_t **)(trk + 0x14), prog, note, tones);
    if (snd_LockVoiceAllocator(0)) {
        for (i = 0; i < count; i++) {
            voice = snd_StartVoiceAllocation(tones[i][0], trk, 0);
            if (voice != -1) {
                tones[i][0x10] = voice;
                params.vol_l_00 = 0;
                params.vol_r_02 = 0;
                pan = *(int16_t *)(trk + (ch << 1) + 0x64) + *(int16_t *)(trk + 0x3e);
                if (pan >= 360)
                    pan -= 360;
                snd_MakeVolumes(*(int16_t *)(*(uint8_t **)(trk + 0x14) + 0x12) * trk[0x3c] / 127,
                                vel * (trk + ch)[0x54] / 127, pan,
                                (*(uint8_t **)(*(uint8_t **)(trk + 0x14) + 0x24) + prog * 8)[1],
                                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(trk + 0x14) + 0x24) + prog * 8 + 2),
                                tones[i][1], *(int16_t *)(tones[i] + 4), &params.vol_l_00);
                params.chan_04 = ch;
                params.tone_28 = tones[i];
                params.note_06 = note;
                bend = *(int16_t *)(trk + (ch << 1) + 0x84);
                if (bend == 0x2000) {
                    params.pitch_0c = note << 8;
                } else {
                    bend -= 0x2000;
                    if (bend < 0) {
                        t = tones[i][8] * bend;
                        n = t / 8192;
                        f = (t - n * 8192) * 127 / 8192 + 128;
                        n += note;
                        if (f < 128)
                            n--;
                        else
                            f = 0;
                    } else {
                        int32_t u = tones[i][9] * bend;
                        n = u / 8064;
                        f = u % 8064 / 8064 * 127;
                        n += note;
                    }
                    params.pitch_0c = (n << 8) | f;
                }
                params.fine_0e = (tones[i][2] << 8) | tones[i][3];
                params.vag_10 = *(int32_t *)(tones[i] + 0x14);
                params.adsr1_18 = *(uint16_t *)(tones[i] + 0xa);
                params.adsr2_1a = *(uint16_t *)(tones[i] + 0xc);
                params.priority_1c = tones[i][0];
                params.zero_20 = 0;
                params.group_24 = trk[0x3d];
                params.vel_30 = vel;
                params.prog_2c = *(uint8_t **)(*(uint8_t **)(trk + 0x14) + 0x24) + prog * 8;
                params.loop_14 = *(uint16_t *)(tones[i] + 0xe) & 1;
                params.zero_08 = 0;
                snd_FinishVoiceAllocation(voice, &params, 1);
            }
        }
        snd_UnlockVoiceAllocator();
    }
}
