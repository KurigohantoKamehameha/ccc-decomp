extern "C" char g_ScreenFilter[];
extern "C" int memcpy(void *, int, int);

extern "C" void ScreenFilter_Set(int p0)
{
    memcpy((&g_ScreenFilter), p0, 0x38);
}
