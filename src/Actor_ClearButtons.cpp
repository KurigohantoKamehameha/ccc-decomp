extern "C" int memset(int, int, int);
extern "C" int Actor_ClearButtons(int p0)
{
    int result = memset((p0 + 576), 0, 0x1C);
    return result;
}
