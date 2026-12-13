/*
 * Adapted from Syphon-Filter-2-Decomp-Project, OBJ_VEH_27D8 in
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
extern int32_t movementGobjIsStopMovingAndRotating(uint8_t *object);
extern void ObjectMedFireSndStop(uint8_t *object);
extern void MovementRemoveGobj(uint8_t *object);
extern void SF3ObjVehUpdateHazard(uint8_t *object, uint32_t range, int32_t extra);
extern void SF3ObjVehStartFireSound(uint8_t *object);
extern void SF3ObjVehStopFireSound(uint8_t *object);
extern void SF3ObjVehStartLinkedFire(uint8_t *object, int32_t flags);

void SF3ObjVehFinishMovement(uint8_t *object, int32_t flags, uint8_t *done,
                             uint32_t range, int32_t extra)
{
    SF3ObjVehUpdateHazard(object, range, extra);
    if ((uint8_t)movementGobjIsStopMovingAndRotating(object)) {
        if (object[38] == 7) {
            int32_t fire = *(int16_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 72);
            if (fire != -1) {
                uint8_t *flame = gGobjArray[fire];
                flame[0] &= ~0x40;
                ObjectMedFireSndStop(flame);
            }
        } else if (object[38] == 17) {
            SF3ObjVehStopFireSound(object);
        }
        if (object[0] & 0x40) {
            if (object[38] != 7)
                SF3ObjVehStartFireSound(object);
            else
                SF3ObjVehStartLinkedFire(object, flags);
        }
        MovementRemoveGobj(object);
        object[0] &= ~8;
        object[36] |= 0x80;
        *done = 1;
    }
}
