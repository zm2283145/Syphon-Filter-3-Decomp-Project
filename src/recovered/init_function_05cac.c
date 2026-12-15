/* SF3 retail BIN/INIT.OVL +0x5CAC (512 bytes). Placeholder offset name; no SF1/SF2 name
 * is attested. Grows a model's local bounding box to at least `size` along the box axis
 * that is most closely aligned with world Y: the model matrix is copied with its
 * off-diagonal signs flipped (a transpose-style inverse), its columns are spread into
 * three VECTORs, and the axis whose Y component has the largest magnitude is widened by
 * the shortfall, on the side chosen by the sign of that component.
 * Fresh C from the SF3 disassembly. Keys: abs() is gcc's ABS_EXPR (bgez/negu); the
 * branchless max(shortfall, 0) (slt/negu/and) is jump.c's store-flag conversion of
 * `d = 0; if (size - extent > 0) d = size - extent;`, with the extent in a named local. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } InitVector5CAC;
typedef struct { int16_t m[3][3]; int32_t t[3]; } InitMatrix5CAC;
typedef struct { InitVector5CAC min; InitVector5CAC max; } InitBox5CAC;
typedef struct { uint8_t unk0[0xC]; InitMatrix5CAC *matrix; InitBox5CAC *box; } InitModel5CAC;
typedef struct InitObject5CAC { uint8_t unk0[8]; InitModel5CAC *model; } InitObject5CAC;

int abs(int);

void InitFunction_05CAC(InitObject5CAC *object, int32_t size)
{
    InitModel5CAC *model = object->model;
    InitMatrix5CAC m;
    InitMatrix5CAC *src;
    InitVector5CAC axis[3];
    InitBox5CAC *box;
    int32_t ax, ay, az, big, grow, yz, extent;

    if (model == 0)
        return;
    src = model->matrix;
    box = model->box;
    m.m[0][0] = src->m[0][0];
    m.m[0][1] = -src->m[0][1];
    m.m[0][2] = src->m[0][2];
    m.m[1][0] = -src->m[1][0];
    m.m[1][1] = src->m[1][1];
    m.m[1][2] = -src->m[1][2];
    m.m[2][0] = src->m[2][0];
    m.m[2][1] = -src->m[2][1];
    m.m[2][2] = src->m[2][2];
    axis[0].vx = m.m[0][0]; axis[0].vy = m.m[1][0]; axis[0].vz = m.m[2][0];
    axis[1].vx = m.m[0][1]; axis[1].vy = m.m[1][1]; axis[1].vz = m.m[2][1];
    axis[2].vx = m.m[0][2]; axis[2].vy = m.m[1][2]; axis[2].vz = m.m[2][2];
    ay = abs(axis[1].vy);
    yz = ay;
    ax = abs(axis[0].vy);
    az = abs(axis[2].vy);
    if (ay < az)
        yz = az;
    big = ax;
    if (big < yz)
        big = yz;
    if (big == ax) {
        extent = box->max.vx - box->min.vx;
        grow = 0;
        if (size - extent > 0)
            grow = size - extent;
        if (axis[0].vy >= 0)
            box->max.vx += grow;
        else
            box->min.vx -= grow;
    } else if (big == ay) {
        extent = box->max.vy - box->min.vy;
        grow = 0;
        if (size - extent > 0)
            grow = size - extent;
        if (axis[1].vy >= 0)
            box->min.vy -= grow;
        else
            box->max.vy += grow;
    } else if (big == az) {
        extent = box->max.vz - box->min.vz;
        grow = 0;
        if (size - extent > 0)
            grow = size - extent;
        if (axis[2].vy >= 0)
            box->max.vz += grow;
        else
            box->min.vz -= grow;
    }
}
