extern "C" int Pak_PendingCount(int, int, int, int);

extern "C" int Field_IsResidentPakReady(int a, int b, int c, int d)
{
    if (!Pak_PendingCount(a, b, c, d))
        return 1;
    return 0;
}
