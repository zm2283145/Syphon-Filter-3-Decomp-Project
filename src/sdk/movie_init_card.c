/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/sdk/movie_card_init.c,
 * blob a034caa18ef68a5060280cd0aaeed30c74f2acf0.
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

void InitCARD(int32_t mode)
{
    extern void ChangeClearPAD(int32_t);
    extern int32_t VSync(int32_t);
    extern int32_t EnterCriticalSection(void);
    extern int32_t ReadInitPadFlag(void);
    extern void InitCARD2(int32_t);
    extern void _copy_memcard_patch(void);
    extern void _patch_card(void);
    extern void _patch_card2(void);
    extern void _patch_card_info(void);
    extern void ExitCriticalSection(void);
    int32_t entered;

    ChangeClearPAD(0);
    VSync(0);
    entered = EnterCriticalSection();
    if (!ReadInitPadFlag())
        mode = 0;
    InitCARD2(mode);
    _copy_memcard_patch();
    _patch_card();
    _patch_card2();
    _patch_card_info();
    if (entered == 1)
        ExitCriticalSection();
}
