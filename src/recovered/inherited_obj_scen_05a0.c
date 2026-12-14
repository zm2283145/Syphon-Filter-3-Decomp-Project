/* MIT SF2 2f5565d0c314a98c7503528783854f870504c482; inherited on disc, not an SF3 runtime binding. */
#include "sf2/recovered.h"

/* OBJ_SCEN.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_scen_* section symbols. */

/* AUTHORED name: OBJ_SCEN.BNR +0x05A0 (no SYPHON.MAP symbol). Stores 1 and count-1 into module statics +0x11E2/+0x11E0 ($s7 base). No in-module reference (no bal, s7 pointer or data word); closed CFG between the jr ra of +0x560 and its own jr ra. */
void OBJ_SCEN_05A0(int32_t count)
{
    extern int16_t OBJ_SCEN_D_11E0;
    extern int16_t OBJ_SCEN_D_11E2;
    OBJ_SCEN_D_11E2 = 1;
    OBJ_SCEN_D_11E0 = count - 1;
}
