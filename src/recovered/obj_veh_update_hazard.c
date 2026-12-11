/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_VEH_2668 in
 * src/recovered/bnr_obj_veh.c at aa9b0a06f311a34c3617231b9c03aa0446b95337.
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include <stdint.h>

extern void ParticleFireMove(int16_t index, int32_t *position);
extern void ParticleFireFade(int16_t index);
extern void SF3ObjVehUpdateFire(uint8_t *gobj, int32_t mode, uint8_t flag);
extern void SF3ObjVehPostNearby(uint8_t *player, int32_t *point, uint32_t range);
extern void SysSoundGetSongVolPan(int32_t bank, int32_t song, uint8_t *gobj,
                                 int16_t *volume, int16_t *pan);
extern void SysSoundPlaySongVolPan(int32_t bank, int32_t song,
                                  int16_t volume, int16_t pan);
extern uint8_t gNotKilledByMovingObject, gMultiPlayerFlag;
extern uint8_t *gPlayerInfo, *gPlayer2Info;

void SF3ObjVehUpdateHazard(uint8_t *gobj, uint32_t range, int32_t extra)
{
    int32_t position[3];
    int16_t volume, pan;
    int32_t *source;
    register uint32_t savedRange __asm__("$17") = range;
    register int32_t scale __asm__("$17");
    register uint8_t *info __asm__("$3");
    register int32_t kind __asm__("$3");
    register int32_t *where __asm__("$5");
    register int32_t soundVolume __asm__("$2");

    (void)extra;
    source = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
    position[0] = source[5];
    position[1] = source[6];
    position[2] = source[7];
    position[1] = -position[1];
    kind = gobj[38];
    where = position;
    if (kind == 7)
        ParticleFireMove(*(int16_t *)(gobj + 2), where);
    else if (kind == 17)
        SF3ObjVehUpdateFire(gobj, 0, 1);
    if (gNotKilledByMovingObject) {
        SF3ObjVehPostNearby(gPlayerInfo, position, savedRange);
        if (gMultiPlayerFlag)
            SF3ObjVehPostNearby(gPlayer2Info, position, savedRange);
    }
    info = *(uint8_t **)(gobj + 12);
    if (*(uint32_t *)(info + 0x154) & 2) {
        scale = *(int32_t *)(info + 0x24);
        kind = gobj[38];
        if (kind == 7)
            ParticleFireFade(*(int16_t *)(gobj + 2));
        SysSoundGetSongVolPan(0, 20, gobj, &volume, &pan);
        soundVolume = volume;
        scale >>= 9;
        volume = soundVolume * scale >> 7;
        SysSoundPlaySongVolPan(0, 20, volume, pan);
    }
}
