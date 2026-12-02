#include "sf3/recovered.h"

/* Named by the SF2 prototype caller; these SF3 targets are role bindings. */
extern void sf3_title_screen_done_role(void);
extern void sf3_title_push_mode_role(uint32_t mode);

void iTitleMovieDone(void)
{
    sf3_title_screen_done_role();
    sf3_title_push_mode_role(12);
}
