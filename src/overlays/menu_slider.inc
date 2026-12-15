/* The volume controls use a 112-byte stride: two lines followed by two
 * quads. The command byte shares the high byte of the color word. */
typedef struct MenuSliderPrimitive {
    uint32_t handle;
    uint8_t unknown04[8];
    union {
        uint32_t colorCommand;
        uint8_t bytes[4];
    } draw;
} MenuSliderPrimitive;

typedef struct MenuSliderLine {
    MenuSliderPrimitive primitive;
    int16_t x, y, endX, endY;
} MenuSliderLine;

typedef struct MenuSliderQuad {
    MenuSliderPrimitive primitive;
    uint8_t vertices[16];
} MenuSliderQuad;

typedef struct MenuSlider {
    MenuSliderLine lines[2];
    MenuSliderQuad quads[2];
} MenuSlider;

enum {
    MENU_SLIDER_DIM = 0xC8826E,
    MENU_SLIDER_BRIGHT = 0xF0B4B4,
    MENU_LINE_COMMAND = 0x40000000,
    MENU_QUAD_COMMAND = 0x28000000,
    MENU_SEMITRANSPARENT = 2
};
