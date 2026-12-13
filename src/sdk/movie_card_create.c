/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/sdk/movie_libmcrd.c,
 * blob 73511b35631bcc54ade6020cb62df2733ea16ea5.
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
#include <stdint.h>

typedef struct { int32_t command, result, step, channels, channel; } CardState;
extern CardState mcState;
extern const char mcBusy[];
extern int32_t printf(const char *, ...);
extern int32_t _card_create2(int32_t, char *, int32_t);
extern int32_t mcError(int32_t);
extern void mcPath(int32_t, char *);
extern char *strcat(char *, const char *);

int32_t MemCardCreateFile(int32_t channel, char *file, int32_t size)
{
    char *name = file;
    char path[32];
    int32_t result;
    CardState *state;
    int32_t blocks;
    __asm__("" : "=r"(channel), "=r"(name) : "0"(channel), "1"(name));
    state = &mcState;
    blocks = size;
    __asm__("" : "=r"(state) : "0"(state));

    if (state->command) {
        printf(mcBusy);
        return -1;
    }
    goto create;
full:
    return 7;
unformatted:
    return 4;
exists:
    return 6;
create:
    mcPath(channel, path);
    strcat(path, name);
    state->channels |= 1 << channel;
    __asm__("" : : "m"(state->channels) : "memory");
    __asm__("" : "=r"(channel), "=r"(name) : "0"(channel), "1"(name));
    result = _card_create2(channel, name, blocks);
    if (result) {
        if (result == -1)
            goto full;
        if (result == -2)
            goto unformatted;
        if (result == -3)
            goto exists;
        if (result == 4)
            return 2;
        return mcError(result);
    }
    return 0;
}
