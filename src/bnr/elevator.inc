typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
    uint8_t reserved2;
    int32_t *frame;
} ElevatorAnim;

typedef struct {
    uint8_t flags;
    uint8_t reserved[7];
    ElevatorAnim *animation;
} Elevator;
