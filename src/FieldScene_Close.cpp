extern "C" int FieldScene_Destroy(int, int, int, int);

extern "C" int FieldScene_Close(int a, int b, int c, int d)
{
    return FieldScene_Destroy(a, b, c, d);
}
