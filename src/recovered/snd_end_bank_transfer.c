#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd): finish a bank upload (rebase tone SRAM addresses and program tone pointers, append the bank to gBankListHead). Name and gBankListHead from the SF2 SYPHON.MAP; compiled with gcc-2.8.1-psx. Started from SF2 main-b's WIP; the program loop indexes a typed progs pointer. */

extern SfAddress gBankListHead;

int32_t snd_EndBankTransfer(uint8_t *bank)
{
    typedef struct SfProgram8 {
        uint8_t count_00;
        uint8_t opaque_01[3];
        SfAddress tones_04;
    } SfProgram8;
    SfProgram8 *program;
    uint8_t *head, *walk;
    int32_t i;
    for (i = 0; i < *(int16_t *)(bank + 0x1c); i++)
        *(uint32_t *)((uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x28) + i * 24 + 0x14) += *(uint32_t *)(bank + 0x2c);
    for (i = 0; i < *(int16_t *)(bank + 0x1a); i++) {
        SfProgram8 *progs = (SfProgram8 *)(uintptr_t)*(SfAddress *)(bank + 0x24); progs[i].tones_04 = (SfAddress)(uintptr_t)bank + progs[i].tones_04;
    }
    head = (uint8_t *)(uintptr_t)gBankListHead;
    if (head == 0) {
        gBankListHead = (SfAddress)(uintptr_t)bank;
    } else {
        for (walk = head; *(SfAddress *)(walk + 0x14); walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0x14))
            ;
        *(SfAddress *)(walk + 0x14) = (SfAddress)(uintptr_t)bank;
    }
    return 0;
}