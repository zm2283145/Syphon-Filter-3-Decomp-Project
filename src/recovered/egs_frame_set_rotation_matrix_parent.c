#include <stdint.h>
/* Frame parent wrappers: names from the SF2 prototype SYPHON.MAP; same shape as SF1 egs_frame_b.c.
 * frame +32 = frame node, node +32 = parent frame (layout guess). */
extern int32_t EGSFrameSetRotationYXZ(void *frame, void *parent, void *value);
extern int32_t EGSFrameSetRotationMatrix(void *frame, void *parent, void *value);
extern int32_t EGSFrameSetPosition(void *frame, void *parent, void *value);

#define FRAME_NODE(f) (*(uint8_t **)((uint8_t *)(f) + 32))
#define NODE_PARENT(n) (*(void **)((n) + 32))

int32_t EGSFrameSetRotationMatrixParent(void *frame, void *value)
{
    if (FRAME_NODE(frame) != 0)
        return EGSFrameSetRotationMatrix(frame, NODE_PARENT(FRAME_NODE(frame)), value);
    else
        return EGSFrameSetRotationMatrix(frame, 0, value);
}

