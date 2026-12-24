extern "C" int Text_Parse(const char *, int, int, int, int, int *, int, int, int, int *, int);
extern "C" char *TextBuf_Reserve(int);
extern "C" char *Text_Expand(const char *, char *, int);

extern "C" int Text_Measure(const char *str, int a, int maxLine)
{
    int result = 0;
    int len;
    if (!str)
        return 0;
    len = Text_Parse(str, -1, -1, -1, -1, 0, 0, 0, 0, &len, 10);
    str = Text_Expand(str, TextBuf_Reserve(len + 1), len + 1);
    Text_Parse(str, a, -1, -1, maxLine, &result, 0, 0, 0, 0, 10);
    return result;
}
