/* SF3 retail BIN/MENU2.OVL +0x3F90: iMenuSetController. Exact at its own bytes; the standalone .text adds 12 alignment zero bytes past the retail lease (padded row, flagged unowned_alignment_pad). */
#include "sf2/recovered.h"

/* SF3 port of SF2 src/recovered/overlay_sweep_round14.c (iMenuSetController, SF2 637040a). SF3 reads the gobj joystick field at +0xF4 (SF2 +0xDC); its 15-entry jump table is checked at 0x80146C40. Renamed SF2-address labels: D_8012A90D->D_8012DB4D, D_8014AE0C->D_8014F390. */
/* iMenuSetController: Controller options page handler: dims the previously selected item (on/off items for vibration, the player's stick setting and D_8012DB4D, intensity changes for the button rows), remaps the incoming selection (13 wraps back to 26-current, page wrap between items 5 and 14 when MenuFunction_04014 reports the long list, 4 maps to 8-current), selects it with iChangeGeneric, draws the matching instructions, then highlights the new item. */
void iMenuSetController(int32_t button)
{
    struct MenuText { int32_t string0; int32_t string1; int32_t string2; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t mCurItem;
    extern struct MenuItem D_8014F390[];
    extern uint8_t D_8012DB4D;
    extern uint8_t **gPlayerInfo;
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int32_t MenuFunction_04014(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    struct MenuItem *item = &D_8014F390[mCurItem];
    int32_t which;

    switch (mCurItem) {
    case 0:
        iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 0);
        break;
    case 1:
        iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xf4) + 0x18) & 1, 0);
        break;
    case 2:
        iMenuSetOnOffItem(item, D_8012DB4D, 0);
        break;
    case 14:
        TextSetStringIntensity(item->text->string2, 0x6e, 0x82, 0xc8);
    default:
        TextSetStringIntensity(item->text->string1, 0x6e, 0x82, 0xc8);
        break;
    }
    if (button == 13)
        button = 26 - mCurItem;
    else if (MenuFunction_04014()) {
        if (button < 5)
            button = 14;
        else if (button >= 15)
            button = 5;
    } else if (button == 4)
        button = 8 - mCurItem;
    iChangeGeneric(button);
    if (mCurItem == 14)
        which = 0;
    else if (mCurItem >= 5)
        which = 7;
    else
        which = 4;
    iDrawInstructions(which, 10);
    item = &D_8014F390[mCurItem];
    switch (mCurItem) {
    case 0:
        iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 1);
        break;
    case 1:
        iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xf4) + 0x18) & 1, 1);
        break;
    case 2:
        iMenuSetOnOffItem(item, D_8012DB4D, 1);
        break;
    case 4:
        break;
    case 14:
        TextSetStringIntensity(item->text->string0, 0xf0, 0x8c, 0x8c);
        break;
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        TextSetStringIntensity(item->text->string1, 0xb4, 0xb4, 0xf0);
        break;
    }
}
