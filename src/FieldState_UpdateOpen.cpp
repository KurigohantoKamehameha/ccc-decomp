extern "C" int FieldScene_UpdateOpen(int, int, int, int);

extern "C" int FieldState_UpdateOpen(int a, int b, int c, int d)
{
    if (FieldScene_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}
