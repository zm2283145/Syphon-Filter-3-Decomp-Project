/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/sdk/CdGetDiskType.c,
 * blob 4f447d2f71729824b29349a3cf547732dc0b6530.
 *
 * MIT License
 * Copyright (c) 2026 Timur Gagiev
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "sf3/recovered.h"
/* Read sector 16 and check the volume descriptor identifier. */
#ifdef SF_PS1_MATCHING
#define CD_KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define CD_KEEP_CMD(arg, cmd) __asm__("" : "=r"(arg) : "0"(arg), "r"(cmd))
#define CD_CLOBBER_A0() __asm__("" ::: "$4")
#else
#define CD_KEEP(value) ((void)0)
#define CD_KEEP_CMD(arg, cmd) ((void)0)
#define CD_CLOBBER_A0() ((void)0)
#endif

int32_t CdGetDiskType(void)
{
    extern int32_t VSync(int32_t);
    extern int32_t CdGetSector(void *, int32_t);
    extern int32_t CdReady(int32_t, uint8_t *);
    extern int cdPrintStatus(const char *, ...) __asm__("printf");
    extern int strncmp(const char *, const char *, size_t);
    extern const char D_8010EB30[], D_8010EB40[];
    uint8_t pos[4];
    char sector[2048];
    uint8_t result[8], mode;
    int tries, status;

    mode = 0x80;
    CdControl(1, 0, result);
    if (result[0] & 0x10)
        return 0x10;
    {
        int lba = 16;
        CD_KEEP(lba);
        CdIntToPos(lba, pos);
    }
    CdControl(14, (const SfCdLocation *)&mode, 0);
    VSync(3);
    CdControl(27, (const SfCdLocation *)pos, 0);
    tries = 0;
    for (;;) {
        status = CdReady(0, result);
        ++tries;
        if (status == 1 || tries >= 10)
            break;
        CdControl(27, (const SfCdLocation *)pos, 0);
    }
    /* Keep the final status test separate from the retry condition. */
    CD_KEEP(status);
    if (status != 1) {
        if (result[0] & 0x10)
            return 0x10;
        if ((result[0] & 1) && (result[1] & 0x40)) {
            CD_CLOBBER_A0();
            cdPrintStatus(D_8010EB30);
            return 1;
        }
        if (result[0] & 2)
            return 1;
        return 0;
    }
    /* Pause the drive before transferring the sector. */
    {
        int cmd = 9;
        const SfCdLocation *parameters = 0;
        CD_KEEP_CMD(parameters, cmd);
        CdControl(cmd, parameters, 0);
    }
    CdGetSector(sector, 512);
    if (strncmp(sector + 1, D_8010EB40, 5))
        return 1;
    return 2;
}
