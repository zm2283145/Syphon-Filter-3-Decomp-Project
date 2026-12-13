/* US display defaults. The flash setter writes element zero and the save
 * routines pack one ambient intensity into the three color channels.
 * The two following runtime words are not part of these initializers. */
int gFlashIntensity[1] = {110};
int gAmbientLight = 15 | (15 << 8) | (15 << 16);
