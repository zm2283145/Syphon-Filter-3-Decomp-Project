#include "sf3/recovered.h"

/* iSectorPostObjectMessages: GUESSED name (SF3-only routine between TerrainGetCollisionSector and TerrainUpdateActivation, no SYPHON.MAP counterpart). */

/* GUESSED name: SF3-only routine between TerrainGetCollisionSector and TerrainUpdateActivation (no SYPHON.MAP
 * counterpart). Walks the sector's object list (+0x8C, next link at +8) and posts message 9/2 for every linked game
 * object (flag 0x2000, index in the low 10 bits) whose gobj has flag 0x40 at +0x24. */
typedef struct SfSectorObjNode {
    int16_t *object_00;
    uint32_t data_04;
    struct SfSectorObjNode *next_08;
} SfSectorObjNode;

void iSectorPostObjectMessages(uint8_t *sector)
{
    SfSectorObjNode *node;

    for (node = *(SfSectorObjNode **)(sector + 140); node != 0; node = node->next_08) {
        int32_t flags = node->object_00[10];

        if (flags & 0x2000) {
            uint8_t *gobj = (uint8_t *)gGobjArray[flags & 0x3FF];

            if (gobj[36] & 0x40) {
                SysPostMessage(9, 2, 0xFFFE, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
            }
        }
    }
}