extern "C" int FieldDialog_Create(int, int, int, int);

extern "C" void Dialog_Create(int a, int b, int c, int d)
{
    FieldDialog_Create(a, b, c, d);
}
