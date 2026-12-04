/* SF3 retail BIN/TITLE2.OVL +0xB144..0xB654: the multiplayer menu
 * initializers, linked as one 1,296-byte .text. */
#include "sf2/recovered.h"

typedef struct SfTitleMpEntry {
    int32_t value;
    void *text;
    int32_t *rectangles;
} SfTitleMpEntry;

extern SfTitleMpEntry mMpMainEntries[];
extern uint8_t gMpGameInfo[];
extern uint32_t mMpArenasUnlocked;
extern char **mMpArenaNames;
extern char *mMpLockedString;
extern char *mMpOffString;
extern char *mStrings[];
extern char mMpScoreString[32];
extern char mMpTimeString[32];
extern int32_t TextReplaceString(int32_t string, char *text);

void Title2InitializeMpMain_B144(void)
{
    uint8_t *info = &gMpGameInfo[136];
    SfTitleMpEntry *entries = mMpMainEntries;
    int32_t arena = info[0];
    SfAddress bits = (SfAddress)(uintptr_t)&mMpArenasUnlocked;
    int32_t bit = arena;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    char *name;
    int32_t *text;
    char buffer[32];

    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    word = ((const uint32_t *)(uintptr_t)bits)[word_index];
    if (word & mask) {
        name = mMpArenaNames[arena];
    } else {
        name = mMpLockedString;
    }
    text = entries[0].rectangles;
    *text = TextReplaceString(*text, name);
    if (info[1] != 0) {
        sprintf(buffer, mStrings[45], info[1]);
        sprintf(mMpScoreString, mStrings[41], buffer);
    } else {
        sprintf(mMpScoreString, mStrings[41], mMpOffString);
    }
    text = entries[1].rectangles;
    *text = TextReplaceString(*text, mMpScoreString);
    if (info[2] != 0) {
        sprintf(buffer, mStrings[46], info[2]);
        sprintf(mMpTimeString, mStrings[42], buffer);
    } else {
        sprintf(mMpTimeString, mStrings[42], mMpOffString);
    }
}

void iInitializeMpOptions(void)
{
    typedef struct { int32_t value; SfAddress *setting; int32_t *label; } SfTitleMpOptionEntry;
    extern SfTitleMpOptionEntry mMpOptionsEntries[7];
    extern uint8_t gSplitVertical;
    extern uint8_t mMpSfxString[], mMpMusicString[], mMpVoiceString[];
    extern void iModifyMpBool(int32_t *entries, int32_t enabled);
    extern int32_t SysSoundGetStereoFlag(void);
    int32_t *label;

    sprintf((char *)mMpSfxString, mStrings[54], gMpGameInfo[141]);
    label = mMpOptionsEntries[2].label;
    *label = TextReplaceString(*label, (char *)mMpSfxString);
    sprintf((char *)mMpMusicString, mStrings[55], gMpGameInfo[142]);
    label = mMpOptionsEntries[3].label;
    *label = TextReplaceString(*label, (char *)mMpMusicString);
    sprintf((char *)mMpVoiceString, mStrings[56], gMpGameInfo[143]);
    label = mMpOptionsEntries[4].label;
    *label = TextReplaceString(*label, (char *)mMpVoiceString);
    iModifyMpBool(mMpOptionsEntries[0].label + 1, gMpGameInfo[140] & 1);
    iModifyMpBool(mMpOptionsEntries[1].label, gSplitVertical);
    iModifyMpBool(mMpOptionsEntries[5].label, (uint8_t)SysSoundGetStereoFlag());
}

void iInitializeMpPlayer(int32_t player)
{
    typedef struct { int32_t count; SfTitleMpEntry *entries; uint8_t unknown[24]; } SfTitleMpMode;
    typedef struct { uint8_t unknown_00[8]; uint32_t flags; uint8_t unknown_0c[56]; } SfMpGameInfo68;
    extern int32_t mTitleMpMode[7];
    extern SfTitleMpMode mMpModes[6];
    extern char **mMpModelNames;
    extern char mMpPlayerHandicapString[][50];
    extern void iModifyMpBool(int32_t *entries, int32_t enabled);
    SfTitleMpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    SfMpGameInfo68 *info = &((SfMpGameInfo68 *)gMpGameInfo)[player];
    int32_t *text;

    text = entries[0].rectangles;
    *text = TextReplaceString(*text, mMpModelNames[((uint8_t *)info)[8]]);
    sprintf(mMpPlayerHandicapString[player], mStrings[61], ((uint8_t *)info)[10]);
    text = entries[1].rectangles;
    *text = TextReplaceString(*text, mMpPlayerHandicapString[player]);
    iModifyMpBool(entries[2].rectangles + 1, (info->flags >> 9) & 1);
    iModifyMpBool(entries[3].rectangles + 1, (info->flags >> 10) & 1);
}

void iInitializeMpControl(int32_t player)
{
    typedef struct { int32_t count; SfTitleMpEntry *entries; uint8_t unknown[24]; } SfTitleMpMode;
    extern int32_t mTitleMpMode[7];
    extern SfTitleMpMode mMpModes[6];
    extern uint8_t controllerAssignments[2][8];
    extern int32_t gJoyMap[][9];
    extern char *gButtonStrings[];
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    SfTitleMpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    int32_t i;
    int32_t string;

    for (i = 0; i < 8; i++) {
        controllerAssignments[player][i] = gJoyMap[player][i];
    }
    for (i = 0; i < 8; i++) {
        int32_t index = controllerAssignments[player][i];
        if (index >= 0) {
            string = TextReplaceString(entries[index].rectangles[1], gButtonStrings[i]);
            TextSetStringJustification(string, 0);
            entries[index].rectangles[1] = string;
        }
    }
}
