#include "sf3/recovered.h"

extern void InitCARD(void);
extern void StartCARD(void);
extern void movieCardInitCore(void);

void MemCardInit(void)
{
    InitCARD();
    StartCARD();
    movieCardInitCore();
}
