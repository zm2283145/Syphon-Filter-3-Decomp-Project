/* SF3 retail BIN/TITLE2.OVL +0x5C84. Name is a guess (no SF1/SF2 counterpart identified). */
#include "sf2/recovered.h"

extern int32_t title2ContextWord_8015D1FC;
extern void Title2Callee_5A98(int32_t value);

void Title2CallWithContext_5C84(int32_t context, int32_t value)
{
    int32_t saved = title2ContextWord_8015D1FC;
    title2ContextWord_8015D1FC = context;
    Title2Callee_5A98(value);
    title2ContextWord_8015D1FC = saved;
}
