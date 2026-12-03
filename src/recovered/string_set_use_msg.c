#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/string_messages.c, SF2 retail 0x800A9B24); names from the SF2 SYPHON.MAP. */

SfAddress StringSetUseMsg(int32_t id, int32_t info_index, int32_t type)
{
    typedef struct { uint8_t pad[0x2A]; uint8_t kind; uint8_t pad2[5]; int32_t link; uint8_t pad3[0x18]; } SfInfo;
    extern SfAddress gUseMsgs[];
    extern uint8_t *gameObjectsInfo_far[];
    extern SfAddress *gGobjArray_far[];
    extern SfAddress gStringTable[];
    extern uint8_t gWeaponInfo[];
    SfAddress msg = gUseMsgs[type * 4];
    uint8_t *target;
    int32_t link;
    int32_t n;
    if (type == 41) {
        link = ((SfInfo *)gameObjectsInfo_far[0])[info_index].link;
        if (link != -1) {
            if (((SfInfo *)gameObjectsInfo_far[0])[info_index].kind == 0x55)
                msg = gUseMsgs[39 * 4];
            else {
                target = (uint8_t *)gGobjArray_far[0][link];
                if (target != 0 && target[0x26] == 0xC)
                    msg = gStringTable[14];
            }
        }
    } else if (type == 22) {
        if ((n = gWeaponInfo[0x325]) >= 2)
            msg = gUseMsgs[23 * 4];
    } else if (type == 24) {
        if ((n = gWeaponInfo[0x349]) >= 2)
            msg = gUseMsgs[25 * 4];
    }
    return msg;
}
