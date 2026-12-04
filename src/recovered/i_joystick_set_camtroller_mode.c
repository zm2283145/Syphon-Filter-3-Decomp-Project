#include <stdint.h>

/* SF2 disc4 SYPHON.MAP names this helper. SetOrClearState writes the
 * highest active mode back through &mode. The caller stores that return
 * value at offset 472 in its camera state. */
extern int SetOrClearState(uint32_t *states, int count, int index, unsigned char set, int *highest);
extern int JoystickSetMode(uint8_t *joy, int mode);

int iJoystickSetCamtrollerMode(uint8_t *joy, int mode, int on)
{
    if ((unsigned char)SetOrClearState((uint32_t *)(joy + 0x1dc), 19, mode, (uint8_t)on, &mode))
        JoystickSetMode(joy,
             *(int *)(*(uint8_t **)(joy + 0x1d4) + mode * 12));
    *(int *)(joy + 0x244) = *(int *)(*(uint8_t **)(joy + 0x1d4) + mode * 12 + 8);
    return mode;
}
