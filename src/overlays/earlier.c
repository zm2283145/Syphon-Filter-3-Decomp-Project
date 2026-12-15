/* SF3 unit: menu2_function_036e4 | menu2_function_036e4 */
#include "sf3/menu2_names.h"
#include "sf3/recovered.h"

int32_t iMenuCheatLeft(void)
{
    extern int32_t menuSelection_8014AC40;
    extern uint8_t menuItems_8014B1F8[];
    extern uint8_t menuEnabled_8011F694;
    extern void MenuCallee_801437B4(uint8_t *item, int32_t state, int32_t mode);
    extern void InitCallee_8008D21C(int32_t sound, int32_t value, int32_t a, int32_t b);
    extern int32_t MenuCallee_801455E0(int32_t selection);
    int32_t selection = menuSelection_8014AC40;
    uint8_t *item = menuItems_8014B1F8 + selection * 12;
    int32_t type = *(int32_t *)item;
    if (type == 2 || type == 3) {
        int32_t status;
        MenuCallee_801437B4(item, 0, 1);
        InitCallee_8008D21C(5, 2, 0, 0);
        status = MenuCallee_801455E0(menuSelection_8014AC40);
        if (status == 0) {
            menuEnabled_8011F694 = 0;
        }
        return 1;
    }
    return 0;
}

/* SF3 unit: menu_i_initialize_option | menu_i_initialize_option */
/* SF3 retail BIN/MENU.OVL +0x6798: iInitializeOption. Ported from the SF2 recovered
 * src/recovered/overlay_menu_round105.c (zm2283145/Syphon-Filter-2-Decomp-Project, MIT);
 * name from SF2 (prototype SYPHON.MAP where available). */
/* SF3 offset 0x6C74 replaces SF2 0x5F9C. */
#include "sf2/recovered.h"

void iInitializeOption(void)
{
    extern uint32_t MenuGlobal_8014F6C4;
    extern SfAddress MenuGlobal_80117688;
    extern uint8_t MenuGlobal_8014F830;
    extern int32_t MenuCallee_8008F4F4(int32_t index);
    extern void MenuCallee_8014833C(uint8_t *entry, int32_t id, int32_t size, int32_t value);
    extern int32_t MenuCallee_8008F4A0(void);
    extern void MenuCallee_80148210(uint8_t *destination, uint8_t value, int32_t option);
    int32_t index = 0;
    int32_t id = -0x2A;
    int32_t offset = 0;
    MenuGlobal_8014F6C4 &= ~0x40;
    do {
        uint8_t *base = (uint8_t *)(uintptr_t)(MenuGlobal_80117688 + 0x6C74);
        int32_t value = MenuCallee_8008F4F4(index++);
        MenuCallee_8014833C(base + offset, id, 0x80, value);
        id += 0x10;
        offset += 0x70;
    } while (index < 3);
    MenuCallee_80148210(&MenuGlobal_8014F830, MenuCallee_8008F4A0(), 0);
}

/* SF3 unit: menu_menu_deactivate_current_3a50 | menu_menu_deactivate_current_3a50 */
#include "sf3/menu_names.h"
/* SF3 retail BIN/MENU.OVL +0x3A50. Deactivates the current menu entry when
 * its type is 2 or 3. */
#include "sf2/recovered.h"

extern int32_t menuCurrent_8014F6C0;
extern uint8_t menuEntries_8014FC88[];
extern uint8_t menuActivated_801223E4;
extern void MenuCallee_80148210(uint8_t *entry, int32_t value, int32_t option);
extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
extern int32_t iWhichCheat(int32_t index);

int32_t iMenuCheatLeft(void)
{
    uint8_t *entry = menuEntries_8014FC88 + menuCurrent_8014F6C0 * 12;
    if ((uint32_t)(*(int32_t *)entry - 2) < 2) {
        MenuCallee_80148210(entry, 0, 1);
        SysPlaySong(5, 2, 0, 0);
        if (iWhichCheat(menuCurrent_8014F6C0) == 0) {
            menuActivated_801223E4 = 0;
        }
        return 1;
    }
    return 0;
}


/* SF3 unit: movie_card_make_device_name | movie_card_make_device_name */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/movie_overlay_ovlb4.c
 * (blob 44346a07a985aeaaeaab49f3c5d82d24e28d80de).
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

void movieCardMakeDeviceName(int32_t port, char *name)
{
    extern const struct CardDeviceName {
        char text[6];
    } movieCardDeviceNameTemplate;
    *(struct CardDeviceName *)name = movieCardDeviceNameTemplate;
    name[2] = port / 16 + '0';
    name[3] = port % 16 + '0';
}

/* SF3 unit: movie_card_result_code | movie_card_result_code */
/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/movie_overlay_ovlb4.c
 * (blob 44346a07a985aeaaeaab49f3c5d82d24e28d80de).
 *
 * MIT License
 *
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"

int32_t movieCardResultCode(int32_t status)
{
    int32_t result = 0;
    switch (status) {
    case 0:
        break;
    case 2:
        result = 1;
        break;
    default:
        result = status | 0x8000;
        break;
    case 4:
        result = 3;
        break;
    case 1:
        result = 2;
        break;
    }
    return result;
}

/* SF3 unit: title2_wrap_item | title2_wrap_item */
#include "sf3/title_peer_names.h"
/* SF3 retail TITLE2.OVL +0x4FDC. Recovered from the TITLE counterpart. */
#include <stdint.h>

typedef uint32_t SfAddress;

typedef struct TitleRow { int32_t unknown0; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TextSetStringIntensity(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_80154E20(int32_t a, SfAddress *sprite, int32_t c);

void iChangeOther(int32_t item)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row;

    if (item < 0)
        item = mode->count - 1;
    else if (item >= mode->count)
        item = 0;
    row = &mode->rows[mCurItem[0]];
    TextSetStringIntensity(*row->sprite, 110, 130, 200);
    mCurItem[0] = item;
    row = &mode->rows[item];
    TextSetStringIntensity(*row->sprite, 180, 180, 240);
    TitleCallee_80154E20(0, row->sprite, 0);
}

/* SF3 unit: title_setup_text_pointers | title_setup_text_pointers */
#include "sf3/recovered.h"

void iSetupTextPointers(int count, char **dest, char *text)
{
    while (count-- > 0) {
        *dest = text;
        switch (*text) {
        case 0:
            count = 0;
            break;
        case '*':
            *text = 0;
            text += 3;
            break;
        default:
            while (text[2] != '*')
                text++;
            *text = 0;
            text += 5;
            break;
        }
        dest++;
    }
}

/* SF3 unit: title_wrap_item | title_wrap_item */
#include "sf3/title_peer_names.h"
#include "sf3/recovered.h"

// SYM mTitleMode=0x8015741C
// SYM mModes=0x80157434
// SYM mCurItem=0x80157424
// SYM TitleCallee_800AAC44=0x800AAC44
// SYM TitleCallee_801540FC=0x801540FC
typedef struct TitleRow { int32_t unknown0; int32_t unknown4; SfAddress *sprite; } TitleRow;
typedef struct TitleModeEntry { int32_t count; TitleRow *rows; uint8_t unknown8[24]; } TitleModeEntry;
extern int32_t mTitleMode;
extern TitleModeEntry mModes[];
extern int32_t mCurItem[];
extern void TitleCallee_800AAC44(SfAddress sprite, int32_t r, int32_t g, int32_t b);
extern void TitleCallee_801540FC(int32_t a, SfAddress *sprite, int32_t c);

void iChangeOther(int32_t item)
{
    TitleModeEntry *mode = &mModes[mTitleMode];
    TitleRow *row;

    if (item < 0)
        item = mode->count - 1;
    else if (item >= mode->count)
        item = 0;
    row = &mode->rows[mCurItem[0]];
    TitleCallee_800AAC44(*row->sprite, 110, 130, 200);
    mCurItem[0] = item;
    row = &mode->rows[item];
    TitleCallee_800AAC44(*row->sprite, 180, 180, 240);
    TitleCallee_801540FC(0, row->sprite, 0);
}

