#include "sf3/recovered.h"

extern SfAddress sf3_fog_file_pointer;
extern SfAddress sf3_fog_header;

void FileCloseFog(void)
{
    if (sf3_fog_header) {
        EGSFileClose(&sf3_fog_file_pointer);
        sf3_fog_header = 0;
    }
}
