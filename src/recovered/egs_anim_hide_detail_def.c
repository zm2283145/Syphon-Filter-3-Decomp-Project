#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_egsanim_hide_detail_def.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void EGSAnimHideDetailDef(char *def)
{
    extern void EGSAnimInitBox(char *, int);
    char *anim;
    def[10] &= ~4;
    anim = *(char **)(def + 0x10);
    EGSAnimInitBox(anim, *(int *)(anim + 0x20));
}
