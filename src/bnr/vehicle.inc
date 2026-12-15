/* Partial views shared by the OBJ_VEH visibility, damage and sound handlers. */
typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
} VehicleDisplay;

typedef struct {
    uint8_t reserved[6];
    uint16_t maximum;
    int16_t current;
} VehicleHealth;

typedef struct {
    int32_t axes[4];
} Position;

typedef struct VehicleReadModeObject {
    uint8_t flags;
    uint8_t reserved01;
    int16_t id;
    uint32_t state;
    VehicleDisplay *display;
    const Position *position;
    uint8_t reserved10[8];
    const VehicleHealth *health;
    uint8_t reserved1C[10];
    uint8_t kind;
} VehicleObject;

enum {
    VEH_DISPLAY_SHIFT = 8,
    VEH_DISPLAY_MASK = 0xF00,
    VEH_FIRE_SHIFT = 12,
    VEH_FIRE_MASK = 0xF000,
    VEH_FIRE_SILENT_KIND = 7,
    VEH_FIRE_MEDIUM_KIND = 17
};
