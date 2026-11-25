/* 0x088BA4D8 Text_Measure — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Width of a string in pixels: converts it with the text layout routine
 * (func_088EAA18, used both to size the converted buffer and to measure). */
extern "C" int func_088EAA18(const char *, int, int, int, int, int *, int, int, int, int *, int);
extern "C" char *func_088E7408(int);                       /* allocate */
extern "C" char *func_088E9CA8(const char *, char *, int); /* convert/copy */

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
