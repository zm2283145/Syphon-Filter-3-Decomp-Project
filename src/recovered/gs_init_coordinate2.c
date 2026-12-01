#include "sf3/recovered.h"

void GsInitCoordinate2(SfAddress parent, SfAddress output_word)
{
    SfGsCoordinate80 *output = (SfGsCoordinate80 *)(uintptr_t)output_word;

    output->matrix04 = GsIDMATRIX;
    output->parent72 = parent;
    output->flags00 = 0;
    if (parent >= 2u)
        ((SfGsCoordinate80 *)(uintptr_t)output->parent72)->child76 = output_word;
}
