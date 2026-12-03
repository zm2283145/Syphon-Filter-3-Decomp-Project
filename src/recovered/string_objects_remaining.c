#include "sf3/recovered.h"

int sprintf(char *buffer, const char *format, ...);

void StringObjectiveObjectsRemaining(char *buffer, const char *format, const char *plural,
                                     const char *single, int32_t done, int32_t total)
{
    int32_t remaining = total;

    if (done != total) {
        remaining = total - done;
    }
    if (remaining != total) {
        format = remaining >= 2 ? plural : single;
    }
    sprintf(buffer, format, remaining);
}

