extern "C" int memset(int, int, int);

extern "C" int SgText_Clear(int p0)
{
    memset(p0, 0, 0x30);
    int result = memset((p0 + 48), 0, 0x7D0);
    return result;
}
