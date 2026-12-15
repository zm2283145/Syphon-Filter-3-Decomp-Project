/* SF3 unit: menu_peer_0458 | MenuFunction_00458 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern void MenuCallee_8008FFC4(uint32_t mode);
extern void MenuCallee_8008FCD8(uint32_t mode, uint32_t value);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_800907A4(void);

void iMenuVolumeMusicStop(void)
{
    MenuCallee_8008FFC4(1);
    MenuCallee_8008FCD8(1, 27);
    if (MenuCallee_80090028())
        MenuCallee_800907A4();
}

/* SF3 unit: menu_peer_0b80 | MenuFunction_00B80 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

#ifdef SF_PS1_MATCHING
#define iCrawlWhichMap MenuFunction_00B80
#define menuPlayerActor menuState_00B80
#endif

typedef struct MenuMapActor {
    uint8_t unknown00[0x10];
    SfAddress flags;
} MenuMapActor;

extern SfAddress menuPlayerActor;

int32_t iCrawlWhichMap(void)
{
    const MenuMapActor *actor = (const MenuMapActor *)(uintptr_t)menuPlayerActor;
    SfAddress bits = actor->flags;
    enum { SECOND_SECTION_BIT = 0x24 };
    int32_t bit = SECOND_SECTION_BIT;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    /* Align the load without losing the flag array's starting byte. */
    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    word = ((const uint32_t *)(uintptr_t)bits)[word_index];
    return (word & mask) ? 2 : 1;
}

/* SF3 unit: menu_transform_0628 | MenuTransform_0628 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iJungleMapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 129 - 27;
    int32_t y = input[2] / -127 - 47;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu_transform_068c | MenuTransform_068C */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iAfrica1MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 186 - 1;
    int32_t y = input[2] / -182 + 12;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu_transform_06f0 | MenuTransform_06F0 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iAfrica2MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 185;
    int32_t y = input[2] / -188 + 11;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu_transform_07c0 | MenuTransform_07C0 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iAfghan2MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 51 - 51;
    int32_t y = input[2] / -52 - 8;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu_transform_0954 | MenuTransform_0954 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iLondon2MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 119 - 33;
    int32_t y = input[2] / -115 + 35;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu_transform_09b4 | MenuTransform_09B4 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iLondon3MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 104 - 199;
    int32_t y = input[2] / -103 + 154;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu_transform_0a14 | MenuTransform_0A14 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iAfghan1MapPosition(const int32_t *input, uint32_t *output)
{
    int32_t low = input[2] / 175 - 13;
    int32_t high = input[0] / 197 - 4;
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}

/* SF3 unit: menu_transform_0c44 | MenuTransform_0C44 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iSnowcampMapPosition(const int32_t *input, uint32_t *output)
{
    int32_t low = input[0] / 155 + 65;
    int32_t high = input[2] / -153 + 53;
    *output = ((uint32_t)low & 0xFFFF) | ((uint32_t)high << 16);
    return 1;
}

/* SF3 unit: menu_peer_0980 | MenuFunction_00980 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

int32_t iRidgeMapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 87 - 18;
    int32_t y = input[2] / -86 - 76;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

/* SF3 unit: menu_peer_0eec | MenuFunction_00EEC */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern void MenuCallee_801479A8(int32_t left, int32_t top,
                                int32_t right, int32_t bottom);

void iSetStandardTargetRect(const int16_t *rect)
{
    MenuCallee_801479A8(rect[0] - 3, rect[1] - 4,
                        rect[2] + 6, rect[3] + 8);
}

/* SF3 unit: menu_peer_14d4 | MenuFunction_014D4 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern void MenuCallee_14D4_A(void);
extern void MenuCallee_14D4_B(void);
extern void MenuCallee_14D4_C(uint32_t a, uint32_t b);
extern void MenuCallee_14D4_D(void);
extern void MenuCallee_14D4_E(void);
extern void MenuCallee_14D4_F(int32_t id, uint32_t a, uint32_t b);
extern int16_t menuId_14D4;

void iMenuRestartLevel(int32_t enabled)
{
    if (enabled) {
        MenuCallee_14D4_A();
        MenuCallee_14D4_B();
        MenuCallee_14D4_C(0, 0);
        MenuCallee_14D4_D();
        MenuCallee_14D4_E();
        MenuCallee_14D4_F(menuId_14D4, 1, 1);
    }
}

/* SF3 unit: menu_peer_1634 | MenuFunction_01634 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern SfAddress menuPointerTable_8014FF60[];
extern void MenuCallee_801480DC(SfAddress value);

void iMenuQuery(int32_t index)
{
    MenuCallee_801480DC(menuPointerTable_8014FF60[index]);
}

/* SF3 unit: menu_slider_select | iMenuSelectSlider */
#include "sf3/recovered.h"
#include "menu_slider.inc"

void iMenuSelectSlider(uint8_t *widget, int32_t selected)
{
    uint32_t color = MENU_SLIDER_DIM;
    MenuSliderLine *line;
    MenuSlider *slider = (MenuSlider *)widget;
    int32_t dimmed;
    if (selected) {
        color = MENU_SLIDER_BRIGHT;
    }
    line = slider->lines;
    /* Only the first line and last quad become opaque on selection. */
    slider->lines[0].primitive.draw.colorCommand = color | MENU_LINE_COMMAND;
    dimmed = (selected == 0);
    if (dimmed) {
        slider->lines[0].primitive.draw.bytes[3] |= MENU_SEMITRANSPARENT;
    } else {
        slider->lines[0].primitive.draw.bytes[3] &= ~MENU_SEMITRANSPARENT;
    }
    line++;
    line->primitive.draw.colorCommand = color | MENU_LINE_COMMAND;
    line->primitive.draw.bytes[3] |= MENU_SEMITRANSPARENT;
    slider->quads[1].primitive.draw.colorCommand = color | MENU_QUAD_COMMAND;
    slider->quads[0].primitive.draw.bytes[3] |= MENU_SEMITRANSPARENT;
    if (dimmed) {
        slider->quads[1].primitive.draw.bytes[3] |= MENU_SEMITRANSPARENT;
    } else {
        slider->quads[1].primitive.draw.bytes[3] &= ~MENU_SEMITRANSPARENT;
    }
}

/* SF3 unit: menu_change_slider | iMenuChangeSlider */
#include "sf3/recovered.h"
#include "menu_slider.inc"

extern void menuUpdateSliderPrimitive(uint8_t *item, int32_t x, uint32_t value,
                                      int32_t mode, int32_t option);

void iMenuChangeSlider(uint8_t *widget, int32_t volume)
{
    MenuSlider *slider = (MenuSlider *)widget;
    int32_t endX = slider->lines[0].x + volume;
    uint32_t packedXY = (endX & 0xFFFF) | ((uint32_t)slider->lines[0].y << 16);
    slider->lines[0].endX = endX;
    slider->lines[1].endX = endX;
    menuUpdateSliderPrimitive((uint8_t *)&slider->quads[0], 0, packedXY, 3, 1);
    menuUpdateSliderPrimitive((uint8_t *)&slider->quads[1], 0, packedXY, 5, 2);
}

/* SF3 unit: menu_slider_delete | iMenuDeleteSlider */
#include "sf3/recovered.h"
#include "menu_slider.inc"

extern uint32_t menuDisplay;
extern void menuDeletePrimitive(uint32_t display, uint8_t *item);

void iMenuDeleteSlider(uint8_t *widget)
{
    uint32_t display = menuDisplay;
    MenuSlider *slider = (MenuSlider *)widget;
    MenuSliderPrimitive *item;
    if (slider->lines[0].primitive.handle) {
        menuDeletePrimitive(display, widget);
    }
    item = &slider->lines[1].primitive;
    if (item->handle) {
        menuDeletePrimitive(display, (uint8_t *)item);
    }
    item = &slider->quads[0].primitive;
    if (item->handle) {
        menuDeletePrimitive(display, (uint8_t *)item);
    }
    item = &slider->quads[1].primitive;
    if (item->handle) {
        menuDeletePrimitive(display, (uint8_t *)item);
    }
}

/* SF3 unit: menu_peer_1bcc | MenuFunction_01BCC */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern uint32_t menuWord_8014F6C0;
extern void MenuCallee_801492B4(uint32_t value);

void iExecuteBriefing(void)
{
    MenuCallee_801492B4(menuWord_8014F6C0 + 1);
}

/* SF3 unit: menu_peer_1bf4 | MenuFunction_01BF4 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern uint32_t menuWord_8012238C;
extern void MenuCallee_8014EBEC(void);
extern void MenuCallee_800137C8(void *callback, uint32_t a, uint32_t b);
extern void MenuCallback_8002E24C(void);

void iDoEndLevelCheat(void)
{
    menuWord_8012238C = 1;
    MenuCallee_8014EBEC();
    MenuCallee_800137C8((void *)MenuCallback_8002E24C, 1, 1);
}

/* SF3 unit: menu_peer_1d20 | MenuFunction_01D20 */
#include "sf3/recovered.h"
#ifdef SF_PS1_MATCHING
#define iExecuteLevel MenuFunction_01D20
#endif

extern void MenuCallee_80147E20(uint32_t value);
extern void MenuCallee_801479A8(uint32_t a, uint32_t b,
                                uint32_t c, uint32_t d);

void iExecuteLevel(void)
{
    MenuCallee_80147E20(13);
    MenuCallee_801479A8(0, 0, 0, 0);
}

/* SF3 unit: menu_peer_1f44 | MenuFunction_01F44 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern SfAddress menuState_1F44;
extern int32_t MenuCallee_1F44(SfAddress state, int32_t previous);

int32_t iGetWeaponID(int32_t count)
{
    int32_t previous = 0;
    SfAddress state = menuState_1F44;
    while (count-- >= 0)
        previous = MenuCallee_1F44(state, previous);
    return previous;
}

/* SF3 unit: menu_execute_query | Menu_iExecuteQuery */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern int32_t menuQuerySaved;
extern uint32_t menuQueryMode;
extern SfAddress menuQueryCallback;
extern void menuQueryPrepare(void);

void iExecuteQuery(void)
{
    int32_t saved;
    uint32_t mode;
    saved = menuQuerySaved;
    menuQueryPrepare();
    mode = menuQueryMode;
    if (mode < 2) {
        goto low_mode;
    }
    if (mode == 2) {
        goto saved_mode;
    }
    return;
low_mode:
    {
        SfAddress callback = menuQueryCallback;
        if (!callback) {
            return;
        }
        ((void (*)(int32_t))(uintptr_t)callback)(1);
        return;
    }
saved_mode:
    ((void (*)(int32_t))(uintptr_t)menuQueryCallback)(saved);
}

/* SF3 unit: menu_peer_21d4 | MenuFunction_021D4 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern uint16_t menuSourcePair_80121ACC[2];
extern uint16_t menuDestinationPair_8014F6C0[2];
extern void MenuCallee_80147F24(void);

void iExecuteCentering(void)
{
    menuDestinationPair_8014F6C0[0] = menuSourcePair_80121ACC[0];
    menuDestinationPair_8014F6C0[1] = menuSourcePair_80121ACC[1];
    MenuCallee_80147F24();
}

/* SF3 unit: menu_empty_mode_callback | MenuFunction_0329C */
#include "sf3/menu_peer_names.h"
/* MENU +0x329C and MENU2 +0x3204: independent empty enter callbacks
 * selected through the mode tables at +0x91AC/+0x8CA8. iMenuSetMenu
 * passes a mode argument and ignores returns. The neutral offset name
 * is retained because no original SF3 symbol name is attested.
 * The same return bytes elsewhere do not establish these identities;
 * table entries and complete preceding native boundaries do. */
#include <stdint.h>

void iChangeVertCentering(int32_t mode)
{
}

/* SF3 unit: menu_peer_30c8 | MenuFunction_030C8 */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern SfAddress menuHeap_30C8;
extern void MenuCallee_30C8(void *slot);

void iLeaveOptions(void)
{
    uint8_t *slot = (uint8_t *)(uintptr_t)(menuHeap_30C8 + 0x6C74);
    int32_t index;
    for (index = 0; index < 3; ++index, slot += 0x70)
        MenuCallee_30C8(slot);
}

/* SF3 unit: menu_peer_3a6c | MenuFunction_03A6C */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern void MenuCallee_8008FFC4(uint32_t mode);
extern void MenuCallee_8008FCD8(uint32_t mode, uint32_t value);
extern uint8_t MenuCallee_80090028(void);
extern void MenuCallee_800907A4(void);

void iMenuVolumeMusic(void)
{
    MenuCallee_8008FFC4(0);
    MenuCallee_8008FCD8(1, 27);
    if (MenuCallee_80090028())
        MenuCallee_800907A4();
}

/* SF3 unit: menu_compare_candidates | MenuFunction_03FB0 */
#include "sf3/recovered.h"
#include "menu_controls.inc"

extern uint8_t menuEditedButtons[];
extern uint8_t menuPresetMaps[];

/* Index 2 selects the custom label when neither preset matches. */
int32_t iGetControllerConfig(void)
{
    uint32_t preset = 0;
    int32_t width = MENU_BUTTON_COUNT;
    uint8_t *candidate = menuPresetMaps;
    uint8_t *binding;
    int32_t button;
    while (preset < MENU_PRESET_COUNT) {
        button = 0;
        binding = candidate;
        while (button < MENU_BUTTON_COUNT) {
            if (menuEditedButtons[button] != *binding) {
                break;
            }
            button++;
            binding++;
        }
        if (button == width) {
            return preset;
        }
        preset++;
        candidate += MENU_BUTTON_COUNT;
    }
    return preset;
}

/* SF3 unit: menu_peer_4014 | MenuFunction_04014 */
#include "sf3/recovered.h"
#include "menu_controls.inc"

extern uint8_t menuPendingButtons[];
extern uint32_t menuActiveButtons[];

/* The menu edits bytes; the active joystick map stores one word per button. */
int32_t iControllerChanged(void)
{
    int32_t button;
    for (button = 0; button < MENU_BUTTON_COUNT; ++button) {
        if (menuPendingButtons[button] != menuActiveButtons[button])
            return 1;
    }
    return 0;
}

/* SF3 unit: menu_i_menu_do_controller | iMenuDoController */
#include <stdint.h>

/* Retail MENU2 +0x42EC and MENU +0x43AC, 2668 bytes each.
 * iMenuDoController is the SF2 prototype MAP name at 0x8014A544, following
 * iMenuSetController, iGetControllerConfig and iControllerChanged.
 * Edits controller options and button mappings, applies a preset, and handles
 * the confirm/cancel/reset selection. Record fields and local names are
 * authored views of the observed offsets. PlayerFlags describes only the
 * first options word. The switch table is verified separately as data. */

typedef struct MenuItem {
    int32_t unused0;
    int32_t unused4;
    int32_t *text;
} MenuItem;
extern int32_t mCurItem;
extern MenuItem mControllerItems[];
extern uint8_t mButtonMap[];
extern uint8_t mDefaultButtonMaps[2][9];
extern int32_t gJoyMap[9];
extern char *mButtonNames[];
extern char *mConfigNames[];
extern char mEmpty[];
extern int32_t mChoice;
typedef struct PlayerFlags {
    uint32_t low : 9;
    uint32_t stick : 1;
    uint32_t vibration : 1;
    uint32_t option : 1;
    uint32_t high : 20;
} PlayerFlags;
extern PlayerFlags gPlayerFlags[];
extern uint8_t *gPlayerInfo;
extern int8_t D_8012DB4D;
extern void iMenuPopMenu(void);
extern void iMenuSetOnOffItem(MenuItem *, int32_t, int32_t);
extern void EGSDeviceControllerVibrate(int32_t, int32_t, int32_t, int32_t);
extern void JoystickSetFlightControls(uint8_t *, int32_t);
extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
extern int32_t TextReplaceString(int32_t, char *);
extern uint32_t iGetControllerConfig(void);
extern void iMenuSetController(int32_t);
extern void iInitializeController(void);
extern void SysJoystickInit(void);
extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
extern uint32_t TextStringRect(uint32_t, void *);
extern void iSetStandardTargetRect(uint32_t);

void iMenuDoController(int16_t buttons)
{
    auto inline uint32_t BitArrayTest(uint32_t *bits, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bits, int32_t index)
    {
        uint32_t tag = (uint32_t)bits & 3;
        int32_t word;
        uint32_t mask;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 31);
        return bits[word] & mask;
    }
    auto inline void BitArraySet(uint32_t *bits, int32_t index);
    inline void BitArraySet(uint32_t *bits, int32_t index)
    {
        uint32_t tag = (uint32_t)bits & 3;
        int32_t word;
        uint32_t mask;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 31);
        bits[word] |= mask;
    }
    int32_t selected = -1;
    uint8_t unassigned;
    MenuItem *item = &mControllerItems[mCurItem];

    uint8_t *button;
    int32_t target;
    uint32_t config;
    uint32_t used;

    if (mCurItem < 5 && BitArrayTest((uint32_t *)&buttons, 4)) {
        iMenuPopMenu();
        return;
    }
    switch (mCurItem) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        selected = 0;
        unassigned = 255;
        target = mCurItem - 5;
        for (button = mButtonMap; selected < 8; selected++, button++) {
            if (BitArrayTest((uint32_t *)&buttons, selected)) {
                if (*button != target && *button != unassigned) {
                    int32_t previous=*button+5;
                    mControllerItems[previous].text[1] = TextReplaceString(mControllerItems[previous].text[1], mEmpty);
                }
                {
                    int32_t j;
                    for (j = 0; j < 9; j++) {
                        if (mButtonMap[j] == target)
                            mButtonMap[j] = unassigned;
                    }
                }
                *button = target;
                item->text[1] = TextReplaceString(item->text[1], mButtonNames[selected]);
                mControllerItems[3].text[1] = TextReplaceString(mControllerItems[3].text[1], mConfigNames[iGetControllerConfig()]);
                SysPlaySong(5, 2, 0, 0);
                break;
            }
        }
        mChoice = 0;
        break;
    case 0:
        if (BitArrayTest((uint32_t *)&buttons, 15)) {
            EGSDeviceControllerVibrate(4, 0, 0, 0);
            iMenuSetOnOffItem(item, 0, 1);
            gPlayerFlags[0].vibration = 0;
            SysPlaySong(5, 2, 0, 0);
        } else if (BitArrayTest((uint32_t *)&buttons, 13)) {
            EGSDeviceControllerVibrate(3, 0, 0, 0);
            iMenuSetOnOffItem(item, 1, 1);
            gPlayerFlags[0].vibration = 1;
            SysPlaySong(5, 2, 0, 0);
        }
        mChoice = 0;
        break;
    case 1:
        if (BitArrayTest((uint32_t *)&buttons, 15))
            selected = 0;
        else if (BitArrayTest((uint32_t *)&buttons, 13))
            selected = 1;
        if (selected >= 0) {
            JoystickSetFlightControls(gPlayerInfo, selected);
            gPlayerFlags[0].stick = selected;
            iMenuSetOnOffItem(item, selected, 1);
            SysPlaySong(5, 2, 0, 0);
        }
        mChoice = 0;
        break;
    case 2:
        if (BitArrayTest((uint32_t *)&buttons, 15))
            selected = 0;
        else if (BitArrayTest((uint32_t *)&buttons, 13))
            selected = 1;
        if (selected >= 0) {
            D_8012DB4D = selected;
            gPlayerFlags[0].option = selected;
            iMenuSetOnOffItem(item, selected, 1);
            SysPlaySong(5, 2, 0, 0);
        }
        mChoice = 0;
        break;
    case 3:
        config = iGetControllerConfig();
        if (BitArrayTest((uint32_t *)&buttons, 13))
            config++;
        if (BitArrayTest((uint32_t *)&buttons, 15))
            config--;
        if (config < 2) {
            for (selected = 0; selected < 9; selected++)
                gJoyMap[selected] = mDefaultButtonMaps[config][selected];
            SysJoystickInit();
            iInitializeController();
            mChoice = 0;
        }
        break;
    case 14:
        if (BitArrayTest((uint32_t *)&buttons, 6)) {
            selected = 0;
            if (mChoice == 1)
                goto confirm_mapping;
            if (mChoice == 0)
                goto choose_preset;
            if (mChoice == 2) {
                for (selected = 0; selected < 9; selected++)
                    gJoyMap[selected] = mDefaultButtonMaps[0][selected];
                iInitializeController();
            }
            break;
        confirm_mapping:
            used = 0;
            for (selected = 0; selected < 9; selected++) {
                if (mButtonMap[selected] != 255)
                    BitArraySet(&used, mButtonMap[selected]);
            }
            for (selected = 0; selected < 9; selected++) {
                if (!BitArrayTest(&used, selected))
                    break;
            }
            if (selected == 9) {
                for (selected = 0; selected < 9; selected++)
                    gJoyMap[selected] = mButtonMap[selected];
                SysJoystickInit();
                iMenuPopMenu();
            } else {
                iMenuSetController(selected + 5);
            }
            break;
        choose_preset:
            iInitializeController();
            iMenuSetController(3);
        } else {
            if (BitArrayTest((uint32_t *)&buttons, 13)) {
                switch (mChoice) {
                case 0:
                    mChoice = 1;
                    TextSetStringIntensity(item->text[0], 110, 130, 200);
                    TextSetStringIntensity(item->text[1], 140, 240, 140);
                    SysPlaySong(5, 2, 0, 0);
                    break;
                case 1:
                    mChoice = 2;
                    TextSetStringIntensity(item->text[1], 110, 130, 200);
                    TextSetStringIntensity(item->text[2], 240, 140, 140);
                    SysPlaySong(5, 2, 0, 0);
                    break;
                }
            } else if (BitArrayTest((uint32_t *)&buttons, 15)) {
                switch (mChoice) {
                case 1:
                    mChoice = 0;
                    TextSetStringIntensity(item->text[0], 240, 140, 140);
                    TextSetStringIntensity(item->text[1], 110, 130, 200);
                    SysPlaySong(5, 2, 0, 0);
                    break;
                case 2:
                    mChoice = 1;
                    TextSetStringIntensity(item->text[1], 140, 240, 140);
                    TextSetStringIntensity(item->text[2], 110, 130, 200);
                    SysPlaySong(5, 2, 0, 0);
                    break;
                }
            }
            iSetStandardTargetRect(TextStringRect(item->text[mChoice], 0));
        }
        break;
    }
}

/* SF3 unit: menu_name_extension | MenuFunction_05004 */
#include "sf3/recovered.h"

extern uint8_t menuNames[];
extern char menuExtension[4];
extern void menuCopyName(char *dest, const char *source);

void MenuFunction_05004(int32_t index, char *name)
{
    char *cursor;
    int32_t marker;
    int32_t count;
    SfAddress source = *(SfAddress *)(menuNames + index * 36);
    menuCopyName(name, (const char *)(uintptr_t)source);
    count = 0;
    if (*name == '.') {
        goto found_extension;
    }
    marker = '.';
    cursor = name;
    do {
        ++cursor;
        ++count;
    } while (*cursor != marker);
found_extension:
    ++count;
    __builtin_memcpy(name + count, menuExtension, 4);
}

/* SF3 unit: menu_store_and_start | MenuStoreAndBeginMode */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern uint32_t menuSelectedWord;
extern uint32_t menuSavedWord;
extern void menuApplyOption(int32_t option, int32_t extra);
extern void menuBeginMode(int32_t mode, int32_t count);

void iStartSwap(void)
{
    menuSavedWord = menuSelectedWord;
    menuApplyOption(0, 0);
    menuBeginMode(4, 10);
}

/* SF3 unit: menu_peer_6f4c | MenuFunction_06F4C */
#include "sf3/menu_peer_names.h"
#include "sf3/recovered.h"

extern void MenuCallee_801481E0(void *field, uint32_t a,
                                uint32_t b, uint32_t c);

void iMenuQueryJoystickMissing(uint8_t *object)
{
    MenuCallee_801481E0(object + 0x49, 0, 0, 0);
}

/* SF3 unit: menu_text_pointers | iMenuSetupTextPointers */
#include "sf3/recovered.h"

void iMenuSetupTextPointers(int32_t count, char **slots, char *cursor)
{
    while (count-- > 0) {
        int marker = '*';
        *slots = cursor;
        if (cursor[2] != marker) {
            int other_marker = '*';
            do {
                ++cursor;
            } while (cursor[2] != other_marker);
        }
        *cursor = 0;
        cursor += 5;
        ++slots;
    }
}

