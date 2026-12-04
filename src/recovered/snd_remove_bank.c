#include "sf3/recovered.h"

/* Ported from the SF2 repository source (src/recovered/snd_bank.c, SF2 retail 0x800FC350); names from the SF2 SYPHON.MAP. */
extern SfAddress gBankListHead;

void snd_RemoveBank(uint8_t *bank)
{
    void snd_StopAllSoundsInBank(uint8_t *bank);
    void snd_SRAMFree(uint32_t address, uint32_t size);
    uint8_t *walk = (uint8_t *)(uintptr_t)gBankListHead;
    uint8_t *prev = 0;
    if (bank) {
        snd_StopAllSoundsInBank(bank);
        while (walk && walk != bank) {
            prev = walk;
            walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0x14);
        }
        if (walk == bank) {
            if (prev)
                *(SfAddress *)(prev + 0x14) = *(SfAddress *)(walk + 0x14);
            else
                gBankListHead = *(SfAddress *)(walk + 0x14);
            snd_SRAMFree(*(uint32_t *)(bank + 0x2c), *(uint32_t *)(bank + 0x30));
        }
    }
}
