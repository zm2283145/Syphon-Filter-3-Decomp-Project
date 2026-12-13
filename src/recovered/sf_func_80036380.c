/* sf_func_80036380 (address name; SF2-side guess: the 228-B helper SF2 retail 0x80035860, which SF2 claude-main calls
 * CameraAdjustMultiplayerCollision - a descriptive name, not a SYPHON.MAP name; the SF2 body is multiplayer collision code,
 * so the SF3 body does not correspond and the name is not claimed). Formerly credited as iGameCameraUpdateTargetCollisionOffset
 * by position; that name belongs to the 1,660-B routine at 0x80036390 (orchestrator ruling 2026-12-13).
 * SF3 retail keeps only an empty body with its 48-byte local frame. */
void sf_func_80036380(void)
{
    int unused[12]; /* FORCED: unused local that only pads the frame to retail's 48 bytes (publisher flag, r8) */
}

