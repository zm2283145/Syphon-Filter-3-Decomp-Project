/* iInterfaceDoScope (SF3 US 0x80063358, 1,156 B): sniper scope HUD - zoom-mode label text and the scope reticle line endpoints.
 * Name: SF2 iInterfaceDoScope (sf2_interface_do_scope.c); SF3 iInterfaceSetScopeDoodads already links iInterfaceDoScope at 0x80063358.
 * Forced (publisher r9): constants held in locals and the coordinate temporaries reused as constant holders (see FORCED comments). */
#include <stdint.h>

typedef struct ScPlayer { uint8_t pad000[548]; uint32_t buttons; uint8_t pad228[8]; int16_t objectIndex; } ScPlayer;
typedef struct ScText { uint8_t pad000[340]; int32_t text; uint8_t hint; } ScText;
extern uint8_t **gGobjArray;
extern uint8_t gMultiPlayerFlag;
extern char *D_8013C36C[];
extern int32_t D_80117478[];
extern int sprintf(char *buf, const char *fmt, ...);
extern int32_t TextIsStringShowing(int32_t id);
extern int32_t TextReplaceString(int32_t id, char *s);
extern int32_t TextAddString(int32_t window, char *s, int32_t duration, void *arg);
extern void TextChangeStringDuration(int32_t id, int32_t duration);
extern int32_t iModifyTargetAnimateFactor(uint8_t *hud, int32_t direction);
extern int32_t rsin(int32_t a);
extern int32_t rcos(int32_t a);

static inline void ScCorners(uint32_t *p, int32_t x, int32_t y)
{
    p[0] = (x & 0xffff) | (y << 16);
    p[6] = (x & 0xffff) | (-y << 16);
    p[12] = (-x & 0xffff) | (y << 16);
    p[18] = (-x & 0xffff) | (-y << 16);
}

void iInterfaceDoScope(uint8_t *hud)
{
    ScPlayer *player;
    int32_t index;
    uint32_t buttons;
    uint8_t *object;
    ScText *scope;
    char *message;
    int32_t direction;
    int32_t factor;
    char label[64];

    message = 0;
    player = *(ScPlayer **)(hud + 32);
    index = player->objectIndex;
    object = gGobjArray[index];
    buttons = player->buttons;
    scope = (ScText *)(hud + 2604);
    if (index >= 0 && (object[38] == 2 || gMultiPlayerFlag)) {
        if (buttons & 1) {
            if (hud[2948] != 1) {
                hud[2948] = 1;
                message = D_8013C36C[1];
            }
        } else if (buttons & 0x8000) {
            if (hud[2948] != 5) {
                hud[2948] = 5;
                message = D_8013C36C[5];
            }
        } else if (buttons & 0x104) {
            if (hud[2948] != 3) {
                hud[2948] = 3;
                message = D_8013C36C[4];
            }
        } else if (buttons & 0x6000) {
            if (hud[2948] != 2) {
                hud[2948] = 2;
                message = D_8013C36C[2];
            }
        } else if (hud[2948] != 4) {
            hud[2948] = 4;
            message = D_8013C36C[3];
        }
        direction = 1;
    } else {
        direction = -1;
    }
    if (message) {
        sprintf(label, D_8013C36C[0], message);
        if (TextIsStringShowing(scope->text))
            scope->text = TextReplaceString(scope->text, label);
        else
            scope->text = TextAddString(D_80117478[*(int32_t *)hud], label, 20, 0);
    } else if (TextIsStringShowing(scope->text)) {
        if (buttons)
            TextChangeStringDuration(scope->text, 20);
    } else {
        scope->text = -1;
        scope->hint = 0;
    }
    factor = *(int32_t *)(hud + 88);
    if (factor != iModifyTargetAnimateFactor(hud, direction)) {
        factor = *(int32_t *)(hud + 88);
        if (factor >= 0) {
            int32_t sine, cosine, angle, w, h, x, y, w2, h2;
            uint8_t *lines = hud + 3276;

            sine = rsin(512);
            cosine = rcos(512);
            angle = 512;
            /* FORCED: constants held in locals so retail's mult by an li-loaded register is reproduced; literal 7 / 6 are shift-synthesised and do not match. */
            w = 7;
            h = 6;
            x = cosine * w / 4096;
            y = sine * h / 4096;
            ScCorners((uint32_t *)(lines + 16), x, y);
            x = sine * w / 4096;
            y = cosine * h / 4096;
            ScCorners((uint32_t *)(lines + 112), x, y);
            x = 4 - factor;
            /* FORCED: the y coordinate temporary reused to hold the divisor 4 (and below the multiplier 10) for retail's div/mult by register and its t0/a3 allocation; a literal or separate variables do not match. */
            y = 4;
            if (x < 4)
                angle = (x << 9) / y;
            sine = rsin(angle);
            cosine = rcos(angle);
            y = 10;
            x = 20 - (factor << 3) / 4;
            y = 20 - factor * y / 4;
            /* FORCED: w2/h2 copies exist only because x/y are reused above. */
            w2 = x;
            h2 = y;
            x = cosine * w2 / 4096;
            y = sine * h2 / 4096;
            ScCorners((uint32_t *)(lines + 20), x, y);
            x = sine * w2 / 4096;
            y = cosine * h2 / 4096;
            ScCorners((uint32_t *)(lines + 116), x, y);
        }
    }
}