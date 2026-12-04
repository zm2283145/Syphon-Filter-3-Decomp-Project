/* LevelCheckpointMsg: name from SF3 linker symbols (engine naming); the message global name is a GUESS. */
extern char *gLevelCheckpointText[];
extern int strlen(const char *);
extern void LevelMissionCenterMsg(char *text, int width, int flag);

void LevelCheckpointMsg(void)
{
    char **text = gLevelCheckpointText;
    LevelMissionCenterMsg(*text, strlen(*text) * 2 + 24, 1);
}

