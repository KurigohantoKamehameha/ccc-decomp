extern "C" int FieldDialog_Destroy(int, int, int, int);

extern "C" int Dialog_Destroy(int a, int b, int c, int d)
{
    return FieldDialog_Destroy(a, b, c, d);
}
