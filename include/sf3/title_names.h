#ifndef SF3_TITLE_NAMES_H
#define SF3_TITLE_NAMES_H

/* TITLE map counterparts. Keep these relocation names local to this bank. */
#ifdef SF_PS1_MATCHING
#define AnimateTitleMode                         TitleFunction_00944
#define iVerifyFileBuffers                       iCardDoRetry
#define iLoadFailed                              iTitleOpenWindowA
#define iSaveFailed                              iTitleOpenWindowB
#define iLoadGameComplete                        iTitleLoadComplete
#define iExecuteTitle                            iTitleExecuteSaveMenu
#define iExecuteSave                             TitleFunction_03A30
#define iExecuteIntro                            TitleFunction_03BBC
#define iFinallyPushNamer                        iTitleSetModeIfTrue
#define iExecuteChooser                          TitleFunction_03D30
#define iExecuteVideo                            TitlePopModeWrapper_3EA0
#define iChangeQuery                             iTitleHighlightItem
#define iChangeNewGame                           iTitleSelectItem
#define iInitializeNamer                         iTitleSetupNameLetters
#define iInitializeCheckCD                       iTitleCreateWindow
#define iUpdateCheckCD                           iTitleFinishSave
#define iUpdateSaveSettings                      TitleFunction_05598
#define iAddEntriesToWindow                      TitleFunction_056AC
#define iDrawMenu                                TitleFunction_059D8
#define TitleExecute                             TitleFunction_061D4
#define iDrawInstructions                        TitleFunction_00D10
#define iCardToSjis                              TitleFunction_026E4
#define iCardCreateFile                          TitleFunction_02954
#define iCardDo                                  TitleFunction_02D98
#define iCardProcess                             TitleFunction_0316C
#endif

#endif
