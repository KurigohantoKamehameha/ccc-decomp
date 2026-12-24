struct ObjFilePack;
extern "C" unsigned int PackFile_GetSize(ObjFilePack *objFilePack, int i)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    return (*pp)[i + 1];
}
