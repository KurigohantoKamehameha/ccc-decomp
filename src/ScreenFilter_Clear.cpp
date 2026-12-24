extern "C" char g_ScreenFilter[];
extern "C" int memset(void *, int, int);

extern "C" int ScreenFilter_Clear(void)
{
    int r0 = memset((&g_ScreenFilter), 0, 0x38);
    return r0;
}
