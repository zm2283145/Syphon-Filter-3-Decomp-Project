#include "sf3/recovered.h"

extern int32_t MemCardSync(int32_t mode, int32_t *command, int32_t *result);
extern void iCardCheckError(int32_t result);

int32_t iCardWaitForCompletion(void)
{
    int32_t command;
    int32_t result;

    if (MemCardSync(0, &command, &result) > 0) {
        iCardCheckError(result);
        return result == 0;
    }
    return 1;
}
