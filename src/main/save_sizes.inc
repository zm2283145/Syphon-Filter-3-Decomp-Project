/* EGSMiscMemcpy counts words; EGSMiscMemset and slot offsets count bytes. */
enum {
    SAVE_VERSION = 3,
    SAVE_SLOT_COUNT = 39,
    SAVE_PLAYER_BYTES = 176,
    SAVE_PLAYER_WORDS = SAVE_PLAYER_BYTES / 4,
    SAVE_LEVEL_BYTES = 8624,
    SAVE_LEVEL_WORDS = SAVE_LEVEL_BYTES / 4,
    SAVE_CHECKED_WORDS = 0xF5E
};
