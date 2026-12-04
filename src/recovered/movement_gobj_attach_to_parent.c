#include <stdint.h>
#include <stddef.h>

/* MovementGobjAttachToParent: SF2 prototype SYPHON.MAP name (already the call-target name used by
 * matched callers). Attaches a movement game object to a parent (or detaches it when parent is NULL):
 * refuses when the object's frame is itself bound, unlinks the old parent, detaches whatever the new
 * parent carried, clears the two relative-offset records when the parent changes and re-links the
 * frame hierarchy. Field names are guesses. */
typedef struct { int32_t v[4]; } Rec16;

typedef struct MoveGobj MoveGobj;
typedef struct {
    uint8_t pad0[356];
    Rec16 offset;
    Rec16 offset2;
    MoveGobj *parent;
    MoveGobj *child;
} MoveInfo;

typedef struct {
    uint8_t pad0[12];
    uint8_t *frame;
} MoveModel;

struct MoveGobj {
    uint8_t pad0[8];
    MoveModel *model;
    MoveInfo *info;
};

extern const Rec16 D_8010D4BC;
extern void MovementGobjDetachFromParent(MoveGobj *gobj);
extern void EGSFrameUpdateNode(void *frame);
extern void EGSFrameAddNode(void *frame, void *parent);

void MovementGobjAttachToParent(MoveGobj *gobj, MoveGobj *parent)
{
    uint8_t *parentFrame = NULL;
    MoveGobj *old;
    uint8_t *frame;
    Rec16 zero;

    if (gobj->info->parent == NULL) {
        uint8_t *b = *(uint8_t **)(gobj->model->frame + 32);
        int32_t bound = 0;
        if (b != NULL)
            bound = *(int32_t *)(b + 32);
        if (bound != 0)
            return;
    }
    if (gobj != NULL && gobj->info == NULL)
        return;
    if (parent != NULL && parent->info == NULL)
        return;
    old = gobj->info->parent;
    if (old != NULL)
        old->info->child = NULL;
    gobj->info->parent = parent;
    frame = gobj->model->frame;
    if (parent != NULL) {
        if (parent->info->child != NULL)
            MovementGobjDetachFromParent(parent->info->child);
        parent->info->child = gobj;
        parentFrame = parent->model->frame;
    }
    if (parent != old) {
        MoveInfo *mi = gobj->info;
        zero = D_8010D4BC;
        mi->offset = zero;
        mi->offset2 = zero;
    }
    EGSFrameUpdateNode(frame);
    EGSFrameUpdateNode(parentFrame);
    EGSFrameAddNode(frame, parentFrame);
}
