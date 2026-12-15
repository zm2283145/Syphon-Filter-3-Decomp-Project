typedef struct {
    uint8_t reserved[10];
    uint8_t flags;
} DoorDetail;

typedef struct {
    uint8_t flags;
    uint8_t reserved[1];
    uint16_t id;
    uint8_t reserved2[4];
    DoorDetail *detail;
} DoorObject;
