extern "C" int memset(int, int, int);

extern "C" void SgText_Clear(int p0, int arg1, int arg2, int arg3)
{
    memset(p0, 0, 0x30);
    memset((p0 + 48), 0, 0x7D0);
}
