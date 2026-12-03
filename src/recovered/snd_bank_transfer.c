#include "sf3/recovered.h"

/* 989 Studios sound driver (989snd): start a sound-bank upload to SPU RAM (allocate or mark SRAM, relocate the bank's table pointers once, SpuWritePartly with the transfer callback). Name and global names (gTransfering, gTransferDoneCallback) from the SF2 SYPHON.MAP; compiled with gcc-2.8.1-psx. */

extern int32_t gTransfering;
extern SfAddress gTransferDoneCallback;
uint32_t snd_SRAMMalloc(uint32_t size);
uint32_t snd_SRAMMarkUsed(uint32_t addr, uint32_t size);
uint32_t SpuSetTransferStartAddr(uint32_t addr);
void SpuSetTransferCallback(void (*callback)(void));
uint32_t SpuWritePartly(uint8_t *data, uint32_t size);
void snd_TransCallback(void);

typedef struct SoundBank {
    uint8_t unknown_00[8];
    uint32_t flags;
    uint8_t unknown_0c[0x14];
    uint32_t sounds;
    uint32_t progs;
    uint32_t tones;
    uint32_t sram_loc;
    uint32_t sram_size;
} SoundBank;

int32_t snd_BankTransfer(SoundBank *bank, uint8_t *data, uint32_t size, int32_t offset, SfAddress callback)
{
    uint32_t ok;
    if (gTransfering)
        return -4;
    if (offset == 0) {
        if (bank->flags & 4)
            ok = bank->sram_loc = snd_SRAMMalloc(bank->sram_size);
        else
            ok = snd_SRAMMarkUsed(bank->sram_loc, bank->sram_size);
        if (!ok)
            return -15;
        if (SpuSetTransferStartAddr(bank->sram_loc) != bank->sram_loc)
            return -13;
        if (!(bank->flags & 1)) {
            bank->sounds += (uint32_t)bank;
            bank->progs += (uint32_t)bank;
            bank->tones += (uint32_t)bank;
            bank->flags |= 1;
        }
    }
    gTransferDoneCallback = callback;
    SpuSetTransferCallback(snd_TransCallback);
    if (SpuWritePartly(data, size) < size)
        return -14;
    gTransfering = 1;
    return 0;
}