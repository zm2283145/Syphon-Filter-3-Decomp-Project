#include "sf3/recovered.h"

/* InterfaceAnimateGrid: SF2 SYPHON.MAP name by position (after InterfaceAnimateBorder, 480 bytes in both games).
 * Reveals the first cols*step/12 vertical and rows*step/12 horizontal grid lines (24-byte line polys, colour
 * 0x40461E23), adding them to the text camera's list if not yet linked, and blanks the rest (0x40000000), unlinking
 * them unless the system state is 1. */
void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line)
{
    extern int32_t gSystemState;
    extern void EGSDisplayAddPoly(SfAddress camera, uint32_t *poly);
    int32_t i = 0;
    int32_t n = cols * step / 12;

    for (; i < n; i++) {
        if (line[0] == 0)
            EGSDisplayAddPoly(gTextCamera, line);
        line[3] = 0x40461E23;
        line += 6;
    }
    for (; i < cols; i++) {
        if (gSystemState != 1 && line[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)line);
        line[3] = 0x40000000;
        line += 6;
    }
    i = 0;
    n = rows * step / 12;
    for (; i < n; i++) {
        if (line[0] == 0)
            EGSDisplayAddPoly(gTextCamera, line);
        line[3] = 0x40461E23;
        line += 6;
    }
    for (; i < rows; i++) {
        if (gSystemState != 1 && line[0] != 0)
            EGSDisplayDeletePoly(gTextCamera, (uint8_t *)line);
        line[3] = 0x40000000;
        line += 6;
    }
}