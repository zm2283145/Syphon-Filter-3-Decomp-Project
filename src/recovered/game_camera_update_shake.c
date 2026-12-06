/* SF3 MAIN 0x8003570C. Own SF3 C reconstruction (main-a draft, 5 words off; closed by passing the position through a
 * pointer local, which gives the retail argument order and register choice).
 * iGameCameraUpdateShake: name from the SF2 prototype SYPHON.MAP (0x800347F8, 200 B, shape ratio 1.000). Offsets the camera frame position by the current
 * shake displacement (camera +5336..+5344; frame y axis flipped) - written straight into a root frame (+32 == NULL),
 * else through EGSFrameSetPosition. Field names are guesses. */
#include <stdint.h>

typedef struct { int32_t vx, vy, vz, pad; } SfVector;
extern void EGSFrameSetPosition(uint8_t *frame, int32_t flags, SfVector *pos);

void iGameCameraUpdateShake(uint8_t *camera)
{
    SfVector pos;
    uint8_t *frame = **(uint8_t ***)camera;
    SfVector *pp = &pos;

    pos.vx = *(int32_t *)(frame + 20);
    pos.vy = *(int32_t *)(frame + 24);
    pos.vz = *(int32_t *)(frame + 28);
    pos.vy = -pos.vy;
    pos.vx += *(int32_t *)(camera + 5336);
    pos.vy += *(int32_t *)(camera + 5340);
    pos.vz += *(int32_t *)(camera + 5344);
    {
        uint8_t *f = **(uint8_t ***)camera;
        if (*(int32_t *)(f + 32) == 0) {
            *(int32_t *)(f + 20) = pos.vx;
            *(int32_t *)(f + 24) = -pos.vy;
            *(int32_t *)(f + 28) = pos.vz;
        } else {
            EGSFrameSetPosition(f, 0, pp);
        }
    }
}