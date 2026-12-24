extern "C" int FieldScene_CloseCurrent(int, int, int, int);

extern "C" int FieldState_Close(int a, int b, int c, int d)
{
    return FieldScene_CloseCurrent(a, b, c, d);
}
