/* SF3 retail BIN/INIT.OVL +0xFB8C. Counterpart name from the SF2 SYPHON.MAP.
 * Ported from the SF2 reconstruction in src/recovered/overlay_init_ovla_c.c (MIT). */
#include "sf2/recovered.h"

void iSndLoadToSoundRam(int32_t slot, char *name, int32_t unused, SfHog *hog)
{
    extern SfAddress mSndBankList[];
    extern SfHog *mSndHogFile;
    extern char sndHeaderSuffix_8015EDE8[];
    extern char sndBodySuffix_8015EDEC[];
    extern char *strcat(char *destination, const char *source);
    extern int32_t EGSHogGetBlockByName(SfHog *hog, const char *name, SfAddress *block);
    extern void snd_BankTransfer(SfAddress body, SfAddress header, uint32_t size, int32_t a, int32_t b);
    extern void snd_EndBankTransfer(SfAddress body);
    char path[16];
    uint32_t size;
    SfAddress header;
    SfAddress body;
    mSndBankList[slot] = 0;
    strcpy(path, name);
    strcat(path, sndHeaderSuffix_8015EDE8);
    EGSHogGetBlockSize(hog, EGSHogGetIdByName(hog, path), &size);
    EGSHogGetBlockByName(hog, path, &header);
    strcpy(path, name);
    strcat(path, sndBodySuffix_8015EDEC);
    EGSHogGetBlockByName(mSndHogFile, path, &body);
    snd_BankTransfer(body, header, size, 0, 0);
    while (!snd_IsCurrentTransferComplete()) {
    }
    snd_EndBankTransfer(body);
    mSndBankList[slot] = body;
}
