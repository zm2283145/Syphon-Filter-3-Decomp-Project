#include "sf3/recovered.h"

/* DeactivateCurrentTerrain: name from the SF2 prototype SYPHON.MAP (neighbour after GSDeactivateGameObject, same 408-byte size and references as SF2 0x8009E14C); deactivates the camera sector and its adjacent sectors and turns off sound for their non-player objects via SHReq. */

/* Names from the SF2 prototype SYPHON.MAP (same 408-byte size and references as SF2 0x8009E14C). */
typedef struct SfActivationList {
    int32_t count_00;
    uint8_t **objects_04;
} SfActivationList;

extern uint8_t gPlayerInfo[];
extern uint8_t *gLevData;
extern SfActivationList *objActivationList;
extern void DeactivateSector(int32_t index);
extern void SHReq(int32_t id, int32_t on);

extern uint8_t **gPlayerCamera[] __asm__("gPlayerInfo+0xF8");
#define CURRENT_SECTOR (*(int16_t *)(*gPlayerCamera[0] + 0x1A0))

void DeactivateCurrentTerrain(void)
{
    int32_t k = 0;
    int32_t n = 0;
    int32_t sector;
    int32_t i;
    SfActivationList *list;
    uint8_t *gobj;
    uint8_t *adjacent = gLevData + 0x6C;

    if (CURRENT_SECTOR == -1)
        return;
    do {
        sector = (adjacent + CURRENT_SECTOR * 16 + k)[0x24];
        if (sector == 0xFF || n == 14)
            sector = CURRENT_SECTOR;
        if (sector != 0xFE) {
            list = &objActivationList[sector];
            DeactivateSector(sector);
            for (i = 0; i < list->count_00; i++) {
                gobj = *(uint8_t **)(list->objects_04[i] + 0x34);
                if (gobj && gobj != *(uint8_t **)gPlayerInfo && gobj != *(uint8_t **)(gPlayerInfo + 0x594) &&
                    **(int32_t **)(gobj + 8))
                    SHReq(*(int16_t *)(gobj + 2), 0);
            }
        }
        k++;
        n++;
    } while (sector != CURRENT_SECTOR);
}