#include "sf3/recovered.h"

/* Target name is descriptive; its JAL address is decoded from retail bytes. */
extern void movieResyncStream(void);

void MovieResync(void)
{
    movieResyncStream();
}
