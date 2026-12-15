typedef struct SfSound36 {
    int32_t type_00;
    uint32_t data_04;
    uint32_t orig_data_08;
    uint8_t orig_type_0c;
    uint8_t b_0d;
    uint8_t b_0e;
    uint8_t b_0f;
    uint8_t b_10;
    uint8_t b_11;
    uint8_t b_12;
    uint8_t b_13;
    int16_t pan_14;
    uint16_t defaultPan_16;
    uint8_t b_18;
    uint8_t index_19;
    uint8_t pad_1a[2];
    SfAddress midi_1c;
    uint32_t flags_20;
} SfSound36;
typedef struct SfBank {
    uint8_t opaque_00[8];
    uint32_t flags_08;
    uint8_t opaque_0c[8];
    struct SfBank *next_14;
    int16_t num_sounds_18;
    uint8_t opaque_1a[6];
    SfSound36 *sounds_20;
} SfBank;
