extern "C" int File_Free(int);

extern "C" void NavGrid_Free(int a)
{
    File_Free(a);
}
