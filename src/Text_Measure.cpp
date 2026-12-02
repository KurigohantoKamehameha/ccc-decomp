extern "C" int func_088EAA18(const char *, int, int, int, int, int *, int, int, int, int *, int);
extern "C" char *func_088E7408(int);
extern "C" char *func_088E9CA8(const char *, char *, int);

extern "C" int Text_Measure(const char *str, int a, int b)
{
    int result = 0;
    int len;
    if (!str)
        return 0;
    len = func_088EAA18(str, -1, -1, -1, -1, 0, 0, 0, 0, &len, 10);
    str = func_088E9CA8(str, func_088E7408(len + 1), len + 1);
    func_088EAA18(str, a, -1, -1, b, &result, 0, 0, 0, 0, 10);
    return result;
}
