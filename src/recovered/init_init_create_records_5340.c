/* SF3 retail BIN/INIT.OVL +0x5340. Name is a guess: creates up to eight objects from the
 * 92-byte records at 0x8012B1E0, stopping at the first record with no count. */
#include "sf2/recovered.h"

typedef struct InitRecord92View {
    int32_t unknown_00;
    int32_t count;
    uint8_t data[64];
    uint8_t unknown_48[16];
    uint8_t byte_58;
    uint8_t byte_59;
    uint8_t unknown_5a[2];
} InitRecord92View;

extern InitRecord92View initRecords_8012B1E0[8];
extern uint8_t *InitNative_80016E68(InitRecord92View *record, uint8_t *data, int32_t count, uint8_t *extra, int32_t flags);

void InitCreateRecords_5340(void)
{
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t *object;
        if (initRecords_8012B1E0[i].count <= 0) {
            break;
        }
        object = InitNative_80016E68(&initRecords_8012B1E0[i], initRecords_8012B1E0[i].data,
                                     initRecords_8012B1E0[i].count, initRecords_8012B1E0[i].unknown_48, 0);
        object[6] = initRecords_8012B1E0[i].byte_59;
        object[5] = initRecords_8012B1E0[i].byte_58;
    }
}
