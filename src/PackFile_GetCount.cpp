#include "game/pack_file_funcs.h"

extern "C" char D_7FFFFFFF[];

unsigned int PackFile_GetCount(ObjFilePack *objFilePack)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    return **pp & (unsigned int)D_7FFFFFFF;
}
