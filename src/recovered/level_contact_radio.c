#include "sf3/recovered.h"

extern uint8_t sf3_level_contact_message_byte;
extern uint8_t sf3_level_contact_delayed_entry[];
void sf3_level_replace_contact_message_view(uint32_t value);
void sf3_level_contact_queue_view(SfAddress entry, uint32_t second,
                                  uint32_t third);

void LevelRemoveContactMeiXingMsgForRadio(void)
{
    sf3_level_replace_contact_message_view(0);
    if (sf3_level_contact_message_byte) {
        sf3_level_contact_message_byte = 0;
        sf3_level_contact_queue_view(
            (SfAddress)(uintptr_t)sf3_level_contact_delayed_entry, 40, 0);
    }
}
