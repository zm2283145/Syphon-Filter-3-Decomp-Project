/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/bnr_obj_door.c
 * (OBJ_DOOR_0A58), blob a4a83e881ff2b25b86b40e9ad5e7208bf54d0ad3.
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

extern int16_t ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t d,
                              int32_t song, int32_t object, int32_t e);

void SF3ObjDoorStartSongs(uint8_t *gobj, int32_t a, int32_t b)
{
    if (!(gobj[0] & 2))
        ObjectPlaySong(a, b, 0, 0, 4, (int32_t)(uintptr_t)gobj, 0);
    else
        ObjectPlaySong(a, b, 0, -1, -1, (int32_t)(uintptr_t)gobj, 0);
    ObjectPlaySong(a, b, 1, -1, -1, (int32_t)(uintptr_t)gobj, 0);
}
