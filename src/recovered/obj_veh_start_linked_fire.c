/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_VEH_22E4 in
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

extern uint8_t *gameObjectsInfo;
extern uint8_t **gGobjArray;
extern void ObjectSmallFireSndStart(uint8_t *object);
extern void SF3ObjVehStartFireSound(uint8_t *object);
struct VehicleSpawnObject;
extern void SF3ObjVehSpawnLinkedFire(const struct VehicleSpawnObject *object);

void SF3ObjVehStartLinkedFire(uint8_t *object, int32_t flags)
{
    if (!(flags & 8)) {
        int32_t index = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 72);
        if (index != -1) {
            uint8_t *fire = gGobjArray[index];
            *(int16_t *)(*(uint8_t **)(fire + 24) + 8) = 1;
            fire[39] &= ~2;
            ObjectSmallFireSndStart(fire);
        } else {
            SF3ObjVehStartFireSound(object);
        }
    } else {
        SF3ObjVehSpawnLinkedFire((const struct VehicleSpawnObject *)object);
    }
}
