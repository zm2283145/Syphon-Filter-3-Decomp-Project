#include <stdint.h>

/* SF3 INIT +0x2FAC: returns the constant 0x188 (a record size). It sits between
 * InitFunction_02EDC and InitFunction_030A8. Placeholder offset name; no SF1/SF2 name
 * is attested. */
int32_t InitFunction_02FAC(void)
{
    return 0x188;
}