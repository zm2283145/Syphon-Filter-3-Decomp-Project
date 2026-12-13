/*
 * Adapted from Syphon-Filter-2-Decomp-Project, src/recovered/sf2_interface_setup_grid.c,
 * blob dc88e0f2f494f3d8a1d32894217e1ad8d6d44d8c.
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

#ifdef SF_PS1_MATCHING
#define GRID_REGISTER(reg) __asm__(reg)
#define GRID_KEEP_LEFT(x) __asm__ volatile ("" : : "r"(x))
#else
#define GRID_REGISTER(reg)
#define GRID_KEEP_LEFT(x) ((void)0)
#endif

/* Build vertical lines at 12-pixel intervals and horizontal lines every 10 pixels. */
void InterfaceSetupGrid(uint8_t *primitives, int32_t columns, int32_t rows, int32_t left, int32_t right,
                        int32_t inputTop, int32_t bottom, int32_t dx, int32_t dy)
{
    uint8_t *buffer = primitives;
    int32_t i;
    int32_t pos;
    int32_t top = *(volatile int32_t *)&inputTop;

    pos = left + dx;
    for (i = 0; i < columns; i++) {
        EGSDisplayBuildLineF(buffer, 0, (uint16_t)pos | ((uint32_t)top << 16),
                             (uint16_t)pos | ((uint32_t)bottom << 16));
        {
            register int32_t type GRID_REGISTER("$2") = 5;
            *(int16_t *)(buffer + 4) = type;
        }
        buffer += 24;
        pos += 12;
    }
    pos = top + dy;
    /* Preserve the original X coordinate across the row loop. */
    {
        register int32_t originX GRID_REGISTER("$23") = left;
        left = originX;
    }
    for (i = 0; i < rows; i++) {
        EGSDisplayBuildLineF(buffer, 0, (left & 0xffff) | ((uint32_t)pos << 16),
                             (right & 0xffff) | ((uint32_t)pos << 16));
        *(int16_t *)(buffer + 4) = 5;
        buffer += 24;
        pos += 10;
    }
    GRID_KEEP_LEFT(left);
}
