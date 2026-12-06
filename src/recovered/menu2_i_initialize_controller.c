/* SF3 retail BIN/MENU2.OVL +0x649C: iInitializeController. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iInitializeController, SF2 637040a). SF3 reads the gobj joystick field at +0xF4 (SF2 +0xDC). Renamed SF2-address labels: D_8012A90D->D_8012DB4D, D_8014AE0C->D_8014F390, D_8014B0E0->D_8014F65C, D_8014B638->D_8014FBB8. */
/* iInitializeController: Initializes the controller options page: copies the nine gJoyMap entries into the menu's button map, refreshes the configuration-name string, sets the vibration, player-flag and D_8012DB4D on/off items, and replaces the text for each mapped button item with its gButtonStrings label. One local register-variable hint (documented in source, no instructions emitted) reproduces retail's s0/s1 assignment in the second loop. */
void iInitializeController(void)
{
    struct MenuText { int32_t unk0; int32_t string; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t gJoyMap[];
    extern uint8_t D_8014F65C[];
    extern struct MenuItem D_8014F390[];
    extern char *D_8014FBB8[];
    extern char *gButtonStrings[];
    extern uint8_t D_8012DB4D;
    extern uint8_t **gPlayerInfo;
    extern int32_t MenuFunction_03FB0(void);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    int32_t i;
    int32_t string;
    char **buttons;
    struct MenuItem *item;

    for (i = 0; i < 9; i++)
        D_8014F65C[i] = gJoyMap[i];
    string = MenuFunction_03FB0();
    item = D_8014F390;
    D_8014F390[3].text->string = TextReplaceString(D_8014F390[3].text->string, D_8014FBB8[string]);
    iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 0);
    item++;
    iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xf4) + 0x18) & 1, 0);
    iMenuSetOnOffItem(item + 1, D_8012DB4D, 0);
    for (i = 0, buttons = gButtonStrings; i < 9; i++) {
        int32_t map = D_8014F65C[i];
        /* Register hint: retail keeps the replaced string handle in s0 and the item offset in s1. */
        register int32_t handle __asm__("$16");
        if (map >= 0) {
            handle = TextReplaceString(D_8014F390[map + 5].text->string, *buttons);
            TextSetStringJustification(handle, 0);
            D_8014F390[map + 5].text->string = handle;
        }
        buttons++;
    }
}
