extern "C" char g_ScreenFilter[];
extern "C" int memcpy(void *, int, int);

extern "C" int ScreenFilter_Set(int p0)
{
    int r0 = memcpy((&g_ScreenFilter), p0, 0x38);
    return r0;
}
