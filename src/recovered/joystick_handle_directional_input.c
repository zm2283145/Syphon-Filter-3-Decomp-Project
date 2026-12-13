/* Adapted from SF2 src/recovered/sf2_i_joystick_handle_directional_input.c.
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

#ifdef SF_PS1_MATCHING
#define JOY_REGISTER(reg) __asm__(reg)
#define JOY_BEFORE(a, b) ((int32_t)(uintptr_t)(a) < (int32_t)(uintptr_t)(b))
#define JOY_KEEP(v) __asm__ ("" : "=r"(v) : "0"(v))
#define JOY_KEEP_AFTER(v, prior) __asm__ ("" : "=r"(v) : "0"(v), "r"(prior))
#define JOY_KEEP_AFTER_TWO(v, a, b) __asm__ ("" : "=r"(v) : "0"(v), "r"(a), "r"(b))
#define JOY_KEEP_PAIR(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
#else
#define JOY_REGISTER(reg)
#define JOY_BEFORE(a, b) ((a) < (b))
#define JOY_KEEP(v) ((void)0)
#define JOY_KEEP_AFTER(v, prior) ((void)0)
#define JOY_KEEP_AFTER_TWO(v, a, b) ((void)0)
#define JOY_KEEP_PAIR(a, b) ((void)0)
#endif

/* Map controller input into six directional slots before updating movement state. */
void iJoystickHandleDirectionalInput(uint8_t *object, const uint8_t *input)
{
    typedef struct {
        int32_t x, y, z, pad;
    } AxisVector;
    typedef struct {
        AxisVector value, normal;
        int32_t length, xSource, zSource;
        uint8_t rest[16];
    } MappedAxis;
    typedef struct {
        uint32_t firstMask, secondMask;
        int32_t x, unused, z;
        uint8_t rest[8];
    } InputAxes;
    typedef struct {
        uint8_t unused0[24];
        uint32_t flags;
        int32_t directionalBit;
        uint8_t unused1[64];
        uint8_t *axisState;
        MappedAxis axes[6];
        uint8_t unused2[20];
        int32_t previousAngle, angle;
    } Controller;
    extern void iJoystickUpdateStrafeDir(uint8_t *, uint8_t *);
    extern void iJoystickRescaleDirectionalInput(uint8_t *, int32_t *, int32_t, int32_t *);
    extern void iJoystickHandleDirectionalInputDeactivation(uint8_t *);
    extern void JoystickSetCamtrollerModeStrafe(int, unsigned char, unsigned char);
    extern void iJoystickModifyVirtualStickDestination(uint8_t *);
    extern int32_t EGSMath_VectorModulus(int32_t *, int32_t *);
    extern void iJoystickModifyVirtualStickTurn(uint8_t *);
    extern void iJoystickUpdateStrafeState(uint8_t *);
    extern void iJoystickUpdateRetreatState(uint8_t *);
    extern void iJoystickUpdateMovement(uint8_t *);
    extern void iJoystickUpdateCamera(uint8_t *);
    extern void iJoystickUpdateMovementDirection(uint8_t *);
    extern void iJoystickUpdateFlightControls(uint8_t *);
    extern void iJoystickHandleLongJump(uint8_t *);
    extern void PlayerCollisionWithWall(SfAddress);
    extern void MovementGobjMoveCAS(int16_t, void *);
    register uint8_t *gobj JOY_REGISTER("$18") = object;
    const uint8_t *argPad = input;
    register const uint8_t *pad JOY_REGISTER("$19");
    uint8_t *movement;
    Controller *controller;
    uint8_t *angles;
    int32_t oldAngle;
    int32_t bit;
    uint8_t *state;
    const uint8_t *buttons;
    MappedAxis *axes;
    MappedAxis *axis;
    int32_t bank;
    const InputAxes *mapped;
    register MappedAxis *current JOY_REGISTER("$16");
    MappedAxis *end;
    int32_t i;
    uintptr_t alignedMask;
    uint32_t bitOne;

#define WORD_AT(ptr, offset) (*(int32_t *)((ptr) + (offset)))
#define BIT_OFFSET(ptr) ((uintptr_t)(ptr) & 3)
    JOY_KEEP(gobj);
    movement = *(uint8_t *volatile *)(gobj + 32);
    pad = argPad;
    controller = *(Controller **)(movement + 244);
    angles = *(uint8_t **)(movement + 248);
    bit = *(volatile int32_t *)&controller->directionalBit;
    oldAngle = *(volatile int32_t *)&controller->angle;
    state = *(uint8_t *volatile *)&controller->axisState;
    JOY_KEEP_AFTER_TWO(pad, oldAngle, state);
    buttons = pad + 4;
    controller->previousAngle = oldAngle;
    controller->angle = WORD_AT(angles, 308);
    {
        uint32_t misalignment = BIT_OFFSET(buttons);
        axes = controller->axes;
        if (misalignment) {
            bit += misalignment * 8;
            buttons = (const uint8_t *)((uintptr_t)buttons & ~3u);
        }
    }
    {
        uint8_t *argObject = gobj;
        const uint8_t *argInput = pad;
        int32_t clearFlag = ~16;
        uint32_t flags = *(volatile uint32_t *)&controller->flags;
        int32_t set;
        register uint32_t one JOY_REGISTER("$3");
        uint32_t *field;
        int32_t wordIndex;
        JOY_KEEP(argObject);
        JOY_KEEP(argInput);
        JOY_KEEP(clearFlag);
        JOY_KEEP(flags);
        one = 1;
        flags &= clearFlag;
        wordIndex = bit >> 5;
        bit &= 31;
        field = (uint32_t *)((uintptr_t)(wordIndex * 4) + (uintptr_t)buttons);
        set = (*field & (one << bit)) != 0;
        controller->flags = flags | (set << 4);
        iJoystickUpdateStrafeDir(argObject, (uint8_t *)argInput);
    }
    bank = 0;
    {
        int32_t unassigned = -1;
        axis = axes;
        do {
            axis->value.x = 0;
            axis->value.y = 0;
            axis->value.z = 0;
            axis->zSource = unassigned;
            axis->xSource = unassigned;
            JOY_KEEP(axis);
            ++bank;
            ++axis;
        } while (bank < 6);
    }
    iJoystickRescaleDirectionalInput((uint8_t *)controller, (int32_t *)(pad + 12), 0, (int32_t *)(state + 36));
    {
        int32_t mode = ((uint8_t *)controller)[26];
        if (mode == 1)
            WORD_AT(state, 92) = 4096;
        else if (mode == 2)
            WORD_AT(state, 92) = -4096;
        else
            WORD_AT(state, 92) = 0;
    }
    *(volatile int32_t *)(state + 96) = 0;
    *(volatile int32_t *)(state + 100) = 0;
    {
        int32_t kind;
        JOY_KEEP(state);
        kind = pad[2];
        JOY_KEEP(kind);
        if (kind) {
            iJoystickRescaleDirectionalInput((uint8_t *)controller, (int32_t *)(pad + 28), 1, (int32_t *)(state + 8));
            iJoystickRescaleDirectionalInput((uint8_t *)controller, (int32_t *)(pad + 44), 1, (int32_t *)(state + 64));
        } else {
            WORD_AT(state, 8) = 0;
            WORD_AT(state, 12) = 0;
            WORD_AT(state, 16) = 0;
            WORD_AT(state, 64) = 0;
            WORD_AT(state, 68) = 0;
            WORD_AT(state, 72) = 0;
        }
    }
    iJoystickHandleDirectionalInputDeactivation((uint8_t *)controller);
    {
        uint8_t *argObject;
        int32_t strafe;
        if (((uint8_t *)controller)[26] || WORD_AT(state, 64) ||
            WORD_AT(state, 68) || WORD_AT(state, 72)) {
            argObject = gobj;
            strafe = 1;
            goto set_strafe;
        }
        strafe = 0;
        argObject = gobj;
set_strafe:
        JoystickSetCamtrollerModeStrafe((int)(uintptr_t)argObject, strafe, 0);
    }
    iJoystickModifyVirtualStickDestination(gobj);
    bank = 0;
    alignedMask = ~(uintptr_t)3;
    bitOne = 1;
    mapped = (const InputAxes *)state;
    do {
        register const InputAxes *values JOY_REGISTER("$8");
        const uint8_t *secondMask;
        register MappedAxis *slot JOY_REGISTER("$10");
        i = 0;
        values = mapped;
        secondMask = (const uint8_t *)&mapped->secondMask;
        slot = axes;
        do {
            const uint8_t *zMask;
            uint32_t xAllowed;
            register uint32_t zAllowed JOY_REGISTER("$3");
            uint8_t coupled;
            register int32_t isCoupled JOY_REGISTER("$2");
            {
                const uint8_t *xMask = (const uint8_t *)&values->firstMask;
                int32_t xBit;
                uint32_t *field;
                uint32_t mask;
                register uint32_t bits JOY_REGISTER("$2");
                uint32_t misalignment;
                misalignment = BIT_OFFSET(values);
                xBit = i;
                if (misalignment) {
                    misalignment *= 8;
                    xBit = i + misalignment;
                    xMask = (const uint8_t *)((uintptr_t)values & alignedMask);
                }
                zMask = secondMask;
                {
                    int32_t wordIndex = xBit >> 5;
                    xBit &= 31;
                    field = (uint32_t *)((uintptr_t)(wordIndex * 4) + (uintptr_t)xMask);
                }
                bits = *field;
                mask = bitOne << xBit;
                JOY_KEEP_PAIR(bits, mask);
                xAllowed = bits & mask;
                JOY_KEEP(xAllowed);
            }
            {
                register int32_t zBit JOY_REGISTER("$5");
                uint32_t *field;
                uint32_t mask;
                uint32_t bits;
                uint32_t misalignment;
                misalignment = BIT_OFFSET(zMask);
                zBit = i;
                if (misalignment) {
                    misalignment *= 8;
                    JOY_KEEP(misalignment);
                    zBit = i + misalignment;
                    zMask = (const uint8_t *)((uintptr_t)zMask & alignedMask);
                }
                coupled = 0;
                {
                    register int32_t wordIndex JOY_REGISTER("$2") = zBit >> 5;
                    mask = zBit & 31;
                    JOY_KEEP_AFTER(wordIndex, mask);
                    field = (uint32_t *)((uintptr_t)(wordIndex * 4) + (uintptr_t)zMask);
                }
                bits = *field;
                mask = bitOne << mask;
                zAllowed = bits & mask;
            }
            if (xAllowed && zAllowed && (values->x || values->z))
                coupled = 1;
            isCoupled = coupled;
            if (isCoupled)
                goto copy_x;
            JOY_KEEP(coupled);
            if (!xAllowed) {
                isCoupled = coupled;
                goto select_z;
            }
            {
                int32_t xValue = values->x;
                if (!xValue) {
                    isCoupled = coupled;
                    goto select_z;
                }
            }
copy_x:
            {
                register int32_t xValue JOY_REGISTER("$2") = values->x;
                slot->xSource = bank;
                slot->value.x = xValue;
            }
            isCoupled = coupled;
select_z:
            if (isCoupled || (zAllowed && values->z)) {
                slot->zSource = bank;
                slot->value.z = values->z;
            }
            ++i;
            JOY_KEEP(i);
            ++slot;
        } while (i < 6);
        ++bank;
        ++mapped;
    } while (bank < 4);
    current = axes;
    end = current + 6;
    do {
        EGSMath_VectorModulus(&current->value.x, &current->length);
        if (current->length)
            GTEMath_VectorNormal((const uint32_t *)&current->value, (uint32_t *)&current->normal);
        else {
            current->normal.x = 0;
            current->normal.y = 0;
            current->normal.z = 0;
        }
        if (current->length > 4096)
            current->value = current->normal;
        ++current;
    } while (JOY_BEFORE(current, end));
    iJoystickModifyVirtualStickTurn((uint8_t *)controller);
    iJoystickUpdateStrafeState(gobj);
    iJoystickUpdateLookState(gobj);
    iJoystickUpdateRetreatState(gobj);
    iJoystickUpdateMovement(gobj);
    iJoystickUpdateCamera(gobj);
    iJoystickUpdateMovementDirection(gobj);
    iJoystickUpdateFlightControls(gobj);
    iJoystickHandleLongJump(gobj);
    PlayerCollisionWithWall((SfAddress)(uintptr_t)gobj);
    MovementGobjMoveCAS(*(int16_t *)(gobj + 2), (void *)(uintptr_t)5);
#undef BIT_OFFSET
#undef WORD_AT
}

#undef JOY_BEFORE
#undef JOY_REGISTER
#undef JOY_KEEP
#undef JOY_KEEP_AFTER
#undef JOY_KEEP_AFTER_TWO
#undef JOY_KEEP_PAIR
