#include "sf3/recovered.h"

/* SF3 MAIN 0x80048E70 (908 bytes). ObjectTeleportPlayer: SF2 prototype SYPHON.MAP name (0x80046B84, opcode-shape ratio
 * 0.835, best candidate). Own SF3 reconstruction following the SF1 decomp's ObjectTeleportPlayer (zm2283145 SF1
 * project branch claude/sf1-match-main, src/recovered/counterpart_matches.c, SF1 0x8002CFAC). SF3 differences: takes
 * the gobj, the object id (int), the sector and a zoom flag passed through to TerrainZoom/TerrainZoomAndOrient; in
 * multiplayer the magic sector 666 teleports to the object's initial orientation/position, otherwise it first saves
 * the current point (gSavedPointSector from the player camera, gSavedPointPos from the gobj position, gSavedPointDir
 * from the frame's third column with y negated) and reads the object's current orientation/position; the linked door
 * has category 8; for sectors >= 0 the target height is raised by 32 (gSysInfo level >= 19) or by the gobj pivot
 * height, and sector 666 / negative sectors use the player camera sector. */
typedef struct { int32_t x, y, z, pad; } SfTeleportVector;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTeleportMatrix;
void ObjectTeleportPlayer(uint8_t *gobj, int32_t id, int32_t sector, uint8_t flag)
{
    extern uint8_t **gPlayerCameraF8;
    extern int16_t gSavedPointSector;
    extern SfTeleportVector gSavedPointPos;
    extern SfTeleportVector gSavedPointDir;
    extern int16_t gSysInfo[];
    extern void objIDGetInitOrientation(int16_t id, SfTeleportVector *dir);
    extern void objIDGetInitPosition(int16_t id, SfTeleportVector *pos);
    extern void ObjectIDGetOrientation(int16_t id, SfTeleportVector *dir);
    extern void ObjectIDGetPosition(int16_t id, SfTeleportVector *pos);
    extern uint8_t *ObjectMatchToRefIDByCatID(int16_t ref, int16_t category);
    extern void TerrainZoomAndOrient(uint8_t *gobj, SfTeleportVector *pos, SfTeleportVector *dir, int32_t sector, uint8_t flag);
    extern void TerrainZoom(uint8_t *gobj, SfTeleportVector *pos, int32_t sector, uint8_t flag);
    SfTeleportVector dir;
    SfTeleportVector door_dir;
    SfTeleportVector pos;
    SfTeleportVector door_pos;
    SfTeleportVector local;
    SfTeleportVector player;
    SfTeleportMatrix *frame;
    uint8_t *door;
    SfTeleportVector *cur;
    SfTeleportMatrix *sm;
    uint8_t orient = 1;

    if (gMultiPlayerFlag && sector == 666) {
        objIDGetInitOrientation(id, &dir);
        objIDGetInitPosition(id, &pos);
    } else {
        cur = *(SfTeleportVector **)(gobj + 0xC);
        gSavedPointSector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
        gSavedPointPos = *cur;
        sm = *(SfTeleportMatrix **)(*(uint8_t **)(gobj + 8) + 0xC);
        gSavedPointDir.x = sm->m[0][2];
        gSavedPointDir.y = sm->m[1][2];
        gSavedPointDir.z = sm->m[2][2];
        gSavedPointDir.y = -gSavedPointDir.y;
        ObjectIDGetOrientation(id, &dir);
        ObjectIDGetPosition(id, &pos);
    }
    if (sector < 0) {
        player = **(SfTeleportVector **)(gobj + 0xC);
        pos.y = player.y;
        if (sector < -1) {
            orient = 0;
        } else {
            door = ObjectMatchToRefIDByCatID(id, 8);
            if (door != 0 && id != *(int16_t *)(door + 2)) {
                frame = *(SfTeleportMatrix **)(*(uint8_t **)(door + 8) + 0xC);
                door_dir.x = frame->m[0][2];
                door_dir.y = frame->m[1][2];
                door_dir.z = frame->m[2][2];
                door_dir.y = -door_dir.y;
                door_pos.x = frame->t[0];
                door_pos.y = frame->t[1];
                door_pos.z = frame->t[2];
                door_pos.y = -door_pos.y;
                if (((player.x - door_pos.x) * door_dir.x + (player.z - door_pos.z) * door_dir.z > 0)
                    != ((pos.x - door_pos.x) * door_dir.x + (pos.z - door_pos.z) * door_dir.z > 0)) {
                    EGSFrameTransformPoint((uint32_t *)&pos, 0, *(SfFrame **)(*(uint8_t **)(door + 8) + 0xC), (uint32_t *)&local);
                    local.z = -local.z;
                    EGSFrameTransformPoint((uint32_t *)&local, *(SfFrame **)(*(uint8_t **)(door + 8) + 0xC), 0, (uint32_t *)&pos);
                    dir.x = -dir.x;
                    dir.y = -dir.y;
                    dir.z = -dir.z;
                }
            }
        }
        sector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
    } else {
        if (gSysInfo[0] >= 19)
            pos.y += 32;
        else
            pos.y += MovementGobjGetPivotPointHeightAboveLowestPoint(gobj);
        if (sector == 666)
            sector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
    }
    if (orient)
        TerrainZoomAndOrient(gobj, &pos, &dir, sector, flag);
    else
        TerrainZoom(gobj, &pos, sector, flag);
}
