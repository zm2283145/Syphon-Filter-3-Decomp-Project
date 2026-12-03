#include <stdint.h>
/* Ported from SF2 src/recovered/sf2_game_sys_request_move.c; names from the SF2 SYPHON.MAP. */
#include <stddef.h>

void GameSysRequestMove(int request)
{
    extern short gMoveRequestCount;
    extern int gMoveRequests[];
    short count = gMoveRequestCount;
    if (count < 30) {
        gMoveRequestCount = count + 1;
        gMoveRequests[count] = request;
    }
}
