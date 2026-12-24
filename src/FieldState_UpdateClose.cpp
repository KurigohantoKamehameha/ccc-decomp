extern "C" int FieldScene_UpdateClose(int, int, int, int);

extern "C" int FieldState_UpdateClose(int a, int b, int c, int d)
{
    if (FieldScene_UpdateClose(a, b, c, d))
        return 1;
    return 0;
}
