/* Adapted from SF2 src/recovered/sf2_collision_two_faces.c.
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

int32_t iCollisionGobj2Faces(uint8_t *gobj)
{
    typedef struct Detector {
        uint8_t pad000[48];
        int32_t origin[4];
        uint8_t pad040[64];
        int32_t position[4];
        uint8_t pad090[160];
        int32_t resultOrigin[4];
        int32_t resultPosition[4];
        int32_t displacement[4];
        uint8_t pad160[4];
        int32_t faceCount;
        uint8_t **faces;
    } Detector;
    typedef struct CollideInfo {
        uint8_t type;
        uint8_t pad001[287];
        Detector *current, *alternate, *preferred;
        uint8_t pad12c[4];
        Detector *secondary;
    } CollideInfo;
    typedef struct Runtime {
        struct Vec4 { int32_t x, y, z, pad; } origin;
        uint8_t pad010[64];
        struct Vec4 position;
        uint8_t pad060[256];
        CollideInfo *collision;
    } Runtime;
    typedef struct {
        uint8_t pad000[12];
        Runtime *runtime;
    } Object;
    extern int32_t iCollisionGobjUpdateDetectorsInfo(uint8_t *);
    extern int32_t iCollisionGobjUpdateStiffDetectorInfo(uint8_t *, uint8_t);
    extern void CollisionGobjSetPushDetector(uint8_t *, int32_t);
    extern void MovementGobjUpdateVelocity(char *, unsigned char, unsigned char);
    extern int32_t CollisionPhysicsGobj_DetectorMotion(uint8_t *, int32_t, uint8_t *, uint8_t **, int32_t);
    extern void CollisionGobjStiffDetector2Faces(Object *, Detector *, int32_t, uint8_t **, int32_t *);
    Object *object = (Object *)gobj;
    CollideInfo *collision = object->runtime->collision;
    Detector *detector, *current;
#ifdef SF_PS1_MATCHING
    register Detector *selected __asm__("$5");
#else
    Detector *selected;
#endif
    struct Vec4 origin, position;
    uint32_t disabled;

    iCollisionGobjUpdateDetectorsInfo((uint8_t *)object);
    iCollisionGobjUpdateStiffDetectorInfo((uint8_t *)object, 1);
    detector = collision->current;
    if (detector && object->runtime->collision->type == 3)
        CollisionPhysicsGobj_DetectorMotion((uint8_t *)object, 0, (uint8_t *)detector,
                                           detector->faces, detector->faceCount);
    detector = collision->secondary;
    if (detector)
        CollisionPhysicsGobj_DetectorMotion((uint8_t *)object, 0, (uint8_t *)detector,
                                           detector->faces, detector->faceCount);
    MovementGobjUpdateVelocity((char *)object, 1, 0);
    if (object->runtime->collision->type == 3) {
        if (!collision->alternate)
            CollisionGobjSetPushDetector((uint8_t *)object, -1);
        collision->current = collision->alternate;
        CollisionGobjSetPushDetector((uint8_t *)object, 0);
    }
    iCollisionGobjUpdateStiffDetectorInfo((uint8_t *)object, 0);

    origin = object->runtime->origin;
    position = object->runtime->position;
    selected = collision->preferred;
    detector = selected;
    if (!selected) {
        selected = collision->current;
#ifdef SF_PS1_MATCHING
        __asm__ ("" : "=r"(selected) : "0"(selected));
#endif
        detector = selected;
    }
    current = collision->current;
    if (detector) {
        detector->resultOrigin[0] = origin.x + detector->origin[0];
        detector->resultOrigin[1] = origin.y + detector->origin[1];
        detector->resultOrigin[2] = origin.z + detector->origin[2];
        detector->resultPosition[0] = position.x + detector->position[0];
        detector->resultPosition[1] = position.y + detector->position[1];
        detector->resultPosition[2] = position.z + detector->position[2];
        detector->displacement[0] = 0;
        detector->displacement[1] = 0;
        detector->displacement[2] = 0;
        if (detector != collision->preferred) {
            detector->faceCount = 0;
            current->faceCount = 0;
        } else {
            CollisionGobjStiffDetector2Faces(object, detector, 0x7fffffff, current->faces, &current->faceCount);
        }
        if (current->faceCount) {
            /* Retail retains this disabled branch rather than folding it away. */
            disabled = 0;
#ifdef SF_PS1_MATCHING
            __asm__ ("" : "=r"(disabled) : "0"(disabled));
#endif
            if (!disabled) {
                position.x += detector->displacement[0];
                position.y += detector->displacement[1];
                position.z += detector->displacement[2];
                object->runtime->position = position;
            }
        }
    }
    return 1;
}
