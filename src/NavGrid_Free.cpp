extern "C" int File_Free(int, int, int, int);

extern "C" void NavGrid_Free(int a, int b, int c, int d)
{
    File_Free(a, b, c, d);
}
