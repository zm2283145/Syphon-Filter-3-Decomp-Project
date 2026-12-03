#include "sf3/recovered.h"

/* Authored views: a path object stores its level path ID at +2 and its owner
 * frame at +8 -> +0x0c; level path info holds a point count and a table of
 * 8-byte int16 points. Original layouts are unavailable. */
typedef struct SfPathOwnerView {
    uint8_t unknown_00[0x0c];
    SfFrame *frame;
} SfPathOwnerView;

typedef struct SfPathView {
    int16_t unknown_00;
    int16_t path_id;
    uint8_t unknown_04[4];
    SfPathOwnerView *owner;
} SfPathView;

typedef struct SfPathPoint8 {
    int16_t x, y, z, unknown_06;
} SfPathPoint8;

typedef struct SfPathInfoView {
    int32_t count;
    SfPathPoint8 *points;
} SfPathInfoView;

extern void LevelGetPathInfo(int32_t id, int32_t *velocity, SfPathInfoView **info);
extern void EGSFrameUpdateHierarchy(SfFrame *frame);

int32_t PathGetVelocity(SfPathView *path)
{
    int32_t velocity;
    SfPathInfoView *info = NULL;
    LevelGetPathInfo(path->path_id, &velocity, &info);
    return velocity;
}

int32_t PathGetNumPoints(SfPathView *path)
{
    int32_t velocity;
    SfPathInfoView *info = NULL;
    LevelGetPathInfo(path->path_id, &velocity, &info);
    return info->count;
}

void PathGetPoint(SfPathView *path, int32_t point, int32_t *position)
{
    int32_t velocity;
    SfPathInfoView *info = NULL;
    SfPathInfoView *found;
    LevelGetPathInfo(path->path_id, &velocity, &info);
    found = info;
    position[0] = found->points[point].x;
    position[1] = found->points[point].y;
    position[2] = found->points[point].z;
}

void PathSetPositionToPoint(SfPathView *path, int32_t point)
{
    SfFrame *frame = path->owner->frame;
    int32_t position[4];
    PathGetPoint(path, point, position);
    EGSFrameSetPosition(frame, NULL, (uint32_t *)position);
    EGSFrameUpdateHierarchy(frame);
}