/* MovementRemoveGobj: name from the SF2 prototype SYPHON.MAP; struct layouts are guesses. */
#include <stdint.h>
#include <stddef.h>

typedef struct MovementInfo MovementInfo;
typedef struct MovementGobj {
    uint8_t pad[12];
    MovementInfo *move;
} MovementGobj; /* layout guess */
struct MovementInfo {
    uint8_t pad0[260];
    int32_t flags;
    uint8_t pad1[132];
    MovementGobj *next;
}; /* layout guess: flags at +260, list link at +396 */

extern MovementGobj *mMovementList;

int MovementRemoveGobj(MovementGobj *gobj)
{
    MovementGobj *cur;
    MovementGobj *prev;

    if (gobj == NULL) {
        return 0;
    }
    if (gobj->move == NULL) {
        return 0;
    }
    cur = mMovementList;
    prev = NULL;
    while (cur != gobj) {
        if (cur == NULL) {
            break;
        }
        prev = cur;
        cur = cur->move->next;
    }
    if (cur == NULL) {
        return 0;
    }
    if (prev == NULL) {
        mMovementList = gobj->move->next;
    } else {
        prev->move->next = gobj->move->next;
    }
    gobj->move->flags &= ~0x1000;
    return 1;
}
