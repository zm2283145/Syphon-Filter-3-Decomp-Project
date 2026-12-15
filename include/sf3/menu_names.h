#ifndef SF3_MENU_NAMES_H
#define SF3_MENU_NAMES_H

/* MENU map counterparts. Keep these relocation names local to this bank. */
#ifdef SF_PS1_MATCHING
#define iTokyoMapPosition                        MenuWorldToMap_054C
#define iTokyoWhichMap                           MenuMapSection_05B0
#define iAfrica2WhichMap                         MenuMapSection_0754
#define iAfghan2WhichMap                         MenuMapSectionY_0824
#define iLondon1MapPosition                      MenuWorldToMap_087C
#define iLondon1WhichMap                         MenuMapSection_08E0
#define iAfghan3MapPosition                      MenuWorldToMap_0A74
#define iTriage1MapPosition                      MenuWorldToMap_0AD4
#define iTriage2MapPosition                      MenuWorldToMap_0B38
#define iTriage2WhichMap                         MenuMapSectionZ_0BEC
#define iRidgeWhichMap                           MenuMapSection_0D08
#define iSenateMapPosition                       MenuWorldToMap_0D74
#define iSenateWhichMap                          MenuMapSection_0E38
#define iMenuAbortGame                           MenuSetPaused_1674
#define iMenuBuildSlider                         MenuFunction_019EC
#define iExecuteCheat                            MenuFunction_01E90
#define iSelectWeapon                            MenuApplySelection_21C8
#define iExecuteWeapon                           MenuOpenSlots_22A8
#define iLeaveSwap                               MenuFunction_03834
#define iWhichCheat                              MenuOptionFromIndex_3858
#define iMenuSetCheat                            MenuFunction_038D4
#define iMenuCheatRight                          MenuActivateCurrent_39B8
#define iMenuCheatLeft                           MenuDeactivateCurrent_3A50
#define iMenuVolumeXA                            MenuPauseAudio_3E1C
#define iSetupBriefing                           MenuFunction_063C0
#define iSetupMapStandin                         MenuPickLevelString_6618
#define iInitializeCheat                         MenuFunction_066AC
#define iCheckForSwappedCD                       MenuFunction_06DA0
#define iMenuRestart                             MenuFunction_01494
#endif

#endif
