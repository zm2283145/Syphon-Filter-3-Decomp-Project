/* MENU +0x329C and MENU2 +0x3204: independent empty enter callbacks
 * selected through the mode tables at +0x91AC/+0x8CA8. iMenuSetMenu
 * passes a mode argument and ignores returns. The neutral offset name
 * is retained because no original SF3 symbol name is attested.
 * The same return bytes elsewhere do not establish these identities;
 * table entries and complete preceding native boundaries do. */
#include <stdint.h>

void MenuFunction_0329C(int32_t mode)
{
}
