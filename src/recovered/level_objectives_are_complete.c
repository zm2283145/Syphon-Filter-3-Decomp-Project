#include <stdint.h>
#include <stddef.h>

/* mLevelObjectives and gObjectives are SF2 prototype SYPHON.MAP names.
 * Authored views: mLevelObjectives starts with the objective count and keeps
 * one pending byte per objective at +0x96; gObjectives (GP-relative) points
 * at a record whose +4 word masks completed objectives. An unused local
 * reproduces the retail 8-byte frame. */
typedef struct SfLevelObjectives {
    int count;
    unsigned char unknown_04[0x92];
    unsigned char pending[32];
} SfLevelObjectives;

extern SfLevelObjectives mLevelObjectives;
extern unsigned int *gObjectives;

int iLevelObjectivesAreComplete(void)
{
    int unused[1];
    int count = mLevelObjectives.count;
    int i;
    for (i = 0; i < count; i++) {
        unsigned int *objectives = gObjectives;
        if (objectives && (objectives[1] & (1 << i)))
            continue;
        if (mLevelObjectives.pending[i])
            return 0;
    }
    return 1;
}