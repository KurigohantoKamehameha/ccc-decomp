extern "C" int File_Free(int, int, int, int);
extern "C" int StringList_Free(int a, int b, int c, int d)
{
    return File_Free(a, b, c, d);
}
