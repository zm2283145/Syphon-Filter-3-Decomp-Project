#include <stdint.h>
#include <stddef.h>

/* Ported from SF2 src/recovered/sf2_check_end_of_stream_callback.c; names
 * from the SF2 SYPHON.MAP and PsyQ libcd. */
extern int CdControl(unsigned char com, unsigned char *param, unsigned char *result);
extern int CdPosToInt(unsigned char *position);
extern char *gStreamFilePointer;
extern void EGSFileStreamPause(int pause);

void checkEndOfStreamCallback(void)
{
    uint8_t result[8];
    uint8_t position[4];
    if (CdControl(16, 0, result) == 1) {
        position[0] = result[0];
        position[1] = result[1];
        position[2] = result[2];
        if (CdPosToInt(position) > *(int *)(gStreamFilePointer + 8) - 12)
            EGSFileStreamPause(1);
    }
}