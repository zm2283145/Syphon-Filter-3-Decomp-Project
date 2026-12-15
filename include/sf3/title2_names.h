#ifndef SF3_TITLE2_NAMES_H
#define SF3_TITLE2_NAMES_H

/* TITLE2 map counterparts. Keep these relocation names local to this bank. */
#ifdef SF_PS1_MATCHING
#define AnimateMiniScreen                        Title2Function_009B8
#define AnimateTwoPlayerScreen                   Title2Function_00C9C
#define AnimateTallyScreen                       Title2Function_01064
#define iAnimateLevel                            AnimateLevel
#define iAnimateMemCardScreen                    Title2Function_0160C
#define AnimateTitleMode2                        Title2Function_017F4
#define iRunSelection                            Title2Function_0195C
#define iTitleStop                               Title2Shutdown_2760
#define iVerifyFileBuffers                       Title2CardCheck_2C08
#define iLoadFailed                              Title2ShowQuery_2CD4
#define iSaveFailed                              Title2ShowQuery_2D04
#define iSaveComplete                            Title2PushModeQuery_2D34
#define iLoadSettingsComplete                    Title2LoadSettingsComplete
#define iLoadSettings                            Title2StartCardOperation_3088
#define iLoadGameComplete                        Title2ContinueSave_3518
#define iLoadGame                                Title2StartCardLoad_35C4
#define iExecuteSave                             Title2Function_04730
#define iFinallyPushNamer                        Title2PushModeIfSet_4930
#define iExecuteChooser                          Title2Function_04954
#define iExecuteVideo                            Title2PopModeWrapper_4AC4
#define iExecuteNewGame                          Title2ExecuteGameType_4C4C
#define iExecuteTally                            Title2PopModeWrapper_4D10
#define iChangeNewGame                           Title2SelectItem_52EC
#define iSetupMp                                 Title2Function_056D0
#define iSelectMini                              Title2SelectWindow_5980
#define iValidateDifficulty                      Title2Function_059F4
#define iReplaceMini                             Title2Function_05A98
#define iInitializeTitle                         Title2ResetCursors_74CC
#define iInitializeNamer                         Title2RefreshName_772C
#define iInitializeCheckCD                       Title2CreateWindow_77F0
#define iUpdateCheckCD                           Title2EnterMode17_7860
#define iRunMpSpriteBlock                        Title2Function_07894
#define iUpdateMp                                Title2Function_07A18
#define iUpdateMini                              Title2Function_07BFC
#define iUpdateSaveSettings                      Title2PopWhenCountReached_7D5C
#define iAddEntriesToWindow                      Title2Function_08104
#define iDrawMenu                                Title2Function_0849C
#define iExecuteMpMain                           Title2ConfirmPlayer_A320
#define iInitializeMpMain                        Title2InitializeMpMain_B144
#define iDrawInstructions                        Title2Function_01C0C
#define iCardToSjis                              Title2Function_036B8
#define iCardCreateFile                          Title2Function_03928
#define iCardDo                                  Title2Function_03D3C
#define iCardProcess                             Title2Function_04124
#endif

#endif
