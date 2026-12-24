extern "C" int g_SavedScreenFilter;
extern "C" int *ScreenFilter_Get(void);

extern "C" void FieldScreen_SetFilterOn(unsigned char a)
{
    int *p = ScreenFilter_Get();
    *p = a ? g_SavedScreenFilter : 0;
}
