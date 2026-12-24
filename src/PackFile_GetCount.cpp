#include "game/pack_file_funcs.h"


unsigned int PackFile_GetCount(ObjFilePack *objFilePack)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    return **pp & 0x7FFFFFFF;
}
