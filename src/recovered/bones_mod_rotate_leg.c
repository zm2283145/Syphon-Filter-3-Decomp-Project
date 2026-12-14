/* Adapted from the MIT SF2 team source src/recovered/sf2_bones_mod_rotate_leg.c.
 * FORCED: register bindings, empty compiler constraints, scratch layout,
 * indexed pointer arithmetic and volatile mirrored component accesses. */
#include "sf3/recovered.h"

void iBonesModRotateLeg(uint8_t *input_skeleton, int32_t side, const int32_t *axis, int32_t tilt_amount,
                        int32_t bend_amount, int32_t alternate_tilt, int32_t alternate_bend,
                        const uint8_t *input_flags)
{
    typedef struct LegMatrix {
        uint16_t rotation[9];
        uint16_t pad;
        int32_t position[3];
    } LegMatrix;
    typedef struct LegBone {
        LegMatrix matrix;
        uint8_t *frame;
    } LegBone;
    typedef union LegRotationScratch {
        LegMatrix matrix;
        struct {
            int32_t angle[4];
            uint32_t normal[4];
        } tilt;
    } LegRotationScratch;
    extern void EGSQuatFromAngleAxis(int32_t * angle_axis, int32_t * quat);
    extern void EGSQuatToMatrixRot(int32_t * quat, uint16_t * rotation);
    extern void MulMatrix0(const LegMatrix *left, const LegMatrix *right, LegMatrix *out);
    extern void CompMatrixLV(const LegMatrix *left, const LegMatrix *right, LegMatrix *out);
    struct {
        LegMatrix upper;
        LegMatrix lower;
        int32_t knee[4];
        int32_t hip[4];
        int32_t foot[4];
        LegMatrix combined;
        int32_t tilt_axis[4];
        int32_t shared_axis[4];
        LegRotationScratch rotation;
        int32_t final_origin[4];
        int32_t final_angle[4];
        uint32_t final_normal[4];
    } scratch;
    register uint8_t *skeleton __asm__("$8");
    const uint8_t *flags;
    register int32_t alt_tilt __asm__("$10");
    register int32_t alt_bend __asm__("$9");
    register uint8_t *bones __asm__("$5");
    register LegBone *upper_bone __asm__("$17");
    register LegBone *lower_bone __asm__("$18");
    register LegBone *foot_bone __asm__("$20");
    register const int32_t *bend_axis __asm__("$23");
    int32_t tilt_scale;
    int32_t bend_scale;
    int32_t sign;
    register uint8_t tilt;
    int32_t *normalized_axis;
    register int32_t upper_index __asm__("$2");
    register int32_t lower_index __asm__("$4");
    register int32_t foot_index __asm__("$3");
    int32_t magnitude;
    int32_t mirror_x;
    int32_t mirror_y;
    int32_t mirror_z;

#define COPY_MIRRORED_ROT(dst, src)                                                                          \
    do {                                                                                                     \
        (dst).rotation[0] = (src).rotation[0];                                                               \
        (dst).rotation[1] = -(src).rotation[1];                                                              \
        (dst).rotation[2] = (src).rotation[2];                                                               \
        (dst).rotation[3] = -(src).rotation[3];                                                              \
        (dst).rotation[4] = (src).rotation[4];                                                               \
        (dst).rotation[5] = -(src).rotation[5];                                                              \
        (dst).rotation[6] = (src).rotation[6];                                                               \
        (dst).rotation[7] = -(src).rotation[7];                                                              \
        (dst).rotation[8] = (src).rotation[8];                                                               \
    } while (0)
#define COPY_MIRRORED_POS(dst, src)                                                                          \
    do {                                                                                                     \
        register int32_t y __asm__("$2");                                                                    \
        register int32_t z __asm__("$3");                                                                    \
        y = (src)[0];                                                                                        \
        (dst)[0] = y;                                                                                        \
        y = (src)[1];                                                                                        \
        (dst)[1] = y;                                                                                        \
        z = (src)[2];                                                                                        \
        y = -y;                                                                                              \
        (dst)[1] = y;                                                                                        \
        (dst)[2] = z;                                                                                        \
    } while (0)
    tilt_scale = tilt_amount;
    flags = input_flags;
    __asm__("" : "=r"(flags) : "0"(flags));
    bend_scale = bend_amount;
    alt_tilt = alternate_tilt;
    __asm__("" : "=r"(bend_scale) : "0"(bend_scale));
    __asm__("" : "=r"(alt_tilt) : "0"(alt_tilt));
    skeleton = input_skeleton;
    __asm__("" : "=r"(skeleton) : "0"(skeleton));
    bend_axis = axis;
    __asm__("" : "=r"(bend_axis) : "0"(bend_axis));
    __asm__("" : : : "$30");
    __asm__("" : : : "memory");
    {
        unsigned bits;
        bits = flags[1];
        alt_bend = alternate_bend;
        tilt = 0;
        if (bits & 0x80) {
            bits = flags[0] & 4;
            bits = bits == 0;
            tilt = bits;
        }
    }
    if (side == 1) {
        upper_index = 12;
        lower_index = 10;
        foot_index = 7;
        sign = 1;
    } else {
        upper_index = 6;
        lower_index = 4;
        foot_index = 1;
        sign = -1;
    }
    upper_index <<= 2;
    lower_index <<= 2;
    bones = *(uint8_t **)(skeleton + 24);
    __asm__("" : "=r"(bones) : "0"(bones));
    foot_index <<= 2;
    upper_index += (uintptr_t)bones;
    lower_index += (uintptr_t)bones;
    foot_index += (uintptr_t)bones;
    upper_bone = *(LegBone **)(uintptr_t)upper_index;
    lower_bone = *(LegBone **)(uintptr_t)lower_index;
    foot_bone = *(LegBone **)(uintptr_t)foot_index;
    scratch.upper.rotation[0] = upper_bone->matrix.rotation[0];
    {
        int32_t half = upper_bone->matrix.rotation[1];
        mirror_x = -half;
    }
    scratch.upper.rotation[1] = mirror_x;
    scratch.upper.rotation[2] = upper_bone->matrix.rotation[2];
    scratch.upper.rotation[3] = -upper_bone->matrix.rotation[3];
    mirror_y = upper_bone->matrix.rotation[4];
    scratch.upper.rotation[4] = mirror_y;
    scratch.upper.rotation[5] = -upper_bone->matrix.rotation[5];
    scratch.upper.rotation[6] = upper_bone->matrix.rotation[6];
    {
        int32_t half = upper_bone->matrix.rotation[7];
        mirror_z = -half;
    }
    scratch.upper.rotation[7] = mirror_z;
    scratch.upper.rotation[8] = upper_bone->matrix.rotation[8];
    COPY_MIRRORED_ROT(scratch.lower, lower_bone->matrix);
    scratch.lower.position[0] = lower_bone->matrix.position[0];
    scratch.lower.position[1] = -lower_bone->matrix.position[1];
    scratch.lower.position[2] = lower_bone->matrix.position[2];
    COPY_MIRRORED_POS(scratch.knee, upper_bone->matrix.position);
    COPY_MIRRORED_POS(scratch.hip, lower_bone->matrix.position);
    COPY_MIRRORED_POS(scratch.foot, foot_bone->matrix.position);
    __asm__("" : : : "memory");
    if (flags[2] & 2) {
        int32_t x = (int16_t)mirror_x;
        int32_t y = (int16_t)mirror_y;
        int32_t z = (int16_t)mirror_z;
        scratch.tilt_axis[0] = x;
        x = -x;
        scratch.tilt_axis[1] = y;
        y = -y;
        scratch.tilt_axis[2] = z;
        z = -z;
        scratch.tilt_axis[0] = x;
        scratch.tilt_axis[1] = y;
        scratch.tilt_axis[2] = z;
        if (y > 0) {
            bend_scale = -alt_bend;
            tilt_scale = -alt_tilt;
        }
    }
    if (tilt) {
        register int32_t *angle_data __asm__("$16");
        register int32_t *quat_data __asm__("$19");
        /* Keep the multiply in the tilt branch's delay slot. */
        tilt_scale *= sign;
        __asm__("" : : "l"(tilt_scale));

        normalized_axis = scratch.tilt_axis;
        scratch.tilt_axis[0] = scratch.hip[0] - scratch.knee[0];
        scratch.tilt_axis[1] = scratch.hip[1] - scratch.knee[1];
        scratch.tilt_axis[2] = scratch.hip[2] - scratch.knee[2];
        GTEMath_VectorNormal((const uint32_t *)normalized_axis, (uint32_t *)normalized_axis);
        scratch.tilt_axis[0] = EGSMathFIXMul(scratch.tilt_axis[0], tilt_scale);
        scratch.tilt_axis[1] = EGSMathFIXMul(scratch.tilt_axis[1], tilt_scale);
        scratch.tilt_axis[2] = EGSMathFIXMul(scratch.tilt_axis[2], tilt_scale);
        magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)normalized_axis,
                                                         scratch.rotation.tilt.normal);
        quat_data = scratch.shared_axis;
        __asm__("" : "=r"(quat_data) : "0"(quat_data));
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = scratch.rotation.tilt.angle;
        __asm__("" : "=r"(angle_data) : "0"(angle_data));
        scratch.rotation.tilt.angle[0] = magnitude >> 12;
        scratch.rotation.tilt.angle[1] = scratch.rotation.tilt.normal[0];
        scratch.rotation.tilt.angle[2] = scratch.rotation.tilt.normal[1];
        scratch.rotation.tilt.angle[3] = scratch.rotation.tilt.normal[2];
        EGSQuatFromAngleAxis(angle_data, quat_data);
        EGSQuatToMatrixRot(quat_data, scratch.combined.rotation);
    }
    {
        int32_t negative_sign = -sign;
        bend_scale *= negative_sign;
    }
    scratch.shared_axis[0] = EGSMathFIXMul(bend_axis[0], bend_scale);
    {
        int32_t result = EGSMathFIXMul(bend_axis[1], bend_scale);
        scratch.shared_axis[1] = result;
    }
    {
        int32_t component;
        __asm__("" : : : "memory");
        component = bend_axis[2];
        scratch.shared_axis[2] = EGSMathFIXMul(component, bend_scale);
    }
    magnitude =
        EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)scratch.shared_axis, scratch.final_normal);
    {
        register int32_t *angle_data __asm__("$16");
        register int32_t *quat_data __asm__("$19") = scratch.final_origin;
        __asm__("" : "=r"(quat_data) : "0"(quat_data));
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = scratch.final_angle;
        __asm__("" : "=r"(angle_data) : "0"(angle_data));
        scratch.final_angle[0] = magnitude >> 12;
        scratch.final_angle[1] = scratch.final_normal[0];
        scratch.final_angle[2] = scratch.final_normal[1];
        scratch.final_angle[3] = scratch.final_normal[2];
        EGSQuatFromAngleAxis(angle_data, quat_data);
        /* As in MovementGobjUpdatePosition, recompute the matrix address after conversion. */
        __asm__("" : : "i"(&&compose));
        EGSQuatToMatrixRot(quat_data, scratch.rotation.matrix.rotation);
    compose:;
    }

    {
        unsigned use_tilt = tilt;
        LegMatrix *rotation_src;
        /* The rotation scratch starts at sp+192 in the retail frame. */
        rotation_src = &scratch.rotation.matrix;
        if (use_tilt) {
            MulMatrix0(rotation_src, &scratch.combined, &scratch.combined);
        } else {
            scratch.combined = scratch.rotation.matrix;
        }
    }

    scratch.final_origin[0] = -scratch.knee[0];
    scratch.final_origin[1] = -scratch.knee[1];
    scratch.final_origin[2] = -scratch.knee[2];
    ApplyMatrixLV((const uint8_t *)&scratch.combined, (const uint32_t *)scratch.final_origin,
                  (uint32_t *)scratch.final_origin);
    {
        register int32_t x __asm__("$7");
        register int32_t z __asm__("$2");
        register int32_t y __asm__("$3");
        register int32_t delta_x __asm__("$2");
        register int32_t delta_y __asm__("$8");
        register int32_t delta_z __asm__("$9");
        LegMatrix *multiply_left = &scratch.combined;
        LegMatrix *multiply_right = &scratch.upper;
        LegMatrix *multiply_out;
        multiply_out = multiply_right;
        x = scratch.knee[0];
        delta_x = scratch.final_origin[0];
        y = scratch.knee[1];
        delta_y = scratch.final_origin[1];
        delta_z = scratch.final_origin[2];
        x += delta_x;
        __asm__("" : "=r"(x) : "0"(x));
        z = scratch.knee[2];
        y += delta_y;
        scratch.final_origin[0] = x;
        scratch.final_origin[1] = y;
        scratch.combined.position[0] = x;
        scratch.combined.position[1] = y;
        z += delta_z;
        scratch.final_origin[2] = z;
        scratch.combined.position[2] = z;
        MulMatrix0(multiply_left, multiply_right, multiply_out);
    }
    CompMatrixLV(&scratch.combined, &scratch.lower, &scratch.lower);
    ApplyMatrixLV((const uint8_t *)&scratch.combined, (const uint32_t *)scratch.foot,
                  (uint32_t *)scratch.foot);
    {
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        register int32_t y __asm__("$5");
        register int32_t tx __asm__("$3");
        register int32_t ty __asm__("$4");
        register int32_t tz __asm__("$4");
#define READ_HALF(value, field) value = *(volatile uint16_t *)&field
        second = scratch.foot[0];
        tx = scratch.combined.position[0];
        y = scratch.foot[1];
        ty = scratch.combined.position[1];
        second += tx;
        y += ty;
        ((volatile int32_t *)scratch.foot)[0] = second;
        second = scratch.foot[2];
        tz = scratch.combined.position[2];
        READ_HALF(first, scratch.upper.rotation[1]);
        ((volatile int32_t *)scratch.foot)[1] = y;
        y = -y;
        ((volatile int32_t *)scratch.foot)[1] = y;
        ((volatile int32_t *)scratch.foot)[2] = second + tz;
        READ_HALF(second, scratch.upper.rotation[3]);
        first = -first;
        *(volatile uint16_t *)&scratch.upper.rotation[1] = first;
        READ_HALF(first, scratch.upper.rotation[5]);
        second = -second;
        *(volatile uint16_t *)&scratch.upper.rotation[3] = second;
        READ_HALF(second, scratch.upper.rotation[7]);
        first = -first;
        *(volatile uint16_t *)&scratch.upper.rotation[5] = first;
        READ_HALF(first, scratch.lower.rotation[1]);
        second = -second;
        *(volatile uint16_t *)&scratch.upper.rotation[7] = second;
        READ_HALF(second, scratch.lower.rotation[3]);
        first = -first;
        *(volatile uint16_t *)&scratch.lower.rotation[1] = first;
        READ_HALF(first, scratch.lower.rotation[5]);
        second = -second;
        *(volatile uint16_t *)&scratch.lower.rotation[3] = second;
        READ_HALF(second, scratch.lower.rotation[7]);
        first = -first;
        *(volatile uint16_t *)&scratch.lower.rotation[5] = first;
        first = scratch.lower.position[1];
        second = -second;
        *(volatile uint16_t *)&scratch.lower.rotation[7] = second;
        READ_HALF(second, scratch.upper.rotation[0]);
        scratch.lower.position[1] = -first;
        upper_bone->matrix.rotation[0] = second;
#undef READ_HALF
    }
    upper_bone->matrix.rotation[1] = scratch.upper.rotation[1];
    upper_bone->matrix.rotation[2] = scratch.upper.rotation[2];
    upper_bone->matrix.rotation[3] = scratch.upper.rotation[3];
    upper_bone->matrix.rotation[4] = scratch.upper.rotation[4];
    upper_bone->matrix.rotation[5] = scratch.upper.rotation[5];
    upper_bone->matrix.rotation[6] = scratch.upper.rotation[6];
    upper_bone->matrix.rotation[7] = scratch.upper.rotation[7];
    upper_bone->matrix.rotation[8] = scratch.upper.rotation[8];
    lower_bone->matrix = scratch.lower;
    foot_bone->matrix.position[0] = scratch.foot[0];
    foot_bone->matrix.position[1] = scratch.foot[1];
    foot_bone->matrix.position[2] = scratch.foot[2];
    upper_bone->frame[44] = 1;
    lower_bone->frame[44] = 1;
    foot_bone->frame[44] = 1;
#undef COPY_MIRRORED_POS
#undef COPY_MIRRORED_ROT
}
