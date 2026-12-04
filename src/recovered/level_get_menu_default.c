/* LevelGetMenuDefault (name is a GUESS; SF3-only routine): returns the constant 704. It sits between
 * LevelGetMenuHogHeader and CameraActivate; earlier rounds gave it the LevelGetMenuHogHeader name by position, but the SF2
 * LevelGetMenuHogHeader (lw v0,gp; jr ra) is byte-identical to the SF3 routine just before it (0x8002F2EC). */
int LevelGetMenuDefault(void)
{
    return 704;
}
