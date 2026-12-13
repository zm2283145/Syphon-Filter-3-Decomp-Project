/* iGameCameraKeepTargetInView (SF3 US 0x80033F30, 1800 bytes).
 * Smooths the camera base angles toward the settings start angles, then clamps the requested rotation's pitch (y)
 * and yaw (x) deltas to the per-mode limits (multiplayer split-screen shifts, scope/target-lock cases).
 * Name: SF2 iGameCameraKeepTargetInView (SF2 retail 0x80033410, also 1800 bytes; SF2 prototype MAP name); the SF2
 * source is heavily forced (register hints/asm) and was used for the logic only.
 * Fresh SF3 C (claude match-main round 19). FORCED MATCH (1 construct, marked FORCED below and listed in the manifest
 * row's forced_match): the 16-byte tagged-vector copy into the two-word limits array. No register hints, asm
 * statements, volatile or extra flags.
 * Notes: KtTargetLocked returns uint8_t (the result copy survives as retail's 'move v0,a2'); one variable 'range'
 * holds the pitch limit and then the yaw maximum.
 */#include <stdint.h>

typedef struct SfKtVec { int32_t x, y, z, pad; } SfKtVec;

extern uint8_t gMultiPlayerFlag;

#define PTR(p, n) (*(uint8_t **)((p) + (n)))
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define HALF(p, n) (*(int16_t *)((p) + (n)))
#define VEC(p, n) (*(SfKtVec *)((p) + (n)))

static inline int32_t KtBit(uint32_t *bits, int32_t idx)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        idx += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = idx >> 5;
    mask = 1u << (idx & 0x1f);
    return (bits[word] & mask) != 0;
}

static inline uint8_t KtTargetLocked(uint8_t *camera)
{
    uint8_t *actor = PTR(camera, 220);
    uint8_t *status, *other;
    int32_t locked = 0;

    if (actor) {
        status = PTR(actor, 20);
        if (status && HALF(status, 0) >= 0 && (WORD(status, 0) & 0x20000)) {
            if (PTR(actor, 16) && KtBit((uint32_t *)PTR(actor, 16), 1)) {
                other = PTR(camera, 224);
                if (other && (other[38] == 2 || gMultiPlayerFlag) && !(WORD(PTR(other, 20), 0) & 0x400000))
                    locked = 1;
            }
        }
    }
    return locked;
}

void iGameCameraKeepTargetInView(uint8_t *camera, SfKtVec *rotation)
{
    SfKtVec base, delta, result, start, smooth;
    int32_t limits[2];
    uint8_t *settings;
    int32_t mode, range, minimum;
    int32_t upperShift, lowerShift, verticalShift;

    result = *rotation;
    upperShift = 0;
    lowerShift = 0;
    verticalShift = 0;
    if (gMultiPlayerFlag) {
        uint8_t *layout = PTR(PTR(camera, 0), 12);

        if (HALF(layout, 4) > HALF(layout, 6)) {
            upperShift = 5;
            lowerShift = 1;
        } else {
            verticalShift = 1;
        }
    }
    settings = PTR(camera, 164);
    if (WORD(settings, 2272) == 0)
        base.x = WORD(settings, 2328);
    else
        base = VEC(settings, 2328);
    settings = PTR(camera, 164);
    if (WORD(settings, 2272) == 0)
        start.x = WORD(settings, 2280);
    else
        start = VEC(settings, 2280);
    smooth.x = base.x - start.x;
    smooth.y = base.y - start.y;
    smooth.z = base.z - start.z;
    smooth.x /= 256;
    smooth.y /= 256;
    smooth.z /= 256;
    base.x = start.x + smooth.x;
    base.y = start.y + smooth.y;
    base.z = start.z + smooth.z;
    delta.x = (result.x - base.x) & 0xfff;
    if (delta.x > 2048)
        delta.x -= 4096;
    delta.y = (result.y - base.y) & 0xfff;
    if (delta.y > 2048)
        delta.y -= 4096;
    delta.z = (result.z - base.z) & 0xfff;
    if (delta.z > 2048)
        delta.z -= 4096;
    settings = PTR(camera, 164);
    if (WORD(settings, 4) == 0)
        limits[0] = WORD(settings, 60);
    else
        /* FORCED: write through a mismatched type - retail copies the whole 16-byte tagged vector into the 8-byte
         * limits array at sp+80, overrunning past the 88-byte frame into the caller's argument area (sp+88..95);
         * a real 16-byte local changes the frame. */
        *(SfKtVec *)limits = VEC(settings, 60);

    mode = WORD(camera, 308);
    if (mode == 17)
        range = 0;
    else if (mode == 15)
        range = limits[0] * 7 / 50;
    else if (mode == 3 || mode == 7) {
        if (KtTargetLocked(camera))
            range = 0;
        else
            range = limits[0] * 3 / 8;
    } else if (mode == 6 && !camera[4762] && !camera[312])
        range = limits[0] / 4;
    else
        range = 0;
    range >>= verticalShift;
    if (delta.y >= range)
        result.y = base.y + (delta.y - range);
    else if (delta.y <= -range)
        result.y = base.y + (delta.y + range);
    else
        result.y = base.y;

    mode = WORD(camera, 308);
    if (mode == 17 || mode == 15) {
        range = 0;
        minimum = 0;
    } else if (mode == 7) {
        range = limits[0] / 4;
        minimum = -limits[0] / 4;
    } else if (mode == 6) {
        if (camera[4762] || camera[312]) {
            range = 0;
            minimum = 0;
        } else {
            range = limits[0] / 8;
            minimum = -limits[0] / 8;
        }
    } else if (mode == 3) {
        int32_t locked = KtTargetLocked(camera);

        if (locked) {
            range = 0;
            minimum = 0;
        } else {
            settings = PTR(camera, 164);
            if (WORD(settings, 2596) == 0)
                smooth.x = WORD(settings, 2652);
            else
                smooth = VEC(settings, 2652);
            range = limits[0] / 4;
            minimum = -limits[0] / 4;
            if (minimum < delta.x && base.x < smooth.x)
                range = minimum;
        }
    } else if (mode == 13) {
        range = 0;
        minimum = 0;
    } else {
        range = limits[0] / 4;
        minimum = -limits[0] / 4;
    }
    range >>= lowerShift;
    minimum >>= upperShift;
    if (delta.x >= range)
        result.x = base.x + (delta.x - range);
    else if (delta.x <= minimum)
        result.x = base.x + (delta.x - minimum);
    else
        result.x = base.x;
    *rotation = result;
}