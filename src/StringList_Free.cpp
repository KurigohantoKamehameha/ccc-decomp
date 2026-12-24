extern "C" int File_Free(int, int, int, int);

extern "C" int StringList_Free(int ptr, int b, int c, int d)
{
    return File_Free(ptr, b, c, d);
}
