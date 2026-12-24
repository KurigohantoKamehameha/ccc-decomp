extern const char D_08A23A88[];
extern int func_089848EC(int, const char *);
extern int func_0897B460(int, int, int, int, int, int, int);

int func_0897B3D0(int a0, int a1, int a2, int a3, long long size, int a6, long long offset)
{
    int big = size > 0x7FFFFFFF;
    int far = offset > 0x7FFFFFFF;
    if (big || far) {
        func_089848EC(0, D_08A23A88);
        return -2;
    }
    return func_0897B460(a0, a6, a2, a3, size, a6, offset);
}
