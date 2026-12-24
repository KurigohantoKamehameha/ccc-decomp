extern "C" int FieldDialog_Destroy(int, int, int, int);

extern "C" void Dialog_Destroy(int a, int b, int c, int d)
{
    FieldDialog_Destroy(a, b, c, d);
}
