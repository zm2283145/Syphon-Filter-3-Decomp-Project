/* NPCWalkToPoint: name and globals from the SF2 prototype SYPHON.MAP (NPCWalkToPoint 0x80079938). */
#include <stdint.h>

extern int32_t pathInfo;
extern short pointActionMoveMode;
extern void NPCDeltaToPathPoint(int32_t path, uint8_t *gobj, int point, uint8_t *out);
extern void NPCNavigateActionPath(uint8_t *gobj);

void NPCWalkToPoint(uint8_t *gobj)
{
    uint8_t *brain = *(uint8_t **)(gobj + 28);
    uint8_t *info = *(uint8_t **)(brain + 8);

    if (*(short *)(info + 40) == 0x7FFE) {
        int32_t flags;
        NPCDeltaToPathPoint(pathInfo, gobj, brain[18], info + 16);
        *(short *)(info + 40) = 0x7FFF;
        flags = *(int32_t *)brain;
        pointActionMoveMode = 6;
        *(int32_t *)brain = flags | 0x400;
    } else if (!(*(int32_t *)brain & 0x400)) {
        info[53] = 7;
        NPCNavigateActionPath(gobj);
    }
}



