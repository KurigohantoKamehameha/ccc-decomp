#include "game/pack_file_funcs.h"

int PackFile_HasNames(unsigned int **pp)
{
    if (**pp & 0x80000000)
        return 1;
    return 0;
}
