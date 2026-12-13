/* Adapted from SF2 src/recovered/bnr_obj_snow_dispatch.c, OBJ_SNOW_0000.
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
typedef uint32_t SfAddress;
extern uint8_t *gameObjectsInfo;
extern uint32_t *gGobjArray;
extern uint32_t gExeTick;
extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

/* The same object index arrives as a halfword for the configuration and
 * as a full word for events. SF3 omits both SF2 level checks. */
#ifdef SF_PS1_MATCHING
#define SNOW_REGISTER(name) __asm__(name)
#else
#define SNOW_REGISTER(name)
#endif
void SF3ObjSnowDispatch(uint8_t *message)
{
    typedef struct { int32_t x, y, z, pad; } Wind;
    extern uint8_t *sf3SnowParticleGroup;
    extern int16_t sf3SnowEnabled;
    extern int16_t snowObjectID;
    extern uint8_t sf3SnowPrimary;
    extern uint8_t sf3SnowActive;
    extern uint8_t externalWindFlag;
    extern int32_t particleWindX, particleWindY, particleWindZ;
    extern uint8_t snowWindEnabled;
    extern const Wind snowInitialWind;
    extern void SF3ObjSnowUpdateGroup(uint8_t *group);
    extern void SF3ObjSnowUpdateParticles(int32_t id);
    extern void SF3ObjSnowReleaseGroup(void);
    extern void SF3ObjSnowSpawnGroup(void);
    int32_t infoIndex = *(int16_t *)(message + 8);
    int32_t command = *(uint16_t *)message;
    uint8_t *infoBase = gameObjectsInfo;
    uint8_t *info;
    register int32_t objectID SNOW_REGISTER("$3");

    info = infoBase + infoIndex * 76;
#ifdef SF_PS1_MATCHING
    __asm__ volatile ("" : : "r"(info) : "memory");
#endif
    objectID = *(int32_t *)(message + 8);

    if (command == 9) {
        SF3ObjSnowUpdateGroup(sf3SnowParticleGroup);
    } else if (command == 24) {
        int32_t senderID = *(int32_t *)(message + 4);
        SfAddress *senders = (SfAddress *)gGobjArray;
        register uintptr_t senderOffset SNOW_REGISTER("$3");
        uint8_t *sender;
        uint32_t *senderState;

        senderOffset = senderID * sizeof(SfAddress);
        sender = (uint8_t *)(uintptr_t)*(SfAddress *)(senderOffset + (uintptr_t)senders);
        senderState = *(uint32_t **)(sender + 0x1c);

        if ((!senderState || (*senderState & 0x80)) && sf3SnowEnabled &&
            !((gExeTick + objectID) & 31))
            SF3ObjSnowUpdateParticles(senderID);
    } else if (command == 4) {
        SF3ObjSnowReleaseGroup();
        sf3SnowEnabled = 0;
        info[0x24] = 0;
    } else if (command == 39) {
        **(uint32_t **)(message + 12) = info[0x24];
    } else if (command == 40) {
        int32_t signal;
        info[0x24] = **(uint32_t **)(message + 12);
        signal = info[0x24] ? 5 : 4;
        SysPostMessage(signal, 5, *(int32_t *)(message + 8), *(int32_t *)(message + 8), 0, 0, 0, 0);
    } else if (command == 2) {
        snowWindEnabled = infoBase[objectID * 76 + 0x4a] & 1;
        if (!snowWindEnabled) {
            struct { Wind vector; int32_t reserved[2]; } wind;
            wind.vector = snowInitialWind;
            externalWindFlag = 1;
            particleWindX = wind.vector.x;
            particleWindY = wind.vector.y;
            particleWindZ = wind.vector.z;
        }
        snowObjectID = *(int32_t *)(message + 8);
        command = 5;
    }

    if (command == 5) {
        info[0x24] = 1;
        sf3SnowEnabled = 1;
        SF3ObjSnowSpawnGroup();
        if (sf3SnowParticleGroup)
            *(int16_t *)(sf3SnowParticleGroup + 0x28) = snowObjectID;
        command = 25;
    }
    if (command == 25) {
        int32_t first = *(volatile int32_t *)(message + 8);
        uint8_t *settings = *(uint8_t * volatile *)&gameObjectsInfo;
        int32_t second = *(volatile int32_t *)(message + 8);
        uintptr_t scaledFirst;
        uint8_t *firstInfo;
        register int32_t primary SNOW_REGISTER("$3");
        int32_t secondary;
        scaledFirst = first * 19;
        firstInfo = (uint8_t *)((scaledFirst << 2) + (uintptr_t)settings);
        primary = *(uint16_t *)(firstInfo + 0x4a);
        secondary = *(uint16_t *)(settings + second * 76 + 0x4a);
        primary &= 2;
        primary = !primary;
        primary <<= 1;
        secondary &= 2;
        secondary = !secondary;
        secondary <<= 1;
        sf3SnowPrimary = primary;
        sf3SnowActive = secondary;
    }
}
