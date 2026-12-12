/* TITLE.OVL +0x538. TitleFunction_056AC loads nine branch destinations
 * at 0x80150E88. The format string ends at +0x532 and code starts at
 * +0x560. Neither alignment gap belongs to this table. */
extern char title_05778[];
extern char title_05790[];
extern char title_057D0[];
extern char title_05820[];
extern char title_05838[];
extern char title_05844[];
extern char title_0586C[];
extern char title_05880[];

const unsigned int titleModeTargets[9] = {
    (unsigned int)title_05778, (unsigned int)title_05790, (unsigned int)title_057D0,
    (unsigned int)title_05844, (unsigned int)title_05880, (unsigned int)title_05838, (unsigned int)title_0586C,
    (unsigned int)title_05778, (unsigned int)title_05820
};
