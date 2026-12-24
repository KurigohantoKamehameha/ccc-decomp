extern "C" char g_SavedScreenFilter[];
extern "C" char g_SavedFieldState[];
extern "C" int memset(void *, int, int);
extern "C" int ScreenFilter_Clear();

extern "C" int FieldScreen_ResetState(void)
{
    memset((&g_SavedScreenFilter), 0, 0x38);
    memset((&g_SavedFieldState), 0, 0x48);
    int r2 = ScreenFilter_Clear();
    return r2;
}
