/* Adapted from the MIT SF2 team source src/recovered/sf2_bones_mod_rotate_arm.c.
 * FORCED: register bindings, empty compiler constraints, scratch layout,
 * indexed pointer arithmetic and volatile mirrored component accesses. */
#include "sf3/recovered.h"

void iBonesModRotateArm(uint8_t *input_skeleton, int32_t side, const int32_t *axis, int32_t amplitude,
                        int32_t input_alternate, const uint8_t *input_flags)
{
    typedef struct ArmMatrix {
        uint16_t rotation[9];
        uint16_t pad;
        int32_t position[3];
    } ArmMatrix;
    typedef struct ArmBone {
        ArmMatrix matrix;
        uint8_t *frame;
    } ArmBone;
    extern void EGSQuatFromAngleAxis(int32_t * angle_axis, int32_t * quat);
    extern void EGSQuatToMatrixRot(int32_t * quat, uint16_t * rotation);
    extern void MulMatrix0(const ArmMatrix *left, const ArmMatrix *right, ArmMatrix *out);
    extern void CompMatrixLV(const ArmMatrix *left, const ArmMatrix *right, ArmMatrix *out);
    ArmMatrix upper;
    ArmMatrix lower;
    int32_t shoulder[4];
    int32_t wrist[4];
    volatile int32_t bend[4];
    ArmMatrix rotate;
    int32_t scaled[4];
    int32_t origin[4];
    int32_t angle_axis[4];
    int32_t unit[4];
    register uint8_t *skeleton __asm__("$8");
    register int32_t alternate __asm__("$9");
    register const uint8_t *flags __asm__("$10");
    register uint8_t *bones __asm__("$5");
    register ArmBone *upper_bone __asm__("$17");
    register ArmBone *lower_bone __asm__("$19");
    register ArmBone *wrist_bone __asm__("$20");
    register int32_t blend __asm__("$16");
    register const int32_t *axis_data __asm__("$18");
    register int32_t sign __asm__("$7");
    register ArmMatrix *upper_result __asm__("$21");
    int32_t magnitude;
    register int32_t wrist_index __asm__("$3");
    register int32_t lower_index __asm__("$4");
    register int32_t upper_index __asm__("$2");
    register int32_t mirrored_x __asm__("$5");
    register int32_t mirrored_y __asm__("$6");
    register int32_t mirrored_z __asm__("$4");

#define KEEP_INT(value) __asm__("" : "=r"(value) : "0"(value))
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
    alternate = input_alternate;
    flags = input_flags;
    __asm__("" : "=r"(alternate), "=r"(flags) : "0"(alternate), "1"(flags));
    skeleton = input_skeleton;
    KEEP_INT(skeleton);
    axis_data = axis;
    KEEP_INT(axis_data);
    blend = amplitude;
    KEEP_INT(blend);
    if (!alternate)
        return;
    if (side == 1) {
        upper_index = 11;
        lower_index = 9;
        wrist_index = 8;
        sign = 1;
    } else {
        upper_index = 5;
        lower_index = 3;
        wrist_index = 2;
        sign = -1;
    }
    upper_index <<= 2;
    lower_index <<= 2;
    __asm__(""
            : "=r"(lower_index), "=r"(upper_index), "=r"(sign)
            : "0"(lower_index), "1"(upper_index), "2"(sign));
    bones = *(uint8_t **)(skeleton + 24);
    __asm__("" : "=r"(bones) : "0"(bones));
    wrist_index <<= 2;
    upper_index += (uintptr_t)bones;
    lower_index += (uintptr_t)bones;
    wrist_index += (uintptr_t)bones;
    upper_bone = *(ArmBone **)(uintptr_t)upper_index;
    lower_bone = *(ArmBone **)(uintptr_t)lower_index;
    wrist_bone = *(ArmBone **)(uintptr_t)wrist_index;
    __asm__(""
            : "=r"(upper_bone), "=r"(lower_bone), "=r"(wrist_bone), "=r"(blend)
            : "0"(upper_bone), "1"(lower_bone), "2"(wrist_bone), "3"(blend));
    upper.rotation[0] = upper_bone->matrix.rotation[0];
    mirrored_x = -(int32_t)upper_bone->matrix.rotation[1];
    upper.rotation[1] = mirrored_x;
    upper.rotation[2] = upper_bone->matrix.rotation[2];
    upper.rotation[3] = -upper_bone->matrix.rotation[3];
    mirrored_y = upper_bone->matrix.rotation[4];
    upper.rotation[4] = mirrored_y;
    upper.rotation[5] = -upper_bone->matrix.rotation[5];
    upper.rotation[6] = upper_bone->matrix.rotation[6];
    mirrored_z = -(int32_t)upper_bone->matrix.rotation[7];
    upper.rotation[7] = mirrored_z;
    upper.rotation[8] = upper_bone->matrix.rotation[8];
    COPY_MIRRORED_ROT(lower, lower_bone->matrix);
    lower.position[0] = lower_bone->matrix.position[0];
    upper_result = &upper;
    __asm__("" : "=r"(upper_result) : "0"(upper_result));
    {
        register int32_t tmp __asm__("$2");
        register int32_t last __asm__("$3");
        /* The shifts fill the translation loads' delay slots on the retail compiler. */
#define LOAD_SHIFT(value, field, half, shift)                                                                \
    value = *(volatile int32_t *)&field;                                                                     \
    __asm__("" : "=r"(half) : "0"(half), "r"(value));                                                        \
    half = shift(half);                                                                                      \
    KEEP_INT(half)
#define sll(n) ((uint32_t)(n) << 16)
#define sra(n) ((int32_t)(n) >> 16)
        LOAD_SHIFT(tmp, lower_bone->matrix.position[1], mirrored_x, sll);
        lower.position[1] = -tmp;
        LOAD_SHIFT(tmp, lower_bone->matrix.position[2], mirrored_x, sra);
        lower.position[2] = tmp;

        LOAD_SHIFT(tmp, upper_bone->matrix.position[0], mirrored_y, sll);
        shoulder[0] = tmp;
        LOAD_SHIFT(tmp, upper_bone->matrix.position[1], mirrored_y, sra);
        ((volatile int32_t *)shoulder)[1] = tmp;
        last = upper_bone->matrix.position[2];
        KEEP_INT(last);
        shoulder[1] = -tmp;
        shoulder[2] = last;

        LOAD_SHIFT(tmp, wrist_bone->matrix.position[0], mirrored_z, sll);
        wrist[0] = tmp;
        LOAD_SHIFT(tmp, wrist_bone->matrix.position[1], mirrored_z, sra);
#undef LOAD_SHIFT
#undef sll
#undef sra
        ((volatile int32_t *)wrist)[1] = tmp;
        last = wrist_bone->matrix.position[2];
        KEEP_INT(last);
        tmp = -tmp;
        KEEP_INT(tmp);
        bend[0] = mirrored_x;
        bend[1] = mirrored_y;
        bend[2] = mirrored_z;
        mirrored_x = -mirrored_x;
        mirrored_y = -mirrored_y;
        mirrored_z = -mirrored_z;
        wrist[1] = tmp;
        bend[0] = mirrored_x;
        bend[1] = mirrored_y;
        bend[2] = mirrored_z;
        wrist[2] = last;
        if (mirrored_y > 0)
            blend = -alternate;
        if (mirrored_y >= 0 && !(flags[2] & 1))
            return;
    }

    {
        register int32_t negative_sign __asm__("$2") = -sign;
        KEEP_INT(negative_sign);
        blend *= negative_sign;
    }
    scaled[0] = EGSMathFIXMul(axis_data[0], blend);
    {
        register int32_t y_scale __asm__("$2") = EGSMathFIXMul(axis_data[1], blend);
        scaled[1] = y_scale;
        __asm__("" : : : "memory");
    }
    {
        register int32_t component __asm__("$4") = axis_data[2];

        scaled[2] = EGSMathFIXMul(component, blend);
    }
    magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)scaled, (uint32_t *)unit);
    {
        register int32_t *angle_data __asm__("$16");
        axis_data = origin;
        KEEP_INT(axis_data);
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = angle_axis;
        KEEP_INT(angle_data);
        angle_axis[0] = magnitude >> 12;
        angle_axis[1] = unit[0];
        angle_axis[2] = unit[1];
        angle_axis[3] = unit[2];
        EGSQuatFromAngleAxis(angle_data, (int32_t *)axis_data);
        /* As in MovementGobjUpdatePosition, recompute the matrix address after conversion. */
        __asm__("" : : "i"(&&compose));
        EGSQuatToMatrixRot((int32_t *)axis_data, rotate.rotation);
    compose:;
    }
    {
        register ArmMatrix *rotate_matrix __asm__("$16");
        register int32_t x __asm__("$7");
        register int32_t y __asm__("$3");
        register int32_t z __asm__("$2");
        register int32_t x_offset __asm__("$2");
        register int32_t y_offset __asm__("$8");
        register int32_t z_offset __asm__("$9");
        register ArmMatrix *multiply_left __asm__("$4");
        register ArmMatrix *multiply_right __asm__("$5");
        register ArmMatrix *multiply_out __asm__("$6");
        rotate_matrix = &rotate;
        KEEP_INT(rotate_matrix);
        origin[0] = -shoulder[0];
        origin[1] = -shoulder[1];
        origin[2] = -shoulder[2];
        ApplyMatrixLV((const uint8_t *)rotate_matrix, (const uint32_t *)axis_data, (uint32_t *)axis_data);
        multiply_left = rotate_matrix;
        multiply_right = upper_result;
        KEEP_INT(multiply_right);
        multiply_out = multiply_right;
        __asm__(""
                : "=r"(multiply_left), "=r"(multiply_right), "=r"(multiply_out)
                : "0"(multiply_left), "1"(multiply_right), "2"(multiply_out));
        x = shoulder[0];
        x_offset = origin[0];
        y = shoulder[1];
        y_offset = origin[1];
        z_offset = origin[2];
        x += x_offset;
        z = shoulder[2];
        y += y_offset;
        z += z_offset;
        origin[0] = x;
        origin[1] = y;
        rotate.position[0] = x;
        rotate.position[1] = y;
        origin[2] = z;
        rotate.position[2] = z;
        MulMatrix0(multiply_left, multiply_right, multiply_out);
        CompMatrixLV(rotate_matrix, &lower, &lower);
        {
            register const uint8_t *matrix_arg __asm__("$4") = (const uint8_t *)rotate_matrix;
            register uint32_t *wrist_arg __asm__("$5");
            wrist_arg = (uint32_t *)wrist;
            KEEP_INT(wrist_arg);
            ApplyMatrixLV(matrix_arg, wrist_arg, wrist_arg);
        }
    }
    {
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        register int32_t y __asm__("$5");
        register int32_t tx __asm__("$3");
        register int32_t ty __asm__("$4");
        register int32_t tz __asm__("$4");
#define READ_HALF(value, field) value = *(volatile uint16_t *)&field
        second = wrist[0];
        tx = rotate.position[0];
        y = wrist[1];
        ty = rotate.position[1];
        second += tx;
        y += ty;
        KEEP_INT(y);
        ((volatile int32_t *)wrist)[0] = second;
        second = *(volatile int32_t *)&wrist[2];
        tz = *(volatile int32_t *)&rotate.position[2];
        READ_HALF(first, upper.rotation[1]);
        ((volatile int32_t *)wrist)[1] = y;
        y = -y;
        KEEP_INT(y);
        ((volatile int32_t *)wrist)[1] = y;
        __asm__ volatile("" : "=m"(wrist[1]) : "m"(wrist[1]), "r"(second), "r"(tz));
        ((volatile int32_t *)wrist)[2] = second + tz;
        READ_HALF(second, upper.rotation[3]);
        first = -first;
        *(volatile uint16_t *)&upper.rotation[1] = first;
        READ_HALF(first, upper.rotation[5]);
        second = -second;
        *(volatile uint16_t *)&upper.rotation[3] = second;
        READ_HALF(second, upper.rotation[7]);
        first = -first;
        *(volatile uint16_t *)&upper.rotation[5] = first;
        READ_HALF(first, lower.rotation[1]);
        second = -second;
        *(volatile uint16_t *)&upper.rotation[7] = second;
        READ_HALF(second, lower.rotation[3]);
        first = -first;
        *(volatile uint16_t *)&lower.rotation[1] = first;
        READ_HALF(first, lower.rotation[5]);
        second = -second;
        *(volatile uint16_t *)&lower.rotation[3] = second;
        READ_HALF(second, lower.rotation[7]);
        first = -first;
        *(volatile uint16_t *)&lower.rotation[5] = first;
        first = lower.position[1];
        KEEP_INT(first);
        second = -second;
        *(volatile uint16_t *)&lower.rotation[7] = second;
        READ_HALF(second, upper.rotation[0]);
        lower.position[1] = -first;
        upper_bone->matrix.rotation[0] = second;
#undef READ_HALF
    }
    upper_bone->matrix.rotation[1] = upper.rotation[1];
    upper_bone->matrix.rotation[2] = upper.rotation[2];
    upper_bone->matrix.rotation[3] = upper.rotation[3];
    upper_bone->matrix.rotation[4] = upper.rotation[4];
    upper_bone->matrix.rotation[5] = upper.rotation[5];
    upper_bone->matrix.rotation[6] = upper.rotation[6];
    upper_bone->matrix.rotation[7] = upper.rotation[7];
    upper_bone->matrix.rotation[8] = upper.rotation[8];
    lower_bone->matrix = lower;
    wrist_bone->matrix.position[0] = wrist[0];
    wrist_bone->matrix.position[1] = wrist[1];
    wrist_bone->matrix.position[2] = wrist[2];
    upper_bone->frame[44] = 1;
    lower_bone->frame[44] = 1;
    wrist_bone->frame[44] = 1;
#undef COPY_MIRRORED_ROT
#undef KEEP_INT
}
