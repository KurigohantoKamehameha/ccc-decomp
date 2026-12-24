extern "C" int FieldScene_Destroy(int, int, int, int);

extern "C" void FieldScene_Close(int a, int b, int c, int d)
{
    FieldScene_Destroy(a, b, c, d);
}
