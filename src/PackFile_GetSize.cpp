extern "C" unsigned int PackFile_GetSize(unsigned int **pp, int i)
{
    return (*pp)[i + 1];
}
