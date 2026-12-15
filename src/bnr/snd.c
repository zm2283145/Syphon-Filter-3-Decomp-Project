/* SF3 unit: obj_snd_dispatch | SF3ObjSndDispatch */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_snd.c
 * at aa9b0a06f311a34c3617231b9c03aa0446b95337.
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
#include "sf3/recovered.h"

extern void ObjectIDGetPosition(int16_t id, int32_t *pos);
extern void ObjectBigFireSndStart(void);
extern void ObjectBigFireSndStop(void);
extern int16_t playSong(int32_t bank, int32_t song, void *gobj, int32_t *position)
    __asm__("SysPlaySong");
extern void SysSoundPlayPeriodicSong(int32_t bank, int32_t song, int32_t gobj, int32_t position);
extern void SysStopSong(uint32_t bank, uint32_t song);
/* Retail still supplies the bank/song words on the periodic stop path. */
extern void stopPeriodicWithSong(int32_t bank, int32_t song)
    __asm__("SysSoundStopPeriodicSong");
extern void SOUNDObjInit(uint8_t *info, int32_t value, int32_t kind);

void SF3ObjSndDispatch(uint8_t *msg)
{
    auto inline uint8_t *ObjInfo(int16_t id)
    {
        return gameObjectsInfo + id * 76;
    }
    int32_t pos[3];
    int32_t *pp;
    int32_t type = *(uint16_t *)msg;
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *info = ObjInfo(value);
    int32_t kind = gameObjectsInfo[value * 76 + 0x2A];

    if (type == 16) {
        if (!(info[0x24] & 2)) {
            info[0x24] |= 2;
            ObjectIDGetPosition(value, pos);
            pp = 0;
            if (kind == 6)
                pp = pos;
            if (kind != 0x14) {
                if (!info[0x25])
                    playSong(info[0x26], *(int16_t *)(info + 0x28), 0, pp);
                else
                    SysSoundPlayPeriodicSong(info[0x26], *(int16_t *)(info + 0x28),
                                            0, (int32_t)(uintptr_t)pp);
            } else {
                ObjectBigFireSndStart();
            }
        }
    } else if (type == 17) {
        if (info[0x24] & 2) {
            info[0x24] &= ~2;
            if (kind != 0x14) {
                if (!info[0x25])
                    SysStopSong(info[0x26], *(int16_t *)(info + 0x28));
                else
                    stopPeriodicWithSong(info[0x26], *(int16_t *)(info + 0x28));
            } else {
                ObjectBigFireSndStop();
            }
        }
    } else if (type == 0x27) {
        if (kind != 0x83)
            **(int32_t **)(msg + 0xC) = info[0x24];
    } else if (type == 0x28) {
        if (kind != 0x83) {
            info[0x24] = **(int32_t **)(msg + 0xC) ^ 2;
            SysPostMessage(!(info[0x24] & 2) ? 0x10 : 0x11, 5, value, value, 0, 0, 0, 0);
        }
    } else if (type == 2) {
        SOUNDObjInit(info, value, kind);
    }
}

