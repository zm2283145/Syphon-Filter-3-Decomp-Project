/* Adapted from the MIT SF2 team source src/recovered/sf2_bones_mod_rotate_limbs.c.
 * FORCED: register bindings, empty constraints, local aliases, volatile
 * accesses, indexed pointer arithmetic and split signed products. */
#include "sf3/recovered.h"

void iBonesModRotateLegsAndArms(uint8_t *input_actor)
{
    typedef struct SkeletonFlags {
        unsigned char rotate_arms : 1;
        unsigned char type_five : 1;
        unsigned char type_two : 1;
        unsigned char type_one : 1;
        unsigned char type_three : 1;
        unsigned char type_zero : 1;
        unsigned char type_four : 1;
        unsigned char movement_one : 1;
        unsigned char moving_left : 1;
        unsigned char moving_right : 1;
        unsigned char moving_forward : 1;
        unsigned char no_legs : 1;
        unsigned char no_arms : 1;
        unsigned char left_override : 1;
        unsigned char right_override : 1;
        unsigned char forward_override : 1;
        unsigned char arms_max : 1;
        unsigned char limbs_override : 1;
        unsigned char limbs_forward : 1;
        unsigned char special_arms : 1;
        unsigned char arms_direction : 1;
        unsigned char movement_two : 1;
        unsigned char movement_side : 1;
    } SkeletonFlags;
    extern int32_t iBonesModGetSkeletonType(uint8_t *);
    extern void iBonesModRotateLeg(uint8_t *, int32_t, const int32_t *, int32_t, int32_t, int32_t, int32_t,
                                   const uint8_t *);
    extern void iBonesModRotateArm(uint8_t *, int32_t, const int32_t *, int32_t, int32_t, const uint8_t *);
    extern int32_t mBonesModLegRotateAmount[6][7];
    extern int32_t mBonesModLegTwistAmount[6];
    extern int16_t mBonesModArmRotateAmount[6];
    /* Local views of the two player records, object info and equipment table. */
    extern SfAddress gPlayerInfoFar[];
    extern SfAddress gPlayer2InfoFar[];
    extern uint8_t *gameObjectsInfoAbs[];
    extern uint32_t bonesWeaponTable[][9];
    register uint8_t *actor __asm__("$20") = input_actor;
    register uint8_t *skeleton __asm__("$23");
    register int32_t type __asm__("$21");
    register int32_t *axis_arg __asm__("$22");
    register int32_t left __asm__("$19");
    register int32_t right __asm__("$17");
    register int32_t tilt __asm__("$18");
    register SkeletonFlags *flags_arg __asm__("$16");
    register uint32_t bit_one __asm__("$7");
    uint8_t first_flags;
    register uint8_t second_flags __asm__("$6");
    register unsigned initial_left __asm__("$6");
    register unsigned previous_byte __asm__("$2");
    int32_t axis[4];
    SkeletonFlags flags;
    int16_t *basis;
    unsigned state, index;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define MOVEMENT (*(uint8_t *volatile *)(actor + 16))
#define BIT_SET(p, n, one, base_reg, bit_reg, mask_reg, word_reg, first)                                     \
    __extension__({                                                                                          \
        register uintptr_t base __asm__(base_reg) = (uintptr_t)(p);                                          \
        register int32_t bit __asm__(bit_reg);                                                               \
        register int32_t quotient __asm__("$2");                                                             \
        register unsigned misalignment __asm__("$2");                                                        \
        register uint32_t mask __asm__(mask_reg);                                                            \
        register uint32_t word __asm__(word_reg);                                                            \
        KEEP(base);                                                                                          \
        misalignment = base & 3;                                                                             \
        KEEP(misalignment);                                                                                  \
        bit = (n);                                                                                           \
        if (misalignment) {                                                                                  \
            register unsigned offset __asm__("$2") = misalignment << 3;                                      \
            KEEP(offset);                                                                                    \
            bit = offset + (n);                                                                              \
            base &= ~(uintptr_t)3;                                                                           \
        }                                                                                                    \
        if ((n) == 19)                                                                                       \
            initial_left = 0;                                                                                \
        quotient = bit >> 5;                                                                                 \
        if (__builtin_constant_p(one)) {                                                                     \
            bit &= 31;                                                                                       \
            mask = 1;                                                                                        \
            KEEP(mask);                                                                                      \
        } else                                                                                               \
            bit &= 31;                                                                                       \
        __asm__("" : "=r"(quotient), "=r"(bit) : "0"(quotient), "1"(bit));                                   \
        quotient <<= 2;                                                                                      \
        quotient += base;                                                                                    \
        KEEP(quotient);                                                                                      \
        if (first) {                                                                                         \
            mask = (__builtin_constant_p(one) ? mask : (one)) << bit;                                        \
            KEEP(mask);                                                                                      \
            word = *(const uint32_t *)(uintptr_t)quotient;                                                   \
            previous_byte = ((volatile uint8_t *)&flags)[1];                                                 \
        } else {                                                                                             \
            word = *(const uint32_t *)(uintptr_t)quotient;                                                   \
            KEEP(word);                                                                                      \
            mask = (__builtin_constant_p(one) ? mask : (one)) << bit;                                        \
        }                                                                                                    \
        if (first) {                                                                                         \
            word &= mask;                                                                                    \
            KEEP(word);                                                                                      \
            mask = -1;                                                                                       \
        }                                                                                                    \
        (word & mask) != 0;                                                                                  \
    })
    KEEP(actor);
    {
        register uint8_t *type_arg __asm__("$4") = input_actor;
        KEEP(type_arg);
        skeleton = *(uint8_t **)(actor + 8);
        KEEP(skeleton);
        type = iBonesModGetSkeletonType(type_arg);
    }
    KEEP(type);
    flags.rotate_arms = type != 4;
    flags.type_five = type == 5;
    flags.type_two = type == 2;
    flags.type_one = type == 1;
    flags.type_three = type == 3;
    flags.type_zero = type == 0;
    flags.type_four = type == 4;
    {
        register unsigned mode __asm__("$3");
        register uint8_t previous __asm__("$2") = ((uint8_t *)&flags)[0];
        register uint8_t *mv __asm__("$3");
        __asm__("" : : : "$7");
        mv = MOVEMENT;
        bit_one = 1;
        mode = mv[12];
        previous &= 127;
        mode ^= 1;
        KEEP(mode);
        mode = mode == 0;
        KEEP(mode);
        mode <<= 7;
        __asm__("" : "=r"(mode), "=r"(previous) : "0"(mode), "1"(previous));
        first_flags = previous | mode;
        KEEP(first_flags);
        ((uint8_t *)&flags)[0] = first_flags;
        __asm__("" : : : "$4", "memory");
    }
    {
        register unsigned first_enabled __asm__("$3");
        register uint8_t old __asm__("$5");
        register unsigned filtered __asm__("$3");
        register unsigned combined __asm__("$3");
        register unsigned enabled __asm__("$2");
        register uint8_t *current __asm__("$2");
        first_enabled = BIT_SET(MOVEMENT, 1, bit_one, "$3", "$4", "$4", "$3", 1);
        KEEP(first_enabled);
        previous_byte &= 254;
        old = previous_byte | first_enabled;
        ((uint8_t *)&flags)[1] = old;
        enabled = BIT_SET(MOVEMENT, 2, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(enabled);
        enabled <<= 1;
        filtered = old & 253;
        old = filtered | enabled;
        ((uint8_t *)&flags)[1] = old;
        enabled = BIT_SET(MOVEMENT, 3, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(enabled);
        enabled <<= 2;
        combined = (old & 251) | enabled;
        ((uint8_t *)&flags)[1] = combined;
        current = MOVEMENT;
        __asm__("" : "=r"(current) : "0"(current), "m"(((uint8_t *)&flags)[1]));
        enabled = current[12];
        combined &= 247;
        enabled = enabled == 6;
        KEEP(enabled);
        old = combined | (enabled << 3);
        KEEP(old);
        ((uint8_t *)&flags)[1] = old;
    }
    {
        register uint8_t old __asm__("$5") = ((uint8_t *)&flags)[1];
        register unsigned filtered __asm__("$3");
        register unsigned updated __asm__("$2");
        register unsigned lean __asm__("$5");
        updated = BIT_SET(MOVEMENT, 19, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(updated);
        updated <<= 4;
        filtered = old & 239;
        updated = filtered | updated;
        lean = first_flags & 128;
        ((uint8_t *)&flags)[1] = updated;
        if (lean)
            initial_left = updated & 1;
        {
            register unsigned shifted __asm__("$3") = initial_left << 5;
            register unsigned byte __asm__("$4");
            register unsigned test __asm__("$2");
            register unsigned result __asm__("$3");
            updated &= 223;
            byte = updated | shifted;
            ((uint8_t *)&flags)[1] = byte;
            test = 0;
            if (lean) {
                test = byte & 2;
                KEEP(test);
                test = test != 0;
                KEEP(test);
            }
            result = test << 6;
            KEEP(result);
            test = byte & 191;
            KEEP(test);
            result = test | result;
            KEEP(result);
            ((uint8_t *)&flags)[1] = result;
        }
        flags.forward_override = lean && flags.moving_forward;
    }
    {
        register uint8_t *current __asm__("$3") = MOVEMENT;
        register unsigned action __asm__("$2");
        KEEP(current);
        action = current[12];
        KEEP(action);
        flags.arms_max =
            (unsigned)(action - 7) < 2 || BIT_SET(current, 13, bit_one, "$4", "$3", "$3", "$2", 0);
    }
    {
        register uint8_t *current __asm__("$4") = MOVEMENT;
        register unsigned action __asm__("$3");
        register unsigned override __asm__("$6");
        register unsigned prior __asm__("$2");
        register unsigned bits __asm__("$3");
        register unsigned byte __asm__("$4");
        register unsigned forward __asm__("$5");
        register unsigned trigger __asm__("$2");
        KEEP(current);
        action = current[12];
        KEEP(action);
        if (action == 9)
            goto enable_limbs;
        override = 0;
        KEEP(override);
        {
            register uint8_t *aligned __asm__("$5");
            unsigned enabled;
            aligned = current;
            KEEP(aligned);
            enabled = BIT_SET(aligned, 10, 1, "$5", "$4", "$3", "$2", 0);
            forward = 0;
            if (enabled) {
            enable_limbs:
                override = 1;
                KEEP(override);
                forward = 0;
                KEEP(forward);
            }
        }
        prior = ((uint8_t *)&flags)[2];
        bits = override << 1;
        byte = (prior & 253) | bits;
        trigger = byte & 2;
        ((uint8_t *)&flags)[2] = byte;
        if (trigger) {
            register unsigned mask __asm__("$2") = ((uint8_t *)&flags)[1] & 4;
            KEEP(mask);
            forward = mask != 0;
        }
        bits = forward << 2;
        prior = (byte & 251) | bits;
        ((uint8_t *)&flags)[2] = prior;
    }
    {
        register uint8_t *current __asm__("$4") = MOVEMENT;
        register unsigned action __asm__("$3");
        KEEP(current);
        action = current[12];
        KEEP(action);
        flags.special_arms = action == 4 || BIT_SET(current, 12, 1, "$5", "$4", "$3", "$2", 0);
    }
    flags.arms_direction = flags.special_arms && BIT_SET(MOVEMENT, 32, 1, "$5", "$4", "$3", "$2", 0);
    flags.movement_two = MOVEMENT[12] == 2;
    flags.movement_side = flags.movement_two && (flags.moving_right || flags.moving_forward);
    if (!flags.rotate_arms && !(flags.type_four && flags.forward_override))
        return;

    {
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        basis = *(int16_t **)(skeleton + 12);
        KEEP(basis);
        second_flags = ((uint8_t *)&flags)[1];
        KEEP(second_flags);
        axis[0] = basis[2];
        y = basis[5];
        __asm__("" : : "r"(y), "m"(axis[0]) : "$22");
        axis_arg = axis;
        __asm__("" : "=r"(axis_arg) : "0"(axis_arg), "r"(y));
        *(volatile int32_t *)&axis[1] = y;
        __asm__("" : "=r"(basis) : "0"(basis), "m"(axis[1]));
        z = basis[8];
        KEEP(z);
        KEEP(axis_arg);
        *(volatile int32_t *)&axis[1] = -y;
        axis[2] = z;
    }
    if (!(second_flags & 8)) {
        state = iBonesModGetSkeletonState((second_flags >> 5) & 1, (second_flags >> 6) & 1, second_flags >> 7,
                                          flags.limbs_forward, flags.movement_two, flags.arms_max);
        {
            /* As in iDrawSniperCursor, the empty HI constraint selects the
             * upper word of each signed C product. The reciprocal, shift
             * and sign correction implement division by 360. */
            long long product, twist_product;
            int32_t upper, twist_upper;
            register int32_t high __asm__("$8");
            register int32_t twist_high __asm__("$5");
            register int32_t reciprocal __asm__("$5") = (int32_t)0xb60b0000u;
            register int32_t(*amounts)[7] __asm__("$4");
            register int32_t scaled __asm__("$3");
            register int32_t twist __asm__("$4");
            register uint32_t offset __asm__("$2");
            register int32_t *row __asm__("$3");
            register int32_t q __asm__("$2");
            register int32_t moving __asm__("$2");
            register int32_t tq __asm__("$3");
            KEEP(reciprocal);
            amounts = mBonesModLegRotateAmount;
            KEEP(amounts);
            {
                register uint32_t row_bytes __asm__("$3") = type * sizeof(*amounts);
                KEEP(row_bytes);
                row = (int32_t *)(row_bytes + (uintptr_t)amounts);
                KEEP(row);
            }
            offset = state * 4;
            KEEP(offset);
            offset += (uintptr_t)row;
            KEEP(offset);
            scaled = *(int32_t *)(uintptr_t)offset;
            reciprocal |= 0x60b7;
            scaled = (uint32_t)scaled << 12;
            product = (long long)scaled * reciprocal;
            offset = type << 2;
            KEEP(offset);
            twist = *(int32_t *)((uint8_t *)mBonesModLegTwistAmount + offset);
            __asm__("" : "=h"(upper) : "x"(product), "r"(twist));
            high = upper;
            KEEP(high);
            twist = (uint32_t)twist << 12;
            twist_product = (long long)twist * reciprocal;
            q = (high + scaled) >> 8;
            KEEP(q);
            right = q - (scaled >> 31);
            KEEP(right);
            moving = ((uint8_t *)&flags)[2];
            left = right;
            moving &= 32;
            KEEP(moving);
            __asm__("" : "=h"(twist_upper) : "x"(twist_product), "r"(moving));
            twist_high = twist_upper;
            KEEP(twist_high);
            tq = (twist_high + twist) >> 8;
            KEEP(tq);
            tilt = tq - (twist >> 31);
            if (!moving) {
                right += 11650;
                left -= 23300;
            }
        }
        {
            register uint8_t *arg0 __asm__("$4") = skeleton;
            register int32_t arg1 __asm__("$5") = 1;
            register int32_t *arg2 __asm__("$6") = axis_arg;
            register int32_t arg3 __asm__("$7") = tilt;
            __asm__(""
                    : "=r"(arg0), "=r"(arg1), "=r"(arg2), "=r"(arg3)
                    : "0"(arg0), "1"(arg1), "2"(arg2), "3"(arg3));
            flags_arg = &flags;
            __asm__("" : "=r"(flags_arg) : "0"(flags_arg), "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3));
            iBonesModRotateLeg(arg0, arg1, arg2, arg3, left, tilt, right, (const uint8_t *)flags_arg);
        }
        iBonesModRotateLeg(skeleton, 0, axis_arg, tilt, left, tilt, right, (const uint8_t *)flags_arg);
    }
    if (!flags.rotate_arms || flags.no_arms)
        return;
    if ((SfAddress)actor == gPlayerInfoFar[0] || (SfAddress)actor == gPlayer2InfoFar[0])
        index = *(uint32_t *)(*(uint8_t **)(actor + 32) + 0xE4);
    else
        index = *(uint16_t *)(gameObjectsInfoAbs[0] + *(int16_t *)(actor + 2) * 76 + 36) & 63;
    if (((bonesWeaponTable[index][0] >> 27) & 7) == 2)
        return;
    if (!flags.left_override && !flags.right_override && !flags.forward_override)
        return;
    if (flags.forward_override)
        goto forward_arm;
    if (flags.arms_max) {
        right = 0x88888;
        goto rotate_arms;
    }
    if (flags.left_override) {
        long long product;
        int32_t upper;
        register int32_t high __asm__("$9");
        register int32_t reciprocal __asm__("$3") = (int32_t)0xb60b0000u;
        register uint32_t off __asm__("$2");
        register int32_t swing __asm__("$2");
        register int32_t q __asm__("$3");
        KEEP(reciprocal);
        off = type * 2;
        KEEP(off);
        swing = *(int16_t *)((uint8_t *)mBonesModArmRotateAmount + off);
        reciprocal |= 0x60b7;
        swing = (uint32_t)swing << 12;
        product = (long long)swing * reciprocal;
        __asm__("" : "=h"(upper) : "x"(product));
        high = upper;
        KEEP(high);
        q = (high + swing) >> 8;
        KEEP(q);
        right = q - (swing >> 31);
        goto rotate_arms;
    }
    right = 0x44444;
    goto rotate_arms;
forward_arm:
    right = 0x88888;
rotate_arms: {
    register uint8_t *arg0 __asm__("$4") = skeleton;
    register int32_t arg1 __asm__("$5") = 1;
    register int32_t *arg2 __asm__("$6") = axis;
    register int32_t arg3 __asm__("$7") = right;
    __asm__("" : "=r"(arg0), "=r"(arg1), "=r"(arg2), "=r"(arg3) : "0"(arg0), "1"(arg1), "2"(arg2), "3"(arg3));
    flags_arg = &flags;
    __asm__("" : "=r"(flags_arg) : "0"(flags_arg), "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3));
    iBonesModRotateArm(arg0, arg1, arg2, arg3, right, (const uint8_t *)flags_arg);
}
    iBonesModRotateArm(skeleton, 0, axis, right, right, (const uint8_t *)flags_arg);
#undef BIT_SET
#undef MOVEMENT
#undef KEEP
}
