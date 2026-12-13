#include <stdint.h>

void SF3ObjVehMarkPart(uint8_t *part, void *arg)
{
    (void)arg;
    part[36] |= 0x80;
}
