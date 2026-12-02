#include "sf3/recovered.h"

/* SF2's mapped callees name these roles; SF3 call addresses come from INIT. */
extern void sf3_shadow_create_texture_role(void);
extern void sf3_shadow_load_texture_role(void);

void ShadowCreateAndLoadTexture(void)
{
    sf3_shadow_create_texture_role();
    sf3_shadow_load_texture_role();
}
