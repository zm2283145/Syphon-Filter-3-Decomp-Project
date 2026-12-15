#ifndef SF3_LEVEL_ENTRY_H
#define SF3_LEVEL_ENTRY_H

#include <stdint.h>

/* LevelSpecificInit supplies the interface mode in a0. The current five
 * implementations ignore it. Each entry belongs to a different FOG bank. */
typedef void Sf3LevelEntry(int32_t mode);
extern Sf3LevelEntry SF3FOG_GenericNoOp;
extern Sf3LevelEntry SF3FOG_Jungle3Install;
extern Sf3LevelEntry SF3FOG_Africa1GatedCall;
extern Sf3LevelEntry SF3FOG_Africa2ClearState;
extern Sf3LevelEntry SF3FOG_Arena1ResetState;
extern Sf3LevelEntry *const D_8015E9C0[39];

#endif
