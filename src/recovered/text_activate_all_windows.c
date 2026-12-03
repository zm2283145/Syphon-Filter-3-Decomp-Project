#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/text_add_string.c, SF2 retail 0x800A606C); names from the SF2 SYPHON.MAP. */

void TextActivateAllWindows(uint32_t activate)
{
    SfTextWindowView *window = mWindowList;
    int32_t i;
    SfListNode *node;
    uint8_t *string;
    typedef struct SfTextCharView { uint32_t word[4]; } SfTextCharView;
    SfTextCharView *character;
    for (i = 0; i < 9; i++, window++) {
        if (i == 8 || (window->flags & 1)) {
            if (i < 8) {
                node = (SfListNode *)(uintptr_t)window->strings;
                if ((uint8_t)activate) {
                    window->flags |= 2;
                } else {
                    window->flags &= ~2;
                }
            } else {
                node = (SfListNode *)(uintptr_t)mPersistentText;
            }
            for (; node; node = (SfListNode *)(uintptr_t)node->next) {
                string = (uint8_t *)(uintptr_t)node->value;
                character = (SfTextCharView *)(*(uint8_t **)string + *(uint16_t *)(string + 12) * 16);
                if ((uint8_t)activate) {
                    string[0x14] &= ~0x10;
                    while (*(SfTextCharView **)string < character--) {
                        if (character->word[0] == 0x80000000) {
                            EGSDisplayAddChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)character);
                        }
                    }
                } else {
                    string[0x14] |= 0x10;
                    while (*(SfTextCharView **)string < character--) {
                        EGSDisplayDeleteChar((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)character);
                        character->word[0] = 0x80000000;
                    }
                }
            }
        }
    }
    if ((uint8_t)activate) {
        iMaybeTextUpdate();
    }
}
