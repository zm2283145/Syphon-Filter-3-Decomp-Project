typedef struct {
    int32_t x, y, z, pad;
} Vec;

typedef struct {
    uint8_t reserved[12];
    int32_t *frame;
} TargetAnim;

typedef struct {
    uint8_t reserved[32];
    Vec position;
} TargetMotion;

typedef struct {
    uint8_t flags;
    uint8_t reserved1;
    uint16_t id;
    uint8_t reserved2[4];
    TargetAnim *anim;
    TargetMotion *motion;
    uint8_t reserved3[23];
    uint8_t controls;
} TargetObject;
