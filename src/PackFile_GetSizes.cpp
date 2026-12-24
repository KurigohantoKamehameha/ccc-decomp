#include "game/pack_file_funcs.h"

unsigned int *PackFile_GetSizes(ResTableEntry *resTableEntry)
{
    unsigned int **pp = (unsigned int **)resTableEntry;
    return *pp + 1;
}
