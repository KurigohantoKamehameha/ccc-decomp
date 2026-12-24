extern "C" char g_SavedFieldState[];
extern "C" int FieldSettings_Ctor(void *);

extern "C" int FieldSettings_InitStatic(void)
{
    return FieldSettings_Ctor(g_SavedFieldState);
}
