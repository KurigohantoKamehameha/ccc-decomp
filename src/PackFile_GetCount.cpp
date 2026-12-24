struct ObjFilePack;
extern "C" char D_7FFFFFFF[];

extern "C" unsigned int PackFile_GetCount(ObjFilePack *objFilePack)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    return **pp & (unsigned int)D_7FFFFFFF;
}
