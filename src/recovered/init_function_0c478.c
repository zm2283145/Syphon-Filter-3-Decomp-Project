#include <stdint.h>

typedef struct {
    int32_t vx, vy, vz, pad;
} InitVector;

/* SF3 INIT +0xC478: clears the x/y/z words of five consecutive vectors at +0x1330
 * of the passed object. Placeholder offset name; no SF1/SF2 name is attested. */
void InitFunction_0C478(uint8_t *object)
{
    InitVector *v = (InitVector *)(object + 0x1330);

    v[0].vx = 0; v[0].vy = 0; v[0].vz = 0;
    v[1].vx = 0; v[1].vy = 0; v[1].vz = 0;
    v[2].vx = 0; v[2].vy = 0; v[2].vz = 0;
    v[3].vx = 0; v[3].vy = 0; v[3].vz = 0;
    v[4].vx = 0; v[4].vy = 0; v[4].vz = 0;
}