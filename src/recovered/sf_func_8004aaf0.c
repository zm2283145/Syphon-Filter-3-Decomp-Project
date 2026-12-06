#include "sf3/recovered.h"

/* SF3 MAIN 0x8004AAF0 (408 bytes). sf_func_8004AAF0: no attested name (static helper; the SF2 project calls its twin
 * iSniperGetLOSPoint_800497A8, an authored name - GUESS iSniperGetLOSPoint; it sits between SniperCheckHits and
 * SniperCheckLOS in both images). Port of SF2 iSniperGetLOSPoint_800497A8 (zm2283145/Syphon-Filter-2-Decomp-Project
 * branch claude/sf2-match-main fc8ad8e, src/recovered/sf2_claude_main_r11.c, SF2 0x800497A8, 408 bytes, all opcodes
 * equal) unchanged. authored name (static sniper helper between SniperCheckHits and SniperCheckLOS; the prototype
 * SYPHON.MAP lists only globals). When the camera's two zoom parameters (+1956, +2004 of the mode block, scalar or
 * vector per +1948) are equal, projects the camera frame position onto the plane through the camera target along the
 * frame's view axis (EGSGeometry_PointProjectOnPlane); otherwise falls back to LOSGetGobjLOSTestPoint. The frame Y is
 * negated after the Z read, which keeps retail's two stores of pos.y */
void sf_func_8004AAF0(uint8_t *gobj, uint8_t *camera, int32_t *out)
{
    struct vec4 { int32_t x, y, z, w; };
    struct line { struct vec4 p, d; };
    int32_t zoom[2];
    struct vec4 pos;
    struct vec4 target;
    struct vec4 dir;
    struct line ln;
    uint8_t *mode;
    uint8_t *frame;

    mode = *(uint8_t **)(camera + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom[0] = *(int32_t *)(mode + 1956);
    else
        *(struct vec4 *)&zoom[0] = *(struct vec4 *)(mode + 1956);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom[1] = *(int32_t *)(mode + 2004);
    else
        *(struct vec4 *)&zoom[1] = *(struct vec4 *)(mode + 2004);
    if (zoom[0] == zoom[1]) {
        frame = **(uint8_t ***)camera;
        pos.x = *(int32_t *)(frame + 20);
        pos.y = *(int32_t *)(frame + 24);
        pos.z = *(int32_t *)(frame + 28);
        pos.y = -pos.y;
        GameCameraGetTargetPosition(camera, &target);
        frame = **(uint8_t ***)camera;
        dir.x = *(int16_t *)(frame + 4);
        dir.y = *(int16_t *)(frame + 10);
        dir.z = *(int16_t *)(frame + 16);
        dir.y = -dir.y;
        ln.p = target;
        ln.d = dir;
        EGSGeometry_PointProjectOnPlane(&pos, &ln, out);
    } else {
        LOSGetGobjLOSTestPoint(gobj, out);
    }
}
