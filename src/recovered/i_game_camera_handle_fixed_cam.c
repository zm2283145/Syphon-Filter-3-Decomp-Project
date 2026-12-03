#include "sf3/recovered.h"

/* iGameCameraHandleFixedCam: name from the SF2 prototype SYPHON.MAP (positional, SF2 size 264 =
 * SF3 size). Parameter names are guesses. */
typedef struct FixedCamNode {
    int32_t *data;
    int32_t pad;
    struct FixedCamNode *next;
} FixedCamNode;

extern uint8_t iGameCameraAddFixedCam(uint8_t *cam, int id, int arg, int32_t *entry);
extern uint8_t iGameCameraRemoveFixedCam(uint8_t *cam, int id, int arg, int32_t *entry);

uint8_t iGameCameraHandleFixedCam(uint8_t *cam, uint8_t *active, int id, int arg, int32_t **entry)
{
    FixedCamNode *n;
    int32_t *data;

    if (*active && iGameCameraAddFixedCam(cam, id, arg, *entry))
        goto found;
    if (*active)
        return 0;
    if (!iGameCameraRemoveFixedCam(cam, id, arg, *entry))
        return 0;
found:
    if (!*active) {
        for (n = *(FixedCamNode **)(cam + 5356); n != NULL; n = n->next) {
            data = n->data;
            if (*data == id)
                goto matched;
        }
    }
done:
    return 1;
matched:
    *active = 1;
    *entry = data;
    goto done;
}