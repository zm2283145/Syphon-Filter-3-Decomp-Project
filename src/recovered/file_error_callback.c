#include "sf3/recovered.h"

extern void (*sf3_file_error_callback)(int32_t error);

void fileCallErrorCallback(int32_t error)
{
    if (sf3_file_error_callback)
        sf3_file_error_callback(error);
}
