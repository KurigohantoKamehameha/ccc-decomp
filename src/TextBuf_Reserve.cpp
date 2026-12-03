extern "C" char *D_08A29770;
extern "C" int D_08A2977C;
extern "C" int D_08A29780;

extern "C" char *TextBuf_Reserve(int n)
{
    n = (n + 3) & ~3;
    if (D_08A2977C + n < D_08A29780)
        return D_08A29770 + D_08A2977C;
    return 0;
}
