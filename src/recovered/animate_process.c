/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_animate_process.c,
 * blob 2322a2cb20245b60e737de4aee515c21cfd88737.
 *
 * MIT License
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
#include "sf3/scratchpad.h"

#ifdef SF_PS1_MATCHING
#define AIM_REGISTER(reg) __asm__(reg)
#define AIM_KEEP(v) __asm__ ("" : "=r"(v) : "0"(v))
#define AIM_KEEP_BEFORE_S2(v) __asm__ ("" : "=r"(v) : "0"(v) : "$18")
#define AIM_CLOBBER_V1() __asm__ ("" : : : "$3")
#else
#define AIM_REGISTER(reg)
#define AIM_KEEP(v) ((void)0)
#define AIM_KEEP_BEFORE_S2(v) ((void)0)
#define AIM_CLOBBER_V1() ((void)0)
#endif


/* Process seven 100-byte aim records. MovementUpdateBeforeDisplay invokes this
 * once before the frame update and again to advance each record's timers. */
void AnimateProcess(int32_t mode)
{
    extern volatile uint8_t mAnimateAimListInfo[];
    extern int32_t sf_func_800A2684(uint8_t *);
    extern void LOSGetGobjLOSTestPoint(uint8_t *, int32_t *);
    extern void PlayerEdgeGrabWithLeftHand(char *);
    extern void iAnimateGobjAim(uint8_t *);
    extern void iAnimateGobjSimple(uint8_t *);
    int32_t offset;
    uint8_t *gobj;
    uint8_t *record;
    int32_t *timer;
    uint32_t useCurrentFrame;
    register uint8_t *base AIM_REGISTER("$22");
    int32_t frame = mode;
#define READ_PTR(ptr, off) (*(uint8_t **)((ptr) + (off)))
#define READ_WORD(ptr, off) (*(uint32_t *)((ptr) + (off)))
#define ENTRY_BYTE(off) (*(volatile uint8_t *)(mAnimateAimListInfo + offset + (off)))
#define ENTRY_PTR(off) (*(uint8_t * volatile *)(mAnimateAimListInfo + offset + (off)))
#define ENTRY_WORD(off) (*(volatile int32_t *)(mAnimateAimListInfo + offset + (off)))
    useCurrentFrame = (uint8_t)frame;
    base = (uint8_t *)mAnimateAimListInfo;
    timer = (int32_t *)(base + 12);
    offset = 0;
    record = base;
    do {
        uint8_t active = ENTRY_BYTE(1);
        gobj = ENTRY_PTR(4);
        if (active) {
            uint8_t *anim, *geometry, *model, *player;
            int32_t one;
            int32_t remaining;
            if ((unsigned)(gobj[38] - 1) >= 2)
                goto processed;
            anim = READ_PTR(gobj, 8);
            if (!(READ_WORD(READ_PTR(anim, 16), 40) & 0x00400000))
                goto processed;
            geometry = READ_PTR(gobj, 12);
            if (!geometry)
                goto processed;
            if (anim[8] & 16)
                goto processed;
            if (!READ_PTR(anim, 24))
                goto processed;
            if (!gobj)
                goto processed;
            model = READ_PTR(geometry, 344);
            if (!model)
                goto processed;
            remaining = *(volatile int32_t *)timer;
            AIM_KEEP_BEFORE_S2(remaining);
            if (remaining) {
                uint32_t ready;
                one = 1;
                AIM_KEEP(one);
                if (ENTRY_WORD(20) == one) {
                    LOSGetGobjLOSTestPoint(ENTRY_PTR(24),
                                           (int32_t *)(mAnimateAimListInfo + offset + 24));
                }
                ready = (uint8_t)sf_func_800A2684(record);
                if (ready != (uint32_t)one)
                    goto processed;
                if (!ENTRY_BYTE(8)) {
                    uintptr_t tagged;
                    register uint32_t tag AIM_REGISTER("$2");
                    int32_t bit;
                    int32_t wordIndex;
                    if (!useCurrentFrame)
                        goto tick;
                    AIM_CLOBBER_V1();
                    player = ENTRY_PTR(4);
                    tagged = READ_WORD(player, 16);
                    tag = tagged & 3;
                    bit = 17;
                    if (tag) {
                        bit = tag * 8 + 17;
                        tagged &= ~3u;
                    }
                    wordIndex = bit >> 5;
                    bit &= 31;
                    if (((const uint32_t *)tagged)[wordIndex] & (ready << bit))
                        goto processed;
                    iAnimateGobjAim(record);
                    if (READ_PTR(gobj, 16)[12] == 8 && ENTRY_WORD(44) > 0) {
                        PlayerEdgeGrabWithLeftHand((char *)ENTRY_PTR(4));
                    }
                } else {
                    ENTRY_BYTE(0) = frame;
                    SF_SCRATCHPAD_CALL1(iAnimateGobjSimple, record);
                }
            } else {
                uint32_t kind = READ_PTR(gobj, 16)[12];
                if ((kind - 5) < 2 || (uint8_t)kind == 9 || (uint8_t)kind == 12 ||
                    (READ_WORD(model, 64) & 32))
                    goto processed;
                if (!ENTRY_BYTE(8)) {
                    if (!useCurrentFrame)
                        goto tick;
                    iAnimateGobjAim(record);
                } else {
                    ENTRY_BYTE(0) = frame;
                    SF_SCRATCHPAD_CALL1(iAnimateGobjSimple, record);
                }
            }
processed:
            if (!useCurrentFrame) {
                int32_t value;
                uint32_t pending;
tick:
                value = *(volatile int32_t *)timer;
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 12) = value - 1;
                value = ENTRY_WORD(72);
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 72) = value - 1;
                value = ENTRY_WORD(80);
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 80) = value - 1;
                pending = ENTRY_WORD(12);
                ENTRY_BYTE(68) = 0;
                ENTRY_BYTE(76) = 0;
                if (!pending &&
                    (!ENTRY_BYTE(8) || (!ENTRY_WORD(72) && !ENTRY_WORD(80))))
                    ENTRY_BYTE(1) = 0;
            }
        }
        timer = (int32_t *)((uint8_t *)timer + 100);
        offset += 100;
        record += 100;
    } while ((int32_t)(uintptr_t)timer < (int32_t)(uintptr_t)(mAnimateAimListInfo + 712));
#undef ENTRY_WORD
#undef ENTRY_PTR
#undef ENTRY_BYTE
#undef READ_WORD
#undef READ_PTR
}
