#ifndef SF3_LEVEL_ENTRY_H
#define SF3_LEVEL_ENTRY_H

#include <stdint.h>
#include "sf3/mission_names.h"

/* LevelSpecificInit supplies the interface mode in a0. The current five
 * implementations ignore it. Each entry belongs to a different FOG bank. */
typedef void Sf3LevelEntry(int32_t mode);
extern Sf3LevelEntry GenericInit;
extern Sf3LevelEntry Jungle3Init;
extern Sf3LevelEntry Africa1Init;
extern Sf3LevelEntry AFRICA2Init;
extern Sf3LevelEntry Arena1Init;
extern Sf3LevelEntry *const gLevelSpecificInit[39];

#endif
