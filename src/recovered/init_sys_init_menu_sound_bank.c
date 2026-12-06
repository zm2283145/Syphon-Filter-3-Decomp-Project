/* SF3 retail BIN/INIT.OVL +0xFFC4. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT).
 * SF3 selects reverb type 2 at depth 1638 (SF2: type 3 at 6553).
 * Exact at its own bytes; the standalone .text adds 8 alignment zero bytes past the retail
 * lease (padded row, flagged unowned_alignment_pad). */#include "sf2/recovered.h"

void SysInitMenuSoundBank(void)
{
    typedef struct { uint32_t word[5]; } SfPath20;
    extern SfPath20 D_8015EE0C;
    extern SfPath20 D_8015EE20;
    extern SfAddress mSndBankList[];
    extern int32_t SysLoadData(char *path, SfAddress *buffer, int32_t flags);
    extern void snd_BankTransfer(SfAddress first, SfAddress second, int32_t size, int32_t a, int32_t b);
    extern void snd_EndBankTransfer(SfAddress first);
    extern void snd_SetReverbType(int32_t type);
    extern void snd_SetReverbDepth(int32_t left, int32_t right);
    extern void snd_ResolveBankXREFS(void);
    union { SfPath20 literal; char text[32]; } path;
    SfAddress first;
    SfAddress second;
    SfAddress heap;
    int32_t size;
    path.literal = D_8015EE0C;
    SysLoadData(path.text, &first, 0);
    heap = EGSMemGetHeap();
    path.literal = D_8015EE20;
    size = SysLoadData(path.text, &second, 0);
    if (second != 0 && first != 0) {
        snd_BankTransfer(first, second, size, 0, 0);
        while (!snd_IsCurrentTransferComplete()) {
        }
        snd_EndBankTransfer(first);
        mSndBankList[5] = first;
    }
    EGSMemSetHeap(heap);
    snd_SetReverbType(2);
    snd_SetReverbDepth(1638, 1638);
    snd_ResolveBankXREFS();
}
