/* The two overlays bind these functions and tables at different addresses.
 * Keep the original object labels even where iMenuDoController names them. */
#ifdef SF_PS1_MATCHING
#define iGetControllerConfig MenuFunction_03FB0
#define iControllerChanged MenuFunction_04014
#define menuPresetMaps menuCandidates
#define menuEditedButtons menuReference
#define menuPendingButtons menuByteTable_4014
#define menuActiveButtons mainWordTable_4014
#endif

enum { MENU_BUTTON_COUNT = 9, MENU_PRESET_COUNT = 2 };

extern int32_t iGetControllerConfig(void);
extern int32_t iControllerChanged(void);
