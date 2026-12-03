/* PlayerResetActionRecords: name is a GUESS (SF3-only routine between NPCActionDoneCAS and
 * PlayerCleanupBeforeNastiness; no SF2 map counterpart). Record layout and global names are guesses.
 * Built with cc1/as -G16 so the 12-byte records stay gp-relative as in retail. */
#include <stdint.h>
typedef struct { int16_t id; int16_t a; int16_t b; int16_t c; int32_t d; } PlayerActionRecord;
extern PlayerActionRecord gPlayerActionRecordA;
extern PlayerActionRecord gPlayerActionRecordB;
void PlayerResetActionRecords(void)
{
    gPlayerActionRecordA.id = -1;
    gPlayerActionRecordA.a = 0;
    gPlayerActionRecordA.b = 0;
    gPlayerActionRecordA.c = 0;
    gPlayerActionRecordA.d = 0;
    gPlayerActionRecordB.id = -1;
    gPlayerActionRecordB.a = 0;
    gPlayerActionRecordB.b = 0;
    gPlayerActionRecordB.d = 0;
}

