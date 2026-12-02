#include "sf3/recovered.h"

struct SfHogHandleView4 { uint32_t image; };
typedef struct {
    uint32_t opaque00;
    int32_t count;
    uint32_t entries, names, payload;
} SfHogHeaderView20;

extern int32_t strcmp(const char *left, const char *right);

#define SF_HOG_HANDLE(p) (p)
#define SF_HOG_HEADER(a) ((SfHogHeaderView20 *)(uintptr_t)(a))
#define SF_HOG_WORD(a) ((uint32_t *)(uintptr_t)(a))
#define SF_HOG_BYTE(a) ((uint8_t *)(uintptr_t)(a))
#define SF_HOG_OUTPUT(p) (p)

uint32_t EGSHogGetBlockByName(SfHogHandleView4 *handle, const char *name,
                              uint32_t *output)
{
#ifdef SF_PS1_MATCHING
    /* Observed target stack frame area; its original declaration is unknown. */
    uint8_t observed_frame_area_10[8];
#endif
    uint32_t offset, names;
    int32_t index;
    uint8_t byte;
    if (handle == 0 || SF_HOG_HANDLE(handle)->image == 0 || name == 0)
        return 1;
    offset = 0;
    if (output == 0)
        return 1;
    index = 0;
    if (SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count <= 0)
        return 5;
    do {
        if (strcmp(name, (const char *)(uintptr_t)
                   (SF_HOG_HANDLE(handle)->image
                    + SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->names + offset)) == 0)
            break;
        names = SF_HOG_HANDLE(handle)->image
            + SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->names;
        if (SF_HOG_BYTE(names + offset++)[0] != 0) {
            uint32_t cursor = offset + names;
            do {
                byte = SF_HOG_BYTE(cursor++)[0];
                ++offset;
            } while (byte != 0);
        }
        ++index;
    } while (index < SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count);
    if (index >= SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->count)
        return 5;
    *SF_HOG_OUTPUT(output) = SF_HOG_HANDLE(handle)->image
        + SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->payload
        + SF_HOG_WORD(SF_HOG_HANDLE(handle)->image
                      + SF_HOG_HEADER(SF_HOG_HANDLE(handle)->image)->entries)[index];
    return 0;
}
