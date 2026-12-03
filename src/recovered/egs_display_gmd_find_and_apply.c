/* EGSDisplayGMDFindAndApply - NAME IS A GUESS (SF3 routine between EGSAnimHMDLinkModel and EGSDisplayGetGMDTextureInfo with
 * no SF2 map counterpart). Looks an entry up with iEGSDisplayGMDFind (0x80018560, guessed name) and, when found, applies
 * it with iEGSDisplayGMDApply (0x80018728, guessed name); returns 1 when the apply step succeeded. */
#include <stdint.h>
extern uint8_t iEGSDisplayGMDFind(void *a, void *b, uint8_t c, uint8_t *out);
extern uint8_t iEGSDisplayGMDApply(void *a, void *b, uint8_t c, uint8_t v);

int EGSDisplayGMDFindAndApply(void *a, void *b, uint8_t c)
{
    uint8_t v;
    int result = 0;

    if (iEGSDisplayGMDFind(a, b, c, &v))
        result = iEGSDisplayGMDApply(a, b, c, v) != 0;
    return result;
}

