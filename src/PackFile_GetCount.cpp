extern "C" char D_7FFFFFFF[];

extern "C" unsigned int PackFile_GetCount(unsigned int **pp)
{
    return **pp & (unsigned int)D_7FFFFFFF;
}
